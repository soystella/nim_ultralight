#!/usr/bin/env python3
"""Mock up data-bound pages in a browser and check them against your app's schema.

Why use it:
Designers can build and style a data-bound page in any browser with mock
data, before the app is running. The check command finds markup that no longer
matches the app's models, so a renamed field fails a build step instead of breaking
the page.

Usage:
    python gen-mock-data.py schema.json -o ui/
    python gen-mock-data.py check ui/*.html --schema schema.json
    python gen-mock-data.py scenario capture.json --name boss-fight -o ui/scenarios/

generate (the default command) writes four files to the output folder (default: the
current folder):
    ul-mock.js          The only script a page loads. In a browser it loads the files
                        below; inside Ultralight it loads nothing.
    ul-mock-runtime.js  Renders the page's bindings from mock data, and reports mock
                        data and markup that don't match your schema.
    ul-schema.js        Your schema and the app's values saved with it, for the
                        runtime.
    mock-data.js        Mock data shared by the pages in the folder, with a commented
                        handler line for each action. Written only when it doesn't
                        exist yet, so your edits stay.
The ul-* files are rewritten on every run, so don't edit them. A run that replaces an
earlier ul-schema.js lists the fields and models added, removed, or changed in the
schema since that run. Without a schema, the runtime takes value types from the mock
data.

A schema saved from the running app holds the models' values at that moment. The
mockup starts from those values, and every other layer of mock data goes on top.
Fields without a value (every field, for a schema without values) get placeholders.

scenario turns a schema saved at another moment (a boss fight, an empty inventory)
into scenarios/<name>.js: the output folder is the scenarios folder beside
ul-mock.js (default: the current folder). Names use letters, digits, '-', and '_'. It
doesn't replace a scenario file that already exists.

Add one tag to each page and open the page in a browser:
    <script src="ul-mock.js"></script>
A page can add its own mock data over mock-data.js in a block:
    <script type="ul-mock">
      ul.mock({ player: { stats: { health: 15 } } });
    </script>
A scenario is a named set of mock data, or a function that sets one up. Put it in
scenarios/<name>.js and open the page with ?ul-scenario=<name> to show it:
    ul.scenario("boss-fight", { player: { stats: { health: 5 } } });

check prints one line per problem (file:line: error|warning: message) and exits
with a nonzero status when it finds an error (with --strict, a warning too).

Where the schema comes from:
ctx.schema() on a dom::data::Context returns it as JSON for the models bound to that
Context, with their current values. ctx.DumpSchema() writes the same JSON to a file.
The values are your app's real data, so save it from a development build:
    ctx.DumpSchema("schema.json");
"""

import argparse
import html.parser
import json
import os
import re
import sys

COMMANDS = ("generate", "check", "scenario")


class SchemaError(Exception):
    pass


def load_schema(path):
    """Read a data-binding schema, refusing anything else with a clear message."""
    try:
        with open(path, encoding="utf-8") as f:
            doc = json.load(f)
    except OSError as error:
        raise SchemaError("Cannot read %s: %s." % (path, error.strerror))
    except json.JSONDecodeError as error:
        raise SchemaError("%s is not valid JSON (%s)." % (path, error))
    return check_schema(doc, path)


def check_schema(doc, path):
    if not isinstance(doc, dict):
        raise SchemaError("%s is not a data-binding schema (expected a JSON object)." % path)
    if doc.get("format") == "uldd-schema":
        raise SchemaError("%s uses an older schema format. Save it again with the current "
                          "library (ctx.DumpSchema())." % path)
    if "uljs" in doc:
        raise SchemaError("%s is a JavaScript API schema in an older format. Save it again "
                          "with api.DumpSchema() and use gen-typescript.py for it." % path)
    if doc.get("format") == "ul-schema" and doc.get("api") == "js":
        raise SchemaError("%s is a JavaScript API schema (from api.schema()). Use "
                          "gen-typescript.py for it." % path)
    if doc.get("format") != "ul-schema" or doc.get("api") != "data":
        raise SchemaError("%s is not a data-binding schema (expected the output of "
                          "ctx.schema() or ctx.DumpSchema())." % path)
    if doc.get("version") != 1:
        raise SchemaError("%s uses data-binding schema version %r. This script reads "
                          "version 1." % (path, doc.get("version")))
    return doc


# --- generate ------------------------------------------------------------------------------

LOADER_NAME = "ul-mock.js"
RUNTIME_NAME = "ul-mock-runtime.js"
SCHEMA_NAME = "ul-schema.js"
DATA_NAME = "mock-data.js"
REGISTRATION = "ul[Symbol.for('ul-mock.schema')]?.("
JS_IDENT = re.compile(r"^[A-Za-z_$][A-Za-z0-9_$]*$")
JS_RESERVED = frozenset(
    "arguments await break case catch class const continue debugger default delete do "
    "else enum eval export extends false finally for function if implements import in "
    "instanceof interface let new null package private protected public return static "
    "super switch this throw true try typeof var void while with yield".split())
MAX_COLUMNS = 80

