#!/usr/bin/env python3
"""Generate TypeScript declarations from your app's JS API schema.

Why use it:
Page scripts can call your exposed C++ functions (js::API). The generated .d.ts
file gives your editor autocomplete and type checking for those calls, classes,
and events. Text from js::Doc shows as hover documentation. Misspelled function
names and wrong argument types appear in your editor instead of causing a
TypeError at runtime.

Usage:
    python gen-typescript.py schema.json -o types.d.ts

Where the schema comes from:
    api.schema()         your exposed functions, classes, and events, as JSON
    api.DumpSchema(path) the same JSON, written to a file

Recommended workflow:
Write the schema from a debug build (or behind a flag).

Run this script as a build step so the types follow your bindings.

Add the .d.ts to your web project. Use the include setting in tsconfig.json (or
jsconfig.json), or add a /// <reference path="types.d.ts" /> line in a plain
JavaScript file.

For data-binding schemas (from ctx.schema() or ctx.DumpSchema() on a
dom::data::Context), use gen-mock-data.py instead.
"""

import argparse
import json
import sys

INDENT = "  "


class SchemaError(Exception):
    pass


def type_expr(expr):
    """Render a schema type expression as TypeScript."""
    if isinstance(expr, str):
        if expr.startswith("#"):
            return expr[1:].replace(".", "_")
        return {
            "boolean": "boolean",
            "number": "number",
            "integer": "number",
            "string": "string",
            "color": "string",
            "style-value": "string",
            "void": "void",
            "any": "unknown",
            "arraybuffer": "ArrayBuffer",
            "null": "null",
            "undefined": "undefined",
        }.get(expr, expr)  # Unknown strings pass through as opaque named types.
    if isinstance(expr, dict) and len(expr) == 1:
        key, inner = next(iter(expr.items()))
        if key == "typedarray":
            names = {
                "int8": "Int8Array", "uint8": "Uint8Array", "uint8clamped": "Uint8ClampedArray",
                "int16": "Int16Array", "uint16": "Uint16Array", "int32": "Int32Array",
                "uint32": "Uint32Array", "float32": "Float32Array", "float64": "Float64Array",
                "bigint64": "BigInt64Array", "biguint64": "BigUint64Array",
            }
            if inner not in names:
                raise SchemaError("unknown typed-array element type: %r" % (inner,))
            return names[inner]
        if key == "optional":
            return type_expr(inner) + " | undefined"
        if key == "array":
            item = type_expr(inner)
            return ("(%s)[]" % item) if (" " in item) else (item + "[]")
        if key == "map":
            return "Record<string, %s>" % type_expr(inner)
        if key == "union":
            return " | ".join(type_expr(alt) for alt in inner)
        if key == "fn":
            return "(%s) => %s" % (params_list(inner.get("params", [])),
                                   type_expr(inner.get("returns", "void")))
        if key == "promise":
            return "Promise<%s>" % type_expr(inner)
    raise SchemaError("unrenderable type expression: %r" % (expr,))


def is_optional_expr(expr):
    return isinstance(expr, dict) and len(expr) == 1 and "optional" in expr


def param_entry(param, index, trailing_optional):
    name = param.get("name") or ("arg%d" % index)
    expr = param.get("type", "any")
    if is_optional_expr(expr):
        # TypeScript's '?' form is only legal when no required parameter follows
        # (TS1016); a mid-list optional renders as an explicit undefined union.
        if trailing_optional:
            return "%s?: %s" % (name, type_expr(expr["optional"]))
        return "%s: %s | undefined" % (name, type_expr(expr["optional"]))
    return "%s: %s" % (name, type_expr(expr))


def params_list(params):
    entries = []
    trailing_optional = True
    for i in range(len(params) - 1, -1, -1):
        trailing_optional = trailing_optional and is_optional_expr(params[i].get("type", "any"))
        entries.append(param_entry(params[i], i, trailing_optional))
    return ", ".join(reversed(entries))


def signature(entry):
    """Render '(params): returns' for a function-like entry (async wraps in Promise)."""
    params = params_list(entry.get("params", []))
    returns = entry.get("returns", "void")
    rendered = type_expr(returns)
    if entry.get("async"):
        if isinstance(returns, dict) and len(returns) == 1 and "promise" in returns:
            pass  # Already explicit.
        else:
            rendered = "Promise<%s>" % rendered
    return "(%s): %s" % (params, rendered)


def function_decls(entry):
    overloads = entry.get("overloads")
    if overloads:
        return [signature(dict(entry, **o, overloads=None)) for o in overloads]
    return [signature(entry)]


def doc_comment(entry):
    """The TSDoc line for an entry's `doc` string, as a 0- or 1-element list."""
    text = entry.get("doc") if isinstance(entry, dict) else None
    if isinstance(text, str) and text:
        return ["/** %s */" % " ".join(text.split()).replace("*/", "*\\/")]
    return []


class NamespaceNode:
    def __init__(self):
        self.children = {}   # name -> NamespaceNode
        self.lines = []      # rendered member declarations, registration order

    def at(self, segments):
        node = self
        for segment in segments:
            node = node.children.setdefault(segment, NamespaceNode())
        return node

    def render(self, out, depth):
        pad = INDENT * depth
        for line in self.lines:
            out.append(pad + line)
        for name, child in self.children.items():
            out.append("%snamespace %s {" % (pad, name))
            child.render(out, depth + 1)
            out.append(pad + "}")