DATA_HEADER = (
    "// Mock data for the pages in this folder, loaded by ul-mock.js in a browser\n"
    "// (never in Ultralight). A page can add its own layer in a\n"
    "// <script type=\"ul-mock\"> block. A scenario goes in scenarios/<name>.js,\n"
    "// shown when the page is opened with ?ul-scenario=<name>:\n"
    "// ul.scenario(\"<name>\", { ... });\n")
DATA_SCHEMA_NOTE = "// Values you leave out get placeholders from the schema.\n"
DATA_VALUES_NOTE = ("// The mockup starts from the app's values saved in ul-schema.js; values\n"
                    "// you set here go on top.\n")
DATA_PLACEHOLDERS_NOTE = "// Fields the app saved no value for get the placeholders below.\n"
HANDLER_NOTE = ("// An action without a handler logs to the console. Uncomment a handler to\n"
                "// give it behavior.\n")
PLACEHOLDERS = {"boolean": False, "integer": 0, "number": 0, "style-value": 0, "string": "",
                "color": "#000000"}


def schema_values(doc):
    """The models' values saved with the schema, or None when it has none."""
    values = (doc or {}).get("values")
    return values if isinstance(values, dict) else None


def placeholders(doc):
    """The value every model field has until the mock data sets it, for the fields the
    values saved with the schema leave out."""
    types = doc.get("types", {})

    def value_for(entry, enclosing):
        enum = entry.get("meta", {}).get("enum")
        if enum is not None:
            return enum.split(",")[0]
        leaf = entry.get("type")
        if leaf == "object":
            if "nullable" in entry.get("flags", []):
                return None
            return fill(entry.get("shape", ""), enclosing, None)
        if leaf == "list":
            # One placeholder row, except in a list of an enclosing type (a tree).
            if entry.get("shape") in enclosing:
                return []
            return [fill(entry.get("shape", ""), enclosing, None)]
        return PLACEHOLDERS.get(leaf)

    def fill(key, enclosing, saved):
        """`saved` is the object's saved values, or None."""
        if len(enclosing) > 8 or key not in types:
            return {}
        enclosing = enclosing + [key]
        out = {}
        for entry in types[key].get("entries", []):
            name = entry.get("name", "")
            if entry.get("type") == "action" or "internal" in entry.get("flags", []):
                continue
            if saved is not None and name in saved:
                if entry.get("type") == "object" and isinstance(saved[name], dict):
                    rest = fill(entry.get("shape", ""), enclosing, saved[name])
                    if rest:
                        out[name] = rest
                continue
            value = value_for(entry, enclosing)
            if value is not None or entry.get("type") == "object":
                out[name] = value
        return out

    values = schema_values(doc) or {}
    out = {}
    for name, key in doc.get("models", {}).items():
        saved = values.get(name) if isinstance(values.get(name), dict) else None
        fields = fill(key, [], saved)
        if fields or saved is None:
            out[name] = fields
    return out


def action_handlers(doc):
    """(name, parameter names) for each action a page can deliver: a model's own actions
    ("player.usePotion", handled as (player)) and the actions on the rows of its lists
    ("player.items.drop", handled as (item, player))."""
    types = doc.get("types", {})

    def actions(type_key):
        return [entry["name"] for entry in types.get(type_key, {}).get("entries", [])
                if entry.get("type") == "action" and "internal" not in entry.get("flags", [])]

    out = []
    for model, type_key in doc.get("models", {}).items():
        param = model if JS_IDENT.match(model) and model not in JS_RESERVED else "model"
        row_param = "row" if param == "item" else "item"
        for entry in types.get(type_key, {}).get("entries", []):
            if "internal" in entry.get("flags", []):
                continue
            if entry.get("type") == "action":
                out.append(("%s.%s" % (model, entry["name"]), [param]))
            elif entry.get("type") == "list":
                out += [("%s.%s.%s" % (model, entry["name"], action), [row_param, param])
                        for action in actions(entry.get("shape"))]
    return out


def handler_line(name, params):
    head = "// ul.onAction(%s," % json.dumps(name)
    tail = "(%s) => {});" % ", ".join(params)
    if len(head) + 1 + len(tail) <= MAX_COLUMNS:
        return "%s %s\n" % (head, tail)
    return "%s\n//   %s\n" % (head, tail)


def js_literal(value, depth):
    pad = "  " * (depth + 1)
    if isinstance(value, dict):
        if not value:
            return "{}"
        items = ["%s%s: %s,\n" % (pad, key if JS_IDENT.match(key) else json.dumps(key),
                                  js_literal(item, depth + 1))
                 for key, item in value.items()]
        return "{\n" + "".join(items) + "  " * depth + "}"
    if isinstance(value, list):
        if not value:
            return "[]"
        items = ["%s%s,\n" % (pad, js_literal(item, depth + 1)) for item in value]
        return "[\n" + "".join(items) + "  " * depth + "]"
    return json.dumps(value)


def render_data(doc):
    """The starter mock-data.js; `doc` is None without a schema."""
    layer = placeholders(doc) if doc else {}
    note = ""
    if doc and schema_values(doc) is None:
        note = DATA_SCHEMA_NOTE
    elif doc:
        note = DATA_VALUES_NOTE + (DATA_PLACEHOLDERS_NOTE if layer else "")
    text = DATA_HEADER + note
    text += "\nul.mock(%s);\n" % js_literal(layer, 0)
    handlers = action_handlers(doc) if doc else []
    if handlers:
        text += "\n" + HANDLER_NOTE + "".join(handler_line(*h) for h in handlers)
    return text


SCHEMA_HEADER = ("// The app's data-binding schema, for ul-mock-runtime.js. gen-mock-data.py\n"
                 "// rewrites this file on every run, so don't edit it.\n")


def render_schema(doc):
    """ul-schema.js: one registration call with the schema (null without one) and, when
    the schema holds the app's values, those values as the lowest layer of mock data."""
    if doc is None:
        return SCHEMA_HEADER + REGISTRATION + "null);\n"
    body = json.dumps({key: value for key, value in doc.items() if key != "values"},
                      indent=2)
    values = schema_values(doc)
    if values is not None:
        body += ",\n" + json.dumps(values, indent=2)
    return SCHEMA_HEADER + REGISTRATION + body + ");\n"


def previous_schema(schema_text):
    """The schema an earlier run wrote into ul-schema.js: None when it can't be read (or
    is in an older format), an empty schema when that run had none."""
    at = schema_text.find(REGISTRATION)
    if at == -1:
        return None
    try:
        doc, _ = json.JSONDecoder().raw_decode(schema_text, at + len(REGISTRATION))
    except ValueError:
        return None
    if doc is None:
        return {}
    if not isinstance(doc, dict) or doc.get("format") != "ul-schema":
        return None
    return doc


def schema_fields(doc):
    """{path: type} for every model ("model") and every field markup can address, row
    fields included ("player.items.name")."""
    types = doc.get("types", {})
    out = {}

    def walk(prefix, type_key, enclosing):
        if len(enclosing) > 8 or type_key in enclosing:
            return
        for entry in types.get(type_key, {}).get("entries", []):
            if "internal" in entry.get("flags", []):
                continue
            path = "%s.%s" % (prefix, entry.get("name", ""))
            out[path] = entry.get("type")
            if entry.get("type") in ("object", "list"):
                walk(path, entry.get("shape"), enclosing + [type_key])

    for model, type_key in doc.get("models", {}).items():
        out[model] = "model"
        walk(model, type_key, [])
    return out


def schema_changes(old_doc, new_doc):
    """One line per model or field added, removed, or changed in type. A field under an
    added or removed path is not listed on its own."""
    before, after = schema_fields(old_doc), schema_fields(new_doc)

    def parent_listed(path, fields, others):
        parent = path.rpartition(".")[0]
        return parent in fields and parent not in others

    lines = ["Added %s (%s)." % (path, kind) for path, kind in after.items()
             if path not in before and not parent_listed(path, after, before)]
    lines += ["Removed %s (%s)." % (path, kind) for path, kind in before.items()
              if path not in after and not parent_listed(path, before, after)]
    lines += ["Changed %s (%s -> %s)." % (path, before[path], kind)
              for path, kind in after.items() if path in before and before[path] != kind]
    return lines


def write_text(path, text):
    with open(path, "w", encoding="utf-8", newline="\n") as f:
        f.write(text)


def read_text(path):
    with open(path, encoding="utf-8") as f:
        return f.read()


def generate(schema_path, out_dir):
    doc = load_schema(schema_path) if schema_path else None
    here = os.path.dirname(os.path.abspath(__file__))
    sources = {}
    for name in (LOADER_NAME, RUNTIME_NAME):
        try:
            sources[name] = read_text(os.path.join(here, name))
        except OSError:
            raise SchemaError("%s is missing (it belongs beside this script)."
                              % os.path.join(here, name))
    if os.path.isdir(out_dir) and os.path.samefile(out_dir, here):
        raise SchemaError("The output folder is this script's own folder. Choose a different "
                          "folder.")
    data_text = render_data(doc)

    schema_file = os.path.join(out_dir, SCHEMA_NAME)
    previous = None
    if os.path.exists(schema_file):
        try:
            previous = previous_schema(read_text(schema_file))
        except OSError:
            pass

    os.makedirs(out_dir, exist_ok=True)
    for name, text in ((LOADER_NAME, sources[LOADER_NAME]),
                       (RUNTIME_NAME, sources[RUNTIME_NAME]),
                       (SCHEMA_NAME, render_schema(doc))):
        write_text(os.path.join(out_dir, name), text)
        print("Wrote %s" % os.path.join(out_dir, name))
    if previous is not None:
        for line in schema_changes(previous, doc or {}):
            print(line)
    data_path = os.path.join(out_dir, DATA_NAME)
    if os.path.exists(data_path):
        print("Kept %s (it already exists; delete it to start over)." % data_path)
    else:
        write_text(data_path, data_text)
        print("Wrote %s" % data_path)


# --- scenario ------------------------------------------------------------------------------

SCENARIO_NAME = re.compile(r"^[A-Za-z0-9_-]+$")