def render_class(name, shape, depth):
    pad = INDENT * depth
    lines = ["%sclass %s {" % (pad, name)]
    inner = pad + INDENT
    ctor = shape.get("ctor")
    if ctor is None:
        lines.append(inner + "private constructor();")
    else:
        lines.append("%sconstructor(%s);" % (inner, params_list(ctor.get("params", []))))
    for method_name, method in shape.get("methods", {}).items():
        lines.extend(inner + line for line in doc_comment(method))
        for sig in function_decls(method):
            lines.append("%s%s%s;" % (inner, method_name, sig))
    for prop_name, prop in shape.get("properties", {}).items():
        prefix = "readonly " if prop.get("readonly") else ""
        lines.extend(inner + line for line in doc_comment(prop))
        lines.append("%s%s%s: %s;" % (inner, prefix, prop_name, type_expr(prop.get("type", "any"))))
    for static_name, method in shape.get("statics", {}).items():
        lines.extend(inner + line for line in doc_comment(method))
        for sig in function_decls(method):
            lines.append("%sstatic %s%s;" % (inner, static_name, sig))
    lines.append(pad + "}")
    return lines


def check_envelope(doc):
    """Refuse anything but a version 1 JS API schema, with a message that says what to do."""
    if not isinstance(doc, dict):
        raise SchemaError("this is not a JS API schema")
    if doc.get("format") == "uldd-schema":
        raise SchemaError("this is a data-binding schema in an older format; save it again "
                          "with ctx.DumpSchema() and use gen-mock-data.py for it")
    if "uljs" in doc:
        raise SchemaError("this schema uses an older format; save it again with the current "
                          "library (api.DumpSchema())")
    if doc.get("format") != "ul-schema":
        raise SchemaError("this is not a JS API schema (expected the output of api.schema() "
                          "or api.DumpSchema())")
    if doc.get("api") == "data":
        raise SchemaError("this is a data-binding schema (from ctx.schema()); use "
                          "gen-mock-data.py for it")
    if doc.get("api") != "js":
        raise SchemaError("this is not a JS API schema (expected the output of api.schema() "
                          "or api.DumpSchema())")
    if doc.get("version") != 1:
        raise SchemaError("this JS API schema is version %r; this script reads version 1"
                          % (doc.get("version"),))


def generate(doc):
    check_envelope(doc)
    root_name = doc.get("root")
    if not root_name:
        raise SchemaError("document has no root")
    types = doc.get("types", {})

    root = NamespaceNode()
    for path, entry in doc.get("bindings", {}).items():
        segments = path.split(".")
        node = root.at(segments[:-1])
        name = segments[-1]
        kind = entry.get("kind")
        if kind == "function":
            node.lines.extend(doc_comment(entry))
            for sig in function_decls(entry):
                node.lines.append("function %s%s;" % (name, sig))
        elif kind == "constant":
            node.lines.extend(doc_comment(entry))
            node.lines.append("const %s: %s;" % (name, type_expr(entry.get("type", "any"))))
        elif kind == "property":
            keyword = "const" if entry.get("readonly") else "let"
            node.lines.extend(doc_comment(entry))
            node.lines.append("%s %s: %s;" % (keyword, name, type_expr(entry.get("type", "any"))))
        elif kind == "class":
            shape_ref = entry.get("shape", "")
            shape = types.get(shape_ref[1:], {}) if shape_ref.startswith("#") else {}
            node.lines.extend(line[len(INDENT):] if line.startswith(INDENT) else line
                              for line in render_class(name, shape, 1))
        elif kind == "namespace":
            node.at([name])  # Materialize; namespace docs are not emitted.
        # Unknown kinds are ignored (forward compatibility).

    for path, event in doc.get("events", {}).items():
        segments = path.split(".")
        node = root.at(segments[:-1])
        leaf = segments[-1]
        params = params_list(event.get("params", []))
        node.lines.extend(doc_comment(event))
        node.lines.append('function on(event: "%s", fn: (%s) => void): void;' % (leaf, params))
        node.lines.append('function once(event: "%s", fn: (%s) => void): void;' % (leaf, params))
        node.lines.append('function off(event: "%s", fn?: (%s) => void): void;' % (leaf, params))

    out = ["declare namespace %s {" % root_name]
    root.render(out, 1)
    out.append("}")

    for type_name, shape in types.items():
        kind = shape.get("kind")
        if kind == "object":
            out.append("interface %s {" % type_name)
            for field_name, field in shape.get("fields", {}).items():
                if isinstance(field, dict) and "type" in field:
                    expr, optional = field["type"], "default" in field
                else:
                    expr, optional = field, False
                if isinstance(expr, dict) and len(expr) == 1 and "optional" in expr:
                    expr, optional = expr["optional"], True
                out.append("%s%s%s: %s;" % (INDENT, field_name, "?" if optional else "",
                                            type_expr(expr)))
            out.append("}")
        elif kind == "enum":
            out.append("type %s = %s;"
                       % (type_name, " | ".join('"%s"' % v for v in shape.get("values", []))))
        # classShape entries are emitted at their binding site; unknown kinds are ignored.

    return "\n".join(out) + "\n"


def main():
    parser = argparse.ArgumentParser(description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("input", help="schema JSON file (- for stdin)")
    parser.add_argument("-o", "--output", help="output file (default stdout)")
    args = parser.parse_args()
    data = sys.stdin.read() if args.input == "-" else open(args.input, encoding="utf-8").read()
    try:
        text = generate(json.loads(data))
    except SchemaError as error:
        sys.stderr.write("error: %s\n" % error)
        return 1
    if args.output:
        with open(args.output, "w", encoding="utf-8", newline="\n") as f:
            f.write(text)
    else:
        sys.stdout.write(text)
    return 0


if __name__ == "__main__":
    sys.exit(main())