def render_scenario(doc, name):
    """scenarios/<name>.js: the values saved with the schema as one scenario."""
    return ("// The scenario %s, from values the app saved with its schema. Open a\n"
            "// page with ?ul-scenario=%s to show it.\n\nul.scenario(%s, %s);\n"
            % (json.dumps(name), name, json.dumps(name),
               js_literal(schema_values(doc), 0)))


def scenario(capture_path, name, out_dir):
    if not SCENARIO_NAME.match(name):
        raise SchemaError("Scenario names use only letters, digits, '-', and '_' (got %s)."
                          % json.dumps(name))
    doc = load_schema(capture_path)
    if schema_values(doc) is None:
        raise SchemaError("%s holds no values. Save it from the running app with "
                          "ctx.DumpSchema()." % capture_path)
    path = os.path.join(out_dir, name + ".js")
    if os.path.exists(path):
        raise SchemaError("%s already exists. Delete it or choose another name." % path)
    os.makedirs(out_dir, exist_ok=True)
    write_text(path, render_scenario(doc, name))
    print("Wrote %s" % path)


# --- check: the markup rules the page compiler applies, run on the page source -------------

UNIT_PIPES = ("px", "pct", "em", "rem", "vw", "vh", "deg", "ms", "s")
STYLE_LEAF_KINDS = ("number", "integer", "string", "style-value", "color")
FORMAT_PIPE_KINDS = ("boolean", "integer", "number", "string")
CAPTURABLE_KINDS = ("boolean", "integer", "number", "string", "color")
RESERVED_ATTR_TARGETS = ("slot", "is", "popover", "class", "style")
FORM_CONTROL_TAGS = ("input", "textarea", "select")
# Their text is script, CSS, or a control's initial value, so {{path}} there stays literal.
RAW_TEXT_TAGS = ("script", "style", "textarea")
TABLE_PART_TAGS = ("tr", "td", "th", "tbody", "thead", "tfoot", "caption", "col",
                   "colgroup")
TABLE_CONTAINER_TAGS = ("table", "tbody", "thead", "tfoot", "tr")

# Ultralight writes numbers and colors into style properties without parsing them, so the
# page compiler checks that the property takes the site's kind of value. The checker has no
# CSS engine; it knows the value kinds of these common properties and skips the others.
PIPE_VALUE_KIND = {"px": "length", "em": "length", "rem": "length", "vw": "length",
                   "vh": "length", "pct": "percent", "deg": "angle", "ms": "time",
                   "s": "time"}
FIX_PIPES = ("px", "pct", "deg", "ms")


def _style_kinds(kinds, *properties):
    return {prop: frozenset(kinds.split()) for prop in properties}


STYLE_PROPERTY_KINDS = {}
STYLE_PROPERTY_KINDS.update(_style_kinds(
    "length percent", "width", "height", "min-width", "min-height", "max-width",
    "max-height", "top", "right", "bottom", "left", "margin", "margin-top", "margin-right",
    "margin-bottom", "margin-left", "padding", "padding-top", "padding-right",
    "padding-bottom", "padding-left", "font-size", "gap", "row-gap", "column-gap",
    "border-radius", "border-top-left-radius", "border-top-right-radius",
    "border-bottom-left-radius", "border-bottom-right-radius", "flex-basis",
    "text-indent"))
STYLE_PROPERTY_KINDS.update(_style_kinds(
    "length", "border-width", "border-top-width", "border-right-width",
    "border-bottom-width", "border-left-width", "outline-width", "outline-offset"))
STYLE_PROPERTY_KINDS.update(_style_kinds("number length percent", "line-height"))
STYLE_PROPERTY_KINDS.update(_style_kinds("number percent", "opacity"))
STYLE_PROPERTY_KINDS.update(_style_kinds(
    "number", "z-index", "order", "flex-grow", "flex-shrink", "font-weight"))
STYLE_PROPERTY_KINDS.update(_style_kinds("angle", "rotate"))
STYLE_PROPERTY_KINDS.update(_style_kinds(
    "time", "transition-duration", "transition-delay", "animation-duration",
    "animation-delay"))
STYLE_PROPERTY_KINDS.update(_style_kinds(
    "color", "color", "background-color", "border-color", "border-top-color",
    "border-right-color", "border-bottom-color", "border-left-color", "outline-color",
    "caret-color", "accent-color", "text-decoration-color", "fill", "stroke"))


def style_sample_problem(prop, leaf_kind, pipe):
    """The page compiler's style value check, or "" when the site is fine (or unknown)."""
    takes = STYLE_PROPERTY_KINDS.get(prop)
    if takes is None:
        return ""
    if leaf_kind == "color":
        if "color" in takes:
            return ""
        taken = "a color"
    elif leaf_kind in ("integer", "number") or (leaf_kind == "style-value" and pipe):
        if PIPE_VALUE_KIND.get(pipe, "number") in takes:
            return ""
        taken = "a |%s value" % pipe if pipe else "a unitless number"
    else:
        return ""
    fixes = [] if leaf_kind == "color" else [
        candidate for candidate in FIX_PIPES if PIPE_VALUE_KIND[candidate] in takes]
    problem = "'%s' does not take %s." % (prop, taken)
    if fixes:
        problem += (" Use |" if pipe else " Add |") + " or |".join(fixes) + "."
    return problem

VOID_TAGS = frozenset("area base br col embed hr img input link meta param source track "
                      "wbr".split())

PATH_CHAR = re.compile(r"^[A-Za-z0-9_]$")
# Scanned over the raw source: HTML parsers lowercase attribute names, so an uppercase
# letter in a case-sensitive target (a class, attribute, property, or var name, or a DOM
# event type) is lost before anything else can see it.
RAW_UPPER_SUFFIX = re.compile(r"(?i)\bul-(?:class-|style-|var-|attr:|on:)([^\s=>\"'/]*)")


class Schema:
    def __init__(self, doc):
        self.models = doc.get("models", {})
        self.types = doc.get("types", {})

    def entries(self, type_key):
        return self.types.get(type_key, {}).get("entries", [])

    def find_entry(self, type_key, name):
        for entry in self.entries(type_key):
            if entry.get("name") == name:
                return entry
        return None


class ParsedPath:
    def __init__(self):
        self.negate = False
        self.segments = []
        self.pipe = ""


def parse_path(raw, allow_negate):
    """Dot-separated identifiers, an optional '!' prefix (boolean contexts only), and an
    optional '|pipe' suffix; never expressions."""
    out = ParsedPath()
    text = raw.strip(" \t\n\r\f")
    i = 0
    if i < len(text) and text[i] == "!":
        if not allow_negate:
            return None, "The '!' prefix works only on conditions (ul-show, ul-if, ul-class-*)."
        out.negate = True
        i += 1
    segment = ""
    while i < len(text):
        c = text[i]
        if c == "|":
            for c2 in text[i + 1:]:
                if not PATH_CHAR.match(c2):
                    return None, ("The pipe name has a character that isn't allowed (use only "
                                 "letters, digits, and '_').")
                out.pipe += c2
            break
        if c == ".":
            if not segment:
                return None, "The path has an empty segment."
            out.segments.append(segment)
            segment = ""
            i += 1
            continue
        if not PATH_CHAR.match(c):
            return None, ("The path has a character that isn't allowed (paths are "
                          "dot-separated field names, not expressions).")
        segment += c
        i += 1
    if segment:
        out.segments.append(segment)
    if not out.segments:
        return None, "The path is empty."
    return out, None


class Resolved:
    def __init__(self):
        self.entry = None       # The final entry.
        self.presence = False   # A condition satisfied by a nullable object.
        self.row_type = None    # A list's row type.
        self.in_row_scope = False
        self.scope_up = None    # Row-scope distance (None: page scope).
        self.hops = 0


def resolve_in_type(schema, type_key, segments, first, terminal, out):
    """Interior segments cross objects; the last must satisfy the terminal."""
    current = type_key
    for i in range(first, len(segments)):
        entry = schema.find_entry(current, segments[i])
        if entry is None:
            name = schema.types.get(current, {}).get("name")
            owner = "'%s'" % name if name else "The model"
            return "%s has no field '%s'." % (owner, segments[i])
        if "internal" in entry.get("flags", []):
            return "The field '%s' is internal, so markup cannot bind to it." % segments[i]
        last = i + 1 == len(segments)
        kind = entry.get("type")
        if not last:
            if kind != "object" or "shape" not in entry:
                return ("'%s' is not an object, so '%s' cannot be read through it."
                        % (segments[i], segments[i + 1]))
            out.hops += 1
            current = entry["shape"]
            continue
        out.entry = entry
        if terminal == "leaf":
            if kind in ("object", "list", "action"):
                return "'%s' is not a value (it is an object, list, or action)." % segments[i]
            return None
        if terminal == "condition":
            if kind == "boolean":
                return None
            if kind == "object" and "nullable" in entry.get("flags", []):
                out.presence = True
                return None
            return ("'%s' is not a boolean. Conditions take bool fields or nullable "
                    "sub-objects." % segments[i])
        if terminal == "list":
            if kind != "list" or "shape" not in entry:
                return "'%s' is not a list." % segments[i]
            out.row_type = entry["shape"]
            return None
        if terminal == "action":
            if kind != "action":
                return "'%s' is not an action." % segments[i]
            return None
    return "The path is empty."


def resolve_path(schema, row_scopes, segments, terminal, warn):
    """The head resolves in the innermost row scope outward, then in the bound names; a
    row field shadowing a bound name wins, with a warning."""
    head = segments[0]
    out = Resolved()
    for depth, scope_type in enumerate(reversed(row_scopes)):
        if schema.find_entry(scope_type, head) is None:
            continue
        if head in schema.models:
            warn("shadowing", "The row field '%s' shadows the bound model '%s' inside "
                              "this row." % (head, head))
        out.in_row_scope = True
        out.scope_up = depth
        return out, resolve_in_type(schema, scope_type, segments, 0, terminal, out)
    if head in schema.models:
        if len(segments) == 1:
            return out, ("'%s' is a bound model, not a value. Specify a field on the "
                         "model." % head)
        return out, resolve_in_type(schema, schema.models[head], segments, 1, terminal,
                                    out)
    return out, "'%s' is not a row field or a bound model." % head


class Node:
    def __init__(self, tag, attrs, line):
        self.tag = tag
        self.attrs = attrs      # (name, value) pairs in source order
        self.line = line
        self.children = []      # Node or Text


class Text:
    def __init__(self, data, line):
        self.data = data
        self.line = line


class TreeBuilder(html.parser.HTMLParser):
    def __init__(self):
        super().__init__(convert_charrefs=True)
        self.root = Node("#document", [], 0)
        self.stack = [self.root]

    def handle_starttag(self, tag, attrs):
        node = Node(tag, [(n, v if v is not None else "") for n, v in attrs],
                    self.getpos()[0])
        self.stack[-1].children.append(node)
        if tag not in VOID_TAGS:
            self.stack.append(node)

    def handle_startendtag(self, tag, attrs):
        self.stack[-1].children.append(
            Node(tag, [(n, v if v is not None else "") for n, v in attrs],
                 self.getpos()[0]))

    def handle_endtag(self, tag):
        for i in range(len(self.stack) - 1, 0, -1):
            if self.stack[i].tag == tag:
                del self.stack[i:]
                return

    def handle_data(self, data):
        self.stack[-1].children.append(Text(data, self.getpos()[0]))


class Finding:
    def __init__(self, path, line, severity, rule, message):
        self.path = path
        self.line = line
        self.severity = severity
        self.rule = rule
        self.message = message

    def render(self):
        return "%s:%d: %s: %s" % (self.path, self.line, self.severity, self.message)


class Checker:
    def __init__(self, schema, path):
        self.schema = schema
        self.path = path
        self.findings = []
        self.row_scopes = []  # Row type keys, innermost last.
        # Per row scope: whether Ultralight delivers the row's actions (its list is read
        # straight from a bound model, with no object hops), and whether its list has keys.
        self.row_delivers = []
        self.row_keyed = []

    def report(self, line, severity, rule, message):
        self.findings.append(Finding(self.path, line, severity, rule, message))

    def check(self, source):
        builder = TreeBuilder()
        builder.feed(source)
        builder.close()
        for match in RAW_UPPER_SUFFIX.finditer(source):
            if not any(c.isupper() for c in match.group(1)):
                continue
            line = source.count("\n", 0, match.start()) + 1
            self.report(line, "error", "uppercase-suffix",
                        "'%s': Binding suffixes must be lowercase with dashes. HTML "
                        "parsers lowercase attribute names, so the target is lost."
                        % match.group(0))
        self.walk(builder.root, suppress_if=True)
        return self.findings

    # The page compiler's order: ul-if first, then ul-for, then the element's other sites.
    def walk(self, node, suppress_if):
        if isinstance(node, Text):
            self.check_text(node)
            return
        if node.tag == "#document":
            for child in node.children:
                self.walk(child, suppress_if=False)
            return

        attrs = dict(node.attrs)
        if not suppress_if and "ul-if" in attrs:
            self.check_condition(node, "ul-if", attrs["ul-if"])
            del attrs["ul-if"]

        if "ul-for" in attrs:
            self.check_for(node, attrs["ul-for"])
            return

        self.check_element_sites(node)
        if node.tag in RAW_TEXT_TAGS:
            return
        for child in node.children:
            self.walk(child, suppress_if=False)

    def check_condition(self, node, attr, value):
        parsed, error = parse_path(value, allow_negate=True)
        if parsed is None or parsed.pipe:
            self.report(node.line, "error", "path",
                        '%s="%s": %s' % (attr, value,
                                         error or "Pipes don't apply to conditions."))
            return
        resolved, error = resolve_path(self.schema, self.row_scopes, parsed.segments,
                                       "condition", self.warner(node.line))
        if error:
            self.report(node.line, "error", "unresolved",
                        '%s="%s": %s' % (attr, value, error))

    def check_for(self, node, value):
        parsed, error = parse_path(value, allow_negate=False)
        row_type = None
        delivers = False
        keyed = False
        if parsed is None or parsed.pipe:
            self.report(node.line, "error", "path",
                        'ul-for="%s": %s' % (value,
                                             error or "Pipes don't apply to lists."))
        else:
            resolved, error = resolve_path(self.schema, self.row_scopes, parsed.segments,
                                           "list", self.warner(node.line))
            if error:
                self.report(node.line, "error", "unresolved",
                            'ul-for="%s": %s' % (value, error))
            else:
                row_type = resolved.row_type
                delivers = not resolved.in_row_scope and resolved.hops == 0
                keyed = "keyed" in (resolved.entry or {}).get("flags", [])

        template = None
        extra_children = False
        for child in node.children:
            if isinstance(child, Node) and child.tag == "template":
                if template is None:
                    template = child
            elif isinstance(child, Node) or (isinstance(child, Text)
                                             and child.data.strip()):
                extra_children = True
        if template is None:
            self.report(node.line, "error", "row-template",
                        'ul-for="%s": The container has no <template> row. Add a '
                        "<template> child holding the row markup." % value)
            return
        if extra_children:
            self.report(node.line, "warning", "for-container",
                        'ul-for="%s": Container children other than the <template> '
                        "are removed when the list renders." % value)

        roots = [c for c in template.children if isinstance(c, Node)]
        if len(roots) != 1:
            self.report(template.line, "error", "row-template",
                        'ul-for="%s": The row <template> must have exactly one root '
                        "element." % value)
            return
        row_root = roots[0]
        if row_root.tag in TABLE_PART_TAGS and node.tag not in TABLE_CONTAINER_TAGS:
            self.report(row_root.line, "error", "table-part",
                        "The row root <%s> requires a table container. Put ul-for on a "
                        "table container (HTML parsers move or drop table parts anywhere "
                        "else)." % row_root.tag)

        self.check_element_sites(node)
        if row_type is not None:
            self.row_scopes.append(row_type)
            self.row_delivers.append(delivers)
            self.row_keyed.append(keyed)
        self.walk(row_root, suppress_if=False)
        if row_type is not None:
            self.row_scopes.pop()
            self.row_delivers.pop()
            self.row_keyed.pop()

    def check_element_sites(self, node):
        for name, value in node.attrs:
            if not name.startswith("ul-") or name in ("ul-if", "ul-for"):
                continue
            self.check_binding_attr(node, name, value)

    def check_binding_attr(self, node, attr, value):
        line = node.line

        def bad(rule, detail, severity="error"):
            self.report(line, severity, rule, '%s="%s": %s' % (attr, value, detail))

        suffix = ""
        terminal = "leaf"
        allow_negate = False
        kind = None
        if attr == "ul-text":
            kind = "text"
        elif attr == "ul-show":
            kind, terminal, allow_negate = "show", "condition", True
        elif attr == "ul-value":
            kind = "value"
        elif attr.startswith("ul-class-"):
            kind, suffix, terminal, allow_negate = "class", attr[9:], "condition", True
        elif attr.startswith("ul-attr:"):
            kind, suffix = "attr", attr[8:]
        elif attr.startswith("ul-style-"):
            kind, suffix = "style", attr[9:]
        elif attr.startswith("ul-var-"):
            kind, suffix = "var", attr[7:]
        elif attr.startswith("ul-on:"):
            self.check_action(node, attr, value)
            return
        else:
            self.report(line, "error", "unknown-attr",
                        "Unknown binding attribute '%s'." % attr)
            return

        # `open` (<details>, <dialog>) is the one attribute that starts with "on" without
        # being an event handler.
        if kind == "attr" and (suffix in RESERVED_ATTR_TARGETS
                               or (suffix.startswith("on") and suffix != "open")):
            hint = {"class": " Use ul-class-* instead.", "style": " Use ul-style-* instead."}
            bad("reserved-target", "'%s' is a reserved attribute target.%s"
                % (suffix, hint.get(suffix, "")))
            return

        parsed, error = parse_path(value, allow_negate)
        if parsed is None:
            bad("path", error)
            return
        if parsed.pipe:
            if kind in ("style", "var"):
                if parsed.pipe not in UNIT_PIPES:
                    bad("pipe", "Unknown unit pipe '%s'." % parsed.pipe)
                    return
            else:
                bad("pipe", "Unit pipes work only in ul-style-* and ul-var-*. Format "
                            "pipes belong in {{ }} text bindings.")
                return

        resolved, error = resolve_path(self.schema, self.row_scopes, parsed.segments,
                                       terminal, self.warner(line))
        if error:
            bad("unresolved", error)
            return

        leaf_kind = (resolved.entry or {}).get("type")
        if kind == "value":
            if not (resolved.entry and "editable" in resolved.entry.get("flags", [])):
                bad("not-editable", "ul-value requires an Editable field.")
                return
            if node.tag not in FORM_CONTROL_TAGS:
                bad("not-a-control", "ul-value works only on form controls (input, textarea, "
                                    "select).")
                return
            capturable = (not resolved.in_row_scope and resolved.hops == 0
                          and leaf_kind in CAPTURABLE_KINDS)
            if not capturable:
                bad("outbound-only",
                    "This ul-value only writes to the control for now. Two-way capture "
                    "supports only root-level bool, number, string, and color fields.",
                    "warning")
        if kind in ("style", "var") and leaf_kind not in STYLE_LEAF_KINDS:
            bad("kind-mismatch",
                "Style bindings take number, style-value, color, or string fields.")
            return
        if kind == "style":
            problem = style_sample_problem(suffix, leaf_kind, parsed.pipe)
            if problem:
                bad("style-unit", problem)

    def check_action(self, node, attr, value):
        # ul-on:<event>[.prevent]; submit always prevents the default action.
        for modifier in attr[6:].split(".")[1:]:
            if modifier != "prevent":
                self.report(node.line, "error", "on-modifier",
                            "%s=\"%s\": Unknown modifier '.%s' (the only modifier is "
                            "'.prevent')." % (attr, value, modifier))
                return
        parsed, error = parse_path(value, allow_negate=False)
        if parsed is None or parsed.pipe:
            self.report(node.line, "error", "path",
                        '%s="%s": %s' % (attr, value,
                                         error or "Pipes don't apply to actions."))
            return
        resolved, error = resolve_path(self.schema, self.row_scopes, parsed.segments,
                                       "action", self.warner(node.line))
        if error:
            self.report(node.line, "error", "unresolved",
                        '%s="%s": %s' % (attr, value, error))
            return
        deliverable = (resolved.hops == 0
                       and (not resolved.in_row_scope
                            or (resolved.scope_up == 0 and self.row_delivers[-1])))
        if not deliverable:
            self.report(node.line, "warning", "not-deliverable",
                        '%s="%s": This action is recorded but cannot be delivered yet '
                        "(actions reached through an object field or on nested lists are "
                        "not supported)."
                        % (attr, value))
        elif resolved.in_row_scope and not self.row_keyed[-1]:
            self.report(node.line, "warning", "unkeyed-row-action",
                        '%s="%s": This row action is on a list without a key and finds '
                        "its row by position, so it reaches a different row if rows are "
                        "added or removed before the next Sync. Declare a key on the list."
                        % (attr, value))

    def check_text(self, text):
        data = text.data
        open_at = data.find("{{")
        while open_at != -1:
            close_at = data.find("}}", open_at + 2)
            if close_at == -1:
                self.report(text.line, "warning", "mustache",
                            "The '{{' is unterminated (the rest of this text stays "
                            "literal).")
                return
            inner = data[open_at + 2:close_at]
            parsed, error = parse_path(inner, allow_negate=False)
            if parsed is None:
                self.report(text.line, "error", "path", "{{%s}}: %s" % (inner, error))
            else:
                resolved, error = resolve_path(self.schema, self.row_scopes,
                                               parsed.segments, "leaf",
                                               self.warner(text.line))
                if error:
                    self.report(text.line, "error", "unresolved",
                                "{{%s}}: %s" % (inner, error))
                elif parsed.pipe:
                    leaf_kind = (resolved.entry or {}).get("type")
                    if leaf_kind not in FORMAT_PIPE_KINDS:
                        self.report(text.line, "warning", "pipe",
                                    "{{%s}}: Format pipes take boolean, number, or "
                                    "string fields, so the value is shown unformatted."
                                    % inner)
            open_at = data.find("{{", close_at + 2)

    def warner(self, line):
        def warn(rule, message):
            self.report(line, "warning", rule, message)
        return warn


def check_source(schema_doc, path, source):
    """The findings for one page's source, in document order."""
    return Checker(Schema(schema_doc), path).check(source)


def check(pages, schema_path, strict):
    doc = load_schema(schema_path)
    findings = []
    for page in pages:
        try:
            with open(page, encoding="utf-8") as f:
                source = f.read()
        except OSError as error:
            raise SchemaError("Cannot read %s: %s." % (page, error.strerror))
        findings.extend(check_source(doc, page, source))
    for finding in findings:
        print(finding.render())
    failing = ("error", "warning") if strict else ("error",)
    return 1 if any(f.severity in failing for f in findings) else 0


# --- command line --------------------------------------------------------------------------

def main(argv=None):
    argv = list(sys.argv[1:] if argv is None else argv)
    if argv and argv[0] not in COMMANDS and argv[0] not in ("-h", "--help"):
        argv.insert(0, "generate")
    parser = argparse.ArgumentParser(prog="gen-mock-data.py", description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    commands = parser.add_subparsers(dest="command", required=True)
    gen = commands.add_parser("generate",
                              help="write ul-mock.js, ul-mock-runtime.js, ul-schema.js, "
                                   "and mock-data.js")
    gen.add_argument("schema", nargs="?",
                     help="the schema JSON (ctx.DumpSchema() output); without it, value "
                          "types come from the mock data")
    gen.add_argument("-o", "--output", default=".",
                     help="the folder to write to (default: the current folder)")
    chk = commands.add_parser("check", help="check pages against the schema")
    chk.add_argument("pages", nargs="+", help="HTML pages to check")
    chk.add_argument("--schema", required=True,
                     help="the schema JSON (ctx.DumpSchema() output)")
    chk.add_argument("--strict", action="store_true", help="warnings also fail the check")
    scn = commands.add_parser("scenario",
                              help="write scenarios/<name>.js from a schema saved with "
                                   "the app's values")
    scn.add_argument("capture", help="the schema JSON (ctx.DumpSchema() output)")
    scn.add_argument("--name", required=True, help="the scenario name")
    scn.add_argument("-o", "--output", default=".",
                     help="the scenarios folder to write to (default: the current folder)")
    args = parser.parse_args(argv)
    try:
        if args.command == "generate":
            generate(args.schema, args.output)
            return 0
        if args.command == "scenario":
            scenario(args.capture, args.name, args.output)
            return 0
        return check(args.pages, args.schema, args.strict)
    except SchemaError as error:
        sys.stderr.write("error: %s\n" % error)
        return 2


if __name__ == "__main__":
    sys.exit(main())
