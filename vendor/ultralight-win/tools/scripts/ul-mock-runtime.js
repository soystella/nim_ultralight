/*
 * ul-mock-runtime.js: renders Ultralight data-bound pages in any browser from mock data.
 *
 * Renders the data-binding markup ({{path}}, ul-text, ul-if, ul-for, ul-on, ul-value, and
 * the rest) from mock data, so you can build and style a bound page without running
 * your app. Pages load it through ul-mock.js, which loads nothing inside Ultralight.
 *
 * Setting it up:
 *
 *   1. Have your app write its schema:  ctx.DumpSchema("schema.json");
 *   2. Run  python gen-mock-data.py schema.json -o ui/  to write ui/ul-mock.js,
 *      ui/ul-mock-runtime.js (this file), and ui/ul-schema.js (your schema), all three
 *      rewritten every run, and ui/mock-data.js (mock data for you to edit, written
 *      only when it doesn't exist yet).
 *   3. Add one tag to the page and open it in a browser:
 *        <script src="ul-mock.js"></script>
 *
 * Mock data is plain data set in layers: the app's values saved with the schema first,
 * then mock-data.js, then the page's own layers (see ul-mock.js), then a scenario. With
 * the schema, every model exists (values no layer sets get placeholders), actions
 * without a handler log to the console, and schema Vars apply. A value the schema
 * doesn't allow (an unknown model or field, or a value of the wrong type) is an error
 * and is not stored, so the field keeps its placeholder or its previous value. That
 * holds for the saved values, for mock data, and for later changes through ul.data.
 * Without a schema, value types come from the mock data.
 *
 * Problems print to the console with the file or page they came from. The ones found
 * while the page loads print once it has rendered, as one list of errors and one of
 * warnings; later ones print as they happen, naming the file and line that caused them.
 *
 *   ul.mock({ player: {...} })   Merge mock data into the models: objects merge field by
 *                                field, arrays and other values replace, later calls win.
 *   ul.data                      The models. ul.data.player is live: changing it updates
 *                                the page. Assigning ul.data.player replaces its data.
 *   ul.onAction(name, fn)        Handle an action. The name is the model name plus the
 *                                name your app handles: "player.usePotion" calls
 *                                fn(player), and the row action "player.items.drop"
 *                                calls fn(item, player).
 *   ul.onChange(path, fn)        Handle edits to a ul-value field such as "deck.volume":
 *                                fn(value, deck). Store the value to accept it; a value
 *                                the handler doesn't store reverts in the control.
 *                                Without a handler, edits write the model.
 *   ul.defineFormat(name, fn)    Register a format pipe for {{path|name}}.
 *   ul.scenario(name, data)      Register a scenario: mock data in the ul.mock() shape,
 *                                checked now, or a function that may call ul.mock(),
 *                                ul.onAction(), ul.onChange(), and ul.defineFormat().
 *                                Names use letters, digits, '-', and '_'.
 *   ul.setScenario(name)         Show a scenario. The models go back to the page's mock
 *                                data, handlers and formats a scenario function
 *                                registered go away, then the scenario applies; null
 *                                shows the page's mock data alone. For a name no file
 *                                has registered, scenarios/<name>.js loads first, from
 *                                the folder of ul-mock.js. Returns a promise that
 *                                resolves once the scenario shows. Open the page with
 *                                ?ul-scenario=name to start in a scenario.
 *   ul.ready                     A promise that resolves after the first update (in
 *                                Ultralight too).
 *   ul.actions                   Every action a ul-on fired, in order: { name, row }
 *                                (`name` is the ul.onAction name; `row` is the row for a
 *                                row action, else null).
 *   ul.errors                    Every error found so far, in order: { source, message }.
 *                                Empty inside Ultralight.
 *   ul.native                    True inside Ultralight.
 *
 * Differences from Ultralight: rows of a keyed list match by object identity, so
 * replacing a row with an equal copy re-creates it; and updates apply on the next
 * microtask.
 */
(() => {
  'use strict';

  const NATIVE = /\bUltralight\//.test(navigator.userAgent);
  const SCHEMA_HOOK = Symbol.for('ul-mock.schema');
  const LOADER_HOOK = Symbol.for('ul-mock.loader');

  function readyPromiseViaClass() {
    return new Promise((resolve) => {
      const root = document.documentElement;
      if (root && root.classList.contains('ul-ready')) {
        resolve();
        return;
      }
      const observer = new MutationObserver(() => {
        if (document.documentElement.classList.contains('ul-ready')) {
          observer.disconnect();
          resolve();
        }
      });
      observer.observe(document.documentElement, {
        attributes: true,
        attributeFilter: ['class'],
      });
    });
  }

  if (NATIVE) {
    // Ultralight can define `ul` for its own APIs, so extend it rather than replace it.
    // ul-mock.js defines the same members.
    const inert = () => {};
    Object.assign(window.ul ??= {}, {
      native: true,
      ready: readyPromiseViaClass(),
      data: {},
      actions: [],
      errors: [],
      mock: inert, onAction: inert, onChange: inert, defineFormat: inert, scenario: inert,
      setScenario: () => Promise.resolve(),
    });
    return;
  }

  // ul-mock.js installs `ul` first and queues calls until this file arrives; this file
  // then takes over the same object. Loaded on its own, it installs `ul` itself.
  const loader = window.ul?.[LOADER_HOOK] ?? null;
  const api = loader ? window.ul : { data: {}, actions: [], errors: [] };

  // -- Diagnostics ---------------------------------------------------------------------
  //
  // Every problem goes through report(), once per level and `key`: by default its source
  // and message, while a problem named after a handler or a field prints once wherever
  // it comes from. Errors also go to ul.errors. Problems found before the first update
  // are held and then printed as one summary per level, so a captured log gets each list
  // whole; later ones print as they happen.

  const PAGE = decodeURIComponent(location.pathname.split('/').pop()) || 'the page';
  const reported = new Set();
  let held = [];

  function report(level, source, message, key = source + '\n' + message) {
    if (reported.has(level + '\n' + key)) return;
    reported.add(level + '\n' + key);
    if (level === 'error') api.errors.push({ source, message });
    if (held) held.push({ level, source, message });
    else console[level === 'error' ? 'error' : 'warn']('[ul-mock] ' + source + ': ' + message);
  }

  function printLoadSummary() {
    if (!held) return;
    const problems = held;
    held = null;
    for (const level of ['error', 'warning']) {
      const bySource = new Map(); // In order of each source's first problem.
      let count = 0;
      for (const problem of problems) {
        if (problem.level !== level) continue;
        count++;
        if (!bySource.has(problem.source)) bySource.set(problem.source, []);
        bySource.get(problem.source).push(problem.message);
      }
      if (!count) continue;
      let text = '[ul-mock] ' + count + ' ' + level + (count === 1 ? '' : 's')
        + (level === 'error' ? ' (see ul.errors)' : '');
      for (const [source, messages] of bySource) {
        for (const message of messages) text += '\n  ' + source + ': ' + message;
      }
      console[level === 'error' ? 'error' : 'warn'](text);
    }
  }

  // Where the running code came from: the name ul-mock.js gave the file or block that is
  // running, else the first stack frame outside ul-mock*.js as file:line, else the handler
  // or scenario running, else the console.
  let running = null;   // eg "ul.onAction('player.usePotion')" while that handler runs
  let replaying = null; // The Error ul-mock.js recorded for the queued call being replayed

  function whereNow() {
    if (!replaying) {
      const script = document.currentScript;
      const name = script && loader?.sources.get(script);
      if (name) return name;
    }
    return frameSource(replaying ?? captureStack()) ?? running ?? 'console';
  }

  function captureStack() {
    // Nested data can put many of this file's frames above the caller's.
    const limit = Error.stackTraceLimit;
    Error.stackTraceLimit = 50;
    const error = new Error();
    Error.stackTraceLimit = limit;
    return error;
  }

  const OWN_SCRIPT = /\/ul-mock[^/]*\.js$/;

  // "mock-data.js:14" for the first stack frame outside ul-mock*.js, or null when that
  // frame has no file (code typed into the console, or eval). Frames of built-in
  // functions have no position and are skipped.
  function frameSource(error) {
    for (const line of String(error.stack).split('\n')) {
      let at = line.trim();
      if (at.startsWith('at ')) {
        at = at.slice(3);
        const open = at.indexOf('(');
        if (open !== -1 && at.endsWith(')')) at = at.slice(open + 1, -1);
      } else if (at.includes('@')) {
        at = at.slice(at.lastIndexOf('@') + 1);
      } else {
        continue;
      }
      // An eval frame names where the eval was called first and its own position last.
      at = at.slice(at.lastIndexOf(', ') + 1).trim();
      const position = /^(.+):(\d+):\d+$/.exec(at);
      if (!position) continue;
      if (!/^(https?|file):\S*$/.test(position[1])) return null;
      const url = position[1].replace(/[?#].*$/, '');
      if (OWN_SCRIPT.test(url)) continue;
      return relativeToPage(url) + ':' + position[2];
    }
    return null;
  }

  function relativeToPage(url) {
    const target = new URL(url);
    if (target.protocol !== location.protocol || target.host !== location.host) return url;
    const from = location.pathname.split('/').slice(0, -1);
    const to = target.pathname.split('/');
    let common = 0;
    while (common < from.length && common < to.length - 1 && from[common] === to[common]) {
      common++;
    }
    return decodeURIComponent('../'.repeat(from.length - common)
      + to.slice(common).join('/'));
  }

  function runAs(label, fn) {
    const outer = running;
    running = label;
    try {
      return fn();
    } finally {
      running = outer;
    }
  }

  // -- Paths ---------------------------------------------------------------------------

  const PATH_CHAR = /^[A-Za-z0-9_]$/;

  function parsePath(raw, allowNegate) {
    const out = { negate: false, segments: [], pipe: '' };
    const text = String(raw).replace(/^[ \t\n\r\f]+|[ \t\n\r\f]+$/g, '');
    let i = 0;
    if (i < text.length && text[i] === '!') {
      if (!allowNegate) {
        return { error: "The '!' prefix works only on conditions (ul-show, ul-if, ul-class-*)." };
      }
      out.negate = true;
      i++;
    }
    let segment = '';
    while (i < text.length) {
      const c = text[i];
      if (c === '|') {
        for (const c2 of text.slice(i + 1)) {
          if (!PATH_CHAR.test(c2)) {
            return {
              error: "The pipe name has a character that isn't allowed (use only letters, "
                + "digits, and '_').",
            };
          }
          out.pipe += c2;
        }
        break;
      }
      if (c === '.') {
        if (!segment) return { error: 'The path has an empty segment.' };
        out.segments.push(segment);
        segment = '';
        i++;
        continue;
      }
      if (!PATH_CHAR.test(c)) {
        return {
          error: "The path has a character that isn't allowed (paths are dot-separated field "
            + 'names, not expressions).',
        };
      }
      segment += c;
      i++;
    }
    if (segment) out.segments.push(segment);
    if (!out.segments.length) return { error: 'The path is empty.' };
    return out;
  }

  // -- Kinds and units -----------------------------------------------------------------

  // Without a schema, kinds come from the mock values: null is an absent nullable
  // object. Actions are never mock values (see resolveInferredAction).
  function kindOf(value) {
    if (typeof value === 'boolean') return 'boolean';
    if (typeof value === 'number') return 'number';
    if (typeof value === 'string') return 'string';
    if (Array.isArray(value)) return 'list';
    if (value === null) return 'null';
    if (typeof value === 'object') return 'object';
    return 'unknown';
  }

  const UNIT_SUFFIX = {
    px: 'px', pct: '%', em: 'em', rem: 'rem', vw: 'vw', vh: 'vh',
    deg: 'deg', ms: 'ms', s: 's',
  };
  const STYLE_LEAF_KINDS = ['integer', 'number', 'string', 'style-value', 'color'];
  const FORMAT_PIPE_KINDS = ['boolean', 'integer', 'number', 'string'];
  const CAPTURABLE_KINDS = ['boolean', 'integer', 'number', 'string', 'color'];
  const RESERVED_ATTR_TARGETS = ['slot', 'is', 'popover', 'class', 'style'];
  // `open` (<details>, <dialog>) is the one attribute that starts with "on" without being an
  // event handler.
  const isReservedAttrTarget = (name) =>
    RESERVED_ATTR_TARGETS.includes(name) || (name.startsWith('on') && name !== 'open');
  const reservedAttrTargetProblem = (name) => "'" + name + "' is a reserved attribute target."
    + (name === 'class' ? ' Use ul-class-* instead.'
      : name === 'style' ? ' Use ul-style-* instead.' : '');

  // Ultralight writes numbers and colors into style properties without parsing them, so it
  // checks once, with a sample of the site's unit, that the property takes that kind of value.
  function styleSampleProblem(property, leafKind, pipe) {
    let taken;
    if (leafKind === 'color') {
      if (CSS.supports(property, '#000')) return '';
      taken = 'a color';
    } else if (leafKind === 'integer' || leafKind === 'number'
      || (leafKind === 'style-value' && pipe)) {
      if (CSS.supports(property, '1' + (pipe ? UNIT_SUFFIX[pipe] : ''))) return '';
      taken = pipe ? 'a |' + pipe + ' value' : 'a unitless number';
    } else {
      return '';
    }
    const fixes = leafKind === 'color' ? [] : ['px', 'pct', 'deg', 'ms']
      .filter((candidate) => CSS.supports(property, '1' + UNIT_SUFFIX[candidate]));
    let problem = "'" + property + "' does not take " + taken + '.';
    if (fixes.length) problem += (pipe ? ' Use |' : ' Add |') + fixes.join(' or |') + '.';
    return problem;
  }

  const isRecord = (value) =>
    typeof value === 'object' && value !== null && !Array.isArray(value);

  // Colors as Ultralight writes them into text: #rrggbb, or #rrggbbaa when translucent.
  // Null for text that isn't a CSS color.
  const colorCache = new Map();
  let colorCanvas = null;
  function colorHex(text) {
    if (typeof text !== 'string') return null;
    if (colorCache.has(text)) return colorCache.get(text);
    let hex = null;
    if (CSS.supports('color', text)) {
      colorCanvas ??= document.createElement('canvas').getContext('2d');
      colorCanvas.fillStyle = '#000000';
      colorCanvas.fillStyle = text;
      const normalized = String(colorCanvas.fillStyle);
      const rgba = /^rgba?\(([^)]*)\)$/.exec(normalized);
      if (rgba) {
        const [r, g, b, a = 1] = rgba[1].split(',').map(Number);
        const byte = (n) => Math.round(n).toString(16).padStart(2, '0');
        hex = '#' + byte(r) + byte(g) + byte(b) + (a < 1 ? byte(a * 255) : '');
      } else {
        hex = normalized.startsWith('#') ? normalized : text;
      }
    }
    colorCache.set(text, hex);
    return hex;
  }

  // -- Schema --------------------------------------------------------------------------
  //
  // ul-schema.js registers the app's schema (the JSON from ctx.schema() or
  // ctx.DumpSchema()). With a schema, paths resolve against its types instead of the mock
  // values, every model exists from the start, and values are checked before they are
  // stored. Each entry names its value type in `type` and, for an object or a list, the
  // key of its type in `shape`.

  let schema = null;

  const hasFlag = (entry, flag) => (entry.flags || []).includes(flag);
  const typeEntries = (typeKey) => (schema.types[typeKey] || {}).entries || [];
  const findEntry = (typeKey, name) =>
    typeEntries(typeKey).find((entry) => entry.name === name) || null;
  const typeName = (typeKey) => (schema.types[typeKey] || {}).name || 'the model';
  // How a markup problem names a type, the way Ultralight does: the quoted type name, or
  // "The model" for an unnamed type.
  const typeLabel = (typeKey) => {
    const name = (schema.types[typeKey] || {}).name;
    return name ? "'" + name + "'" : 'The model';
  };
  const noFieldProblem = (ownerLabel, field) => ownerLabel + " has no field '" + field + "'.";
  const enumNames = (entry) =>
    (entry.meta && typeof entry.meta.enum === 'string' ? entry.meta.enum.split(',') : null);

  // What's wrong with `value` for `entry`, or null when it fits.
  function kindProblem(entry, value) {
    const names = enumNames(entry);
    if (names) return names.includes(value) ? null : 'must be one of ' + names.join(', ');
    const nullable = hasFlag(entry, 'nullable');
    const fits = {
      boolean: () => typeof value === 'boolean',
      integer: () => Number.isInteger(value),
      number: () => typeof value === 'number',
      string: () => typeof value === 'string',
      'style-value': () => typeof value === 'number' || typeof value === 'string',
      color: () => colorHex(value) !== null,
      object: () => isRecord(value) || (nullable && value === null),
      list: () => Array.isArray(value),
      action: () => false,
    }[entry.type];
    if (!fits || fits()) return null;
    return {
      boolean: 'must be true or false',
      integer: 'must be an integer',
      number: 'must be a number',
      string: 'must be a string',
      'style-value': 'must be a number or a CSS value string',
      color: 'must be a CSS color string',
      object: nullable ? 'must be an object or null' : 'must be an object',
      list: 'must be an array',
      action: 'is an action, not a value (handle it with ul.onAction)',
    }[entry.type];
  }

  // The schema type of every stored object and list, so a write through ul.data is
  // checked against the type of the object it writes to.
  const typeOf = new WeakMap(); // object -> { type, path }; list -> { entry, path }

  // The value a field starts with until the mock data sets it; conformField() fills in
  // an object's or a row's fields. `enclosing` lists the types being filled, so a list of
  // an enclosing type (a tree) starts empty.
  function placeholder(entry, enclosing) {
    const names = enumNames(entry);
    if (names) return names[0];
    switch (entry.type) {
      case 'boolean': return false;
      case 'integer': case 'number': case 'style-value': return 0;
      case 'string': return '';
      case 'color': return '#000000';
      case 'object': return hasFlag(entry, 'nullable') ? null : {};
      case 'list': return enclosing.includes(entry.shape) ? [] : [{}];
      default: return undefined;
    }
  }

  // Fills the fields `data` lacks with placeholders (in place), through nested objects
  // and rows, and records each object's and list's schema type. `path` names `data`
  // without row indexes, eg "player.items".
  function conform(data, typeKey, path, enclosing = []) {
    typeOf.set(data, { type: typeKey, path });
    if (enclosing.length > 8) return data;
    enclosing = enclosing.concat([typeKey]);
    for (const entry of typeEntries(typeKey)) {
      if (entry.type === 'action') continue;
      if (!(entry.name in data)) {
        if (hasFlag(entry, 'internal')) continue;
        data[entry.name] = placeholder(entry, enclosing);
      }
      conformField(entry, data[entry.name], path + '.' + entry.name, enclosing);
    }
    return data;
  }

  function conformField(entry, value, path, enclosing) {
    if (entry.type === 'object' && isRecord(value)) {
      conform(value, entry.shape, path, enclosing);
    } else if (entry.type === 'list' && Array.isArray(value)) {
      typeOf.set(value, { entry, path });
      for (const row of value) {
        if (isRecord(row)) conform(row, entry.shape, path, enclosing);
      }
    }
  }

  // The entry a dotted path names, walking objects and list rows from a model. Null when
  // a segment is missing.
  function schemaEntryAt(path) {
    const segments = path.split('.');
    let typeKey = schema.models[segments[0]];
    let entry = null;
    for (let i = 1; typeKey && i < segments.length; i++) {
      entry = findEntry(typeKey, segments[i]);
      if (!entry || i + 1 === segments.length) break;
      typeKey = entry.type === 'object' || entry.type === 'list' ? entry.shape : null;
    }
    return typeKey && segments.length > 1 ? entry : null;
  }

  function checkActionName(name) {
    if (!schema) return;
    const entry = schemaEntryAt(name);
    if (!entry || entry.type !== 'action') {
      const message = "ul.onAction('" + name + "'): the schema has no action '" + name + "'";
      report('error', whereNow(), message, message);
    }
  }

  function checkChangePath(path) {
    if (!schema) return;
    const entry = schemaEntryAt(path);
    if (!entry || !hasFlag(entry, 'editable')) {
      const message = "ul.onChange('" + path + "'): the schema has no Editable field '"
        + path + "'";
      report('error', whereNow(), message, message);
    }
  }

  // Registered by ul-schema.js, which gen-mock-data.py writes: `doc` is the schema, or
  // null without one, and `defaults` is an optional layer of mock data (the app's values
  // saved with the schema) that goes under every other layer, including mock data set
  // before this call.
  function registerSchema(doc, defaults) {
    if (doc === null || doc === undefined) {
      // No schema: value types come from the mock data.
    } else if (!isRecord(doc) || doc.format !== 'ul-schema' || doc.api !== 'data'
        || doc.version !== 1) {
      report('error', whereNow(),
        'the registered schema is not a version 1 data-binding schema (ignored)');
    } else {
      schema = { models: doc.models || {}, types: doc.types || {} };
    }
    // Mock data set before this call is taken out, then set again over the defaults and
    // checked against the schema.
    const earlier = [];
    for (const [name, raw] of Array.from(mocks)) {
      if (schema && !Object.hasOwn(schema.models, name)) {
        report('error', whereNow(), unknownModel(name));
        removeModel(name);
        continue;
      }
      earlier.push([name, { ...raw }]);
      for (const key of Object.keys(raw)) delete raw[key];
    }
    if (schema) {
      for (const [name, typeKey] of Object.entries(schema.models)) {
        if (mocks.has(name)) conform(mocks.get(name), typeKey, name);
        else addModel(name, conform({}, typeKey, name));
      }
    }
    if (defaults !== undefined && defaults !== null) mergeLayer(defaults, 'the saved values');
    for (const [name, data] of earlier) mergeModel(name, data, false);
    if (schema) {
      for (const name of handlerNames('action')) checkActionName(name);
      for (const path of handlerNames('change')) checkChangePath(path);
    }
    recompile();
  }

  // -- Storing mock data ---------------------------------------------------------------
  //
  // Every value is checked as it is copied in, before it is stored: by layers, scenarios,
  // model assignments, and writes through ul.data. A function is left out (actions take
  // handlers). With a schema, a value of the wrong kind or an unknown field is reported
  // and left out of the copy, and the rest is kept.

  const REJECTED = Symbol('rejected');

  // `ctx.model` names the model in messages. `ctx.write` marks a change made through
  // ul.data, whose problems print once per field path and message wherever the change
  // came from.
  // `ctx.keep` stores objects that already hold checked data as they are, so a row moved
  // between lists keeps its identity; layers always copy.
  function problem(ctx, path, message) {
    report('error', whereNow(), message,
      ctx.write ? 'write\n' + path + '\n' + message : undefined);
  }

  const dataLabel = (name) => "mock data for '" + name + "'";
  const unknownModel = (name) => dataLabel(name) + ": the schema has no model '" + name + "'";

  // `entry` describes the value in the schema (null without one); `path` names it without
  // row indexes, which is the handler name of an action at that spot.
  function importValue(value, entry, ctx, path) {
    value = rawOf(value);
    if (typeof value === 'function') {
      problem(ctx, path, "functions in mock data are not actions; use ul.onAction('" + path
        + "', ...)");
      return REJECTED;
    }
    if (!schema) {
      if (Array.isArray(value)) return importList(value, null, ctx, path);
      return isRecord(value) ? importRecord(value, null, ctx, path) : value;
    }
    const kind = kindProblem(entry, value);
    if (kind) {
      problem(ctx, path, dataLabel(ctx.model) + ": '" + entry.name + "' " + kind);
      return REJECTED;
    }
    if (entry.type === 'object' && isRecord(value)) {
      return importRecord(value, entry.shape, ctx, path);
    }
    if (entry.type === 'list') return importList(value, entry, ctx, path);
    return value;
  }

  function importRecord(value, typeKey, ctx, path) {
    if (ctx.keep && typeKey && typeOf.get(value)?.type === typeKey) return value;
    const out = {};
    for (const [key, item] of Object.entries(value)) {
      const entry = typeKey ? findEntry(typeKey, key) : null;
      if (typeKey && !entry) {
        problem(ctx, path + '.' + key,
          dataLabel(ctx.model) + ": no field '" + key + "' in " + typeName(typeKey));
        continue;
      }
      const stored = importValue(item, entry, ctx, path + '.' + key);
      if (stored !== REJECTED) out[key] = stored;
    }
    return out;
  }

  function importList(value, entry, ctx, path) {
    if (ctx.keep && entry && typeOf.get(value)?.entry === entry) return value;
    const rows = [];
    for (const row of value) {
      const stored = entry
        ? importRow(row, entry, ctx, path)
        : importValue(row, null, ctx, path);
      if (stored !== REJECTED) rows.push(stored);
    }
    return rows;
  }

  function importRow(row, entry, ctx, path) {
    row = rawOf(row);
    if (typeof row === 'function') return importValue(row, entry, ctx, path);
    if (!isRecord(row)) {
      problem(ctx, path, dataLabel(ctx.model) + ": '" + entry.name + "' rows must be objects");
      return REJECTED;
    }
    return importRecord(row, entry.shape, ctx, path);
  }

  // A checked copy of one model's mock data, or REJECTED.
  function importModel(name, data, write) {
    const raw = rawOf(data);
    if (!isRecord(raw)) {
      report('error', whereNow(), dataLabel(name) + ' must be a plain object');
      return REJECTED;
    }
    if (schema && !Object.hasOwn(schema.models, name)) {
      report('error', whereNow(), unknownModel(name));
      return REJECTED;
    }
    return importRecord(raw, schema ? schema.models[name] : null,
      { model: name, write, keep: false }, name);
  }

  // A write through ul.data, checked against the schema type of the object or list it
  // writes to: the value to store, or REJECTED.
  function importWrite(target, key, value) {
    const info = typeOf.get(target);
    if (!info || typeof key === 'symbol') return rawOf(value);
    const ctx = { model: info.path.split('.')[0], write: true, keep: true };
    if (Array.isArray(target)) {
      // A rejected push still sets the length; a longer list would end in a hole.
      if (key === 'length') return value > target.length ? REJECTED : value;
      if (!/^(0|[1-9]\d*)$/.test(key)) return value;
      const row = importRow(value, info.entry, ctx, info.path);
      if (row !== REJECTED) conform(row, info.entry.shape, info.path);
      return row;
    }
    const entry = findEntry(info.type, key);
    if (!entry) {
      problem(ctx, info.path + '.' + key,
        dataLabel(ctx.model) + ": no field '" + key + "' in " + typeName(info.type));
      return REJECTED;
    }
    const path = info.path + '.' + key;
    const stored = importValue(value, entry, ctx, path);
    if (stored !== REJECTED) conformField(entry, stored, path, []);
    return stored;
  }

  // -- Registry and reactivity ---------------------------------------------------------

  const mocks = new Map();       // name -> raw (unproxied) mock object
  const proxyOf = new WeakMap(); // raw object -> its reactive proxy (stable identity)
  const proxyRaw = new WeakMap(); // proxy -> raw target

  // Handlers and formats: the base's, and the ones a scenario function registers, which
  // win over the base's and go at the next switch.
  const newTables = () => ({ action: new Map(), change: new Map(), format: new Map() });
  const handlers = { base: newTables(), scenario: newTables() };
  let runningScenario = null;

  function register(kind, name, fn) {
    (runningScenario === null ? handlers.base : handlers.scenario)[kind].set(name, fn);
  }
  const lookup = (kind, name) =>
    handlers.scenario[kind].get(name) ?? handlers.base[kind].get(name);
  const handlerNames = (kind) =>
    new Set([...handlers.base[kind].keys(), ...handlers.scenario[kind].keys()]);

  // The first update waits for start(): at DOMContentLoaded, or when ul-mock.js has run
  // every file and block.
  let started = false;
  let applying = false;
  let applyScheduled = false;
  let recompileNeeded = false;
  let ulReady = false;
  const applyWaiters = [];

  function scheduleApply() {
    if (applyScheduled) return;
    applyScheduled = true;
    queueMicrotask(() => {
      applyScheduled = false;
      applyAll();
    });
  }

  // Resolves after the next update.
  function nextApply() {
    return new Promise((resolve) => {
      applyWaiters.push(resolve);
      scheduleApply();
    });
  }

  function rawOf(value) {
    return (typeof value === 'object' && value !== null && proxyRaw.has(value))
      ? proxyRaw.get(value)
      : value;
  }

  // Cached per target so `mock.rows[0] === mock.rows[0]` (rows are keyed by identity).
  function reactive(target) {
    if (target === null || typeof target !== 'object') return target;
    let proxy = proxyOf.get(target);
    if (proxy) return proxy;
    proxy = new Proxy(target, {
      get(t, key, receiver) {
        const value = Reflect.get(t, key, receiver);
        return typeof value === 'object' && value !== null ? reactive(value) : value;
      },
      set(t, key, value, receiver) {
        // Stores raw objects, never proxies, so identity checks see one representation.
        // A rejected value is not stored; the update still runs, so a control showing
        // it reverts.
        const stored = schema ? importWrite(t, key, value) : rawOf(value);
        scheduleApply();
        return stored === REJECTED || Reflect.set(t, key, stored, receiver);
      },
      deleteProperty(t, key) {
        const ok = Reflect.deleteProperty(t, key);
        scheduleApply();
        return ok;
      },
    });
    proxyOf.set(target, proxy);
    proxyRaw.set(proxy, target);
    return proxy;
  }

  // -- Resolution ----------------------------------------------------------------------
  //
  // Compile time checks a path against the schema, or without one against the mock
  // data's current values. The first segment resolves in the innermost row first, then
  // the bound names (a row field shadowing a bound name wins, with a warning). Without a
  // schema, nothing can be checked past a null sub-object, so the path is accepted.

  function resolveInType(typeKey, segments, first, terminal) {
    let current = typeKey;
    let hops = 0;
    for (let i = first; i < segments.length; i++) {
      const entry = findEntry(current, segments[i]);
      if (!entry) return { error: noFieldProblem(typeLabel(current), segments[i]) };
      if (hasFlag(entry, 'internal')) {
        return {
          error: "The field '" + segments[i] + "' is internal, so markup cannot bind to it.",
        };
      }
      const kind = entry.type;
      if (i + 1 < segments.length) {
        if (kind !== 'object' || !entry.shape) {
          return {
            error: "'" + segments[i] + "' is not an object, so '" + segments[i + 1]
              + "' cannot be read through it.",
          };
        }
        hops++;
        current = entry.shape;
        continue;
      }
      const out = { leafKind: kind, hops, entry };
      if (terminal === 'leaf') {
        if (kind === 'object' || kind === 'list' || kind === 'action') {
          return {
            error: "'" + segments[i] + "' is not a value (it is an object, list, or action).",
          };
        }
        return out;
      }
      if (terminal === 'condition') {
        if (kind === 'boolean') return out;
        if (kind === 'object' && hasFlag(entry, 'nullable')) {
          return Object.assign(out, { presence: true });
        }
        return {
          error: "'" + segments[i] + "' is not a boolean. Conditions take bool fields or "
            + 'nullable sub-objects.',
        };
      }
      if (terminal === 'list') {
        if (kind !== 'list' || !entry.shape) {
          return { error: "'" + segments[i] + "' is not a list." };
        }
        return Object.assign(out, { rowType: entry.shape, keyed: hasFlag(entry, 'keyed') });
      }
      if (terminal === 'action') {
        if (kind !== 'action') return { error: "'" + segments[i] + "' is not an action." };
        return out;
      }
    }
    return { error: 'The path is empty.' };
  }

  function resolveEntries(owner, ownerLabel, segments, first, terminal) {
    const hops = segments.length - first - 1;
    for (let i = first; i < segments.length; i++) {
      const last = i + 1 === segments.length;
      if (typeof owner !== 'object' || owner === null || !(segments[i] in owner)) {
        return { error: noFieldProblem(ownerLabel, segments[i]) };
      }
      const value = owner[segments[i]];
      const kind = kindOf(value);
      if (!last) {
        if (kind === 'null') return { unverified: true, leafKind: 'unknown', hops };
        if (kind !== 'object') {
          return {
            error: "'" + segments[i] + "' is not an object, so '" + segments[i + 1]
              + "' cannot be read through it.",
          };
        }
        owner = value;
        ownerLabel = "'" + segments[i] + "'";
        continue;
      }
      if (terminal === 'leaf') {
        if (kind === 'object' || kind === 'list' || kind === 'null' || kind === 'action') {
          return {
            error: "'" + segments[i] + "' is not a value (it is an object, list, or action).",
          };
        }
        return { leafKind: kind, hops };
      }
      if (terminal === 'condition') {
        if (kind === 'boolean') return { leafKind: kind, hops };
        if (kind === 'object' || kind === 'null') {
          return { leafKind: kind, hops, presence: true };
        }
        return {
          error: "'" + segments[i] + "' is not a boolean. Conditions take bool fields or "
            + 'nullable sub-objects.',
        };
      }
      if (terminal === 'list') {
        if (kind !== 'list') return { error: "'" + segments[i] + "' is not a list." };
        return { leafKind: kind, hops };
      }
      if (terminal === 'action') {
        if (kind !== 'action') return { error: "'" + segments[i] + "' is not an action." };
        return { leafKind: kind, hops };
      }
    }
    return { error: 'The path is empty.' };
  }

  // `scopes` is the chain of enclosing rows, innermost last: { item, type, listPath,
  // deliversRowActions, keyed } with the row's data, its schema type (null without a
  // schema), its list's full path, whether Ultralight delivers the row's actions (its list
  // is read straight from a bound model, with no object hops), and whether its list has
  // keys (always true without a schema).
  function scopeHas(scope, head) {
    if (schema) return findEntry(scope.type, head) !== null;
    return typeof scope.item === 'object' && scope.item !== null && head in scope.item;
  }

  function resolveCompile(segments, terminal, scopes) {
    const head = segments[0];
    for (let depth = scopes.length - 1; depth >= 0; depth--) {
      const scope = scopes[depth];
      if (!scopeHas(scope, head)) continue;
      if (mocks.has(head)) {
        report('warning', PAGE, "The row field '" + head + "' shadows the bound model '"
          + head + "' inside this row.");
      }
      const resolved = schema
        ? resolveInType(scope.type, segments, 0, terminal)
        : resolveEntries(scope.item, 'The row', segments, 0, terminal);
      resolved.inRowScope = true;
      resolved.scopeUp = scopes.length - 1 - depth;
      return resolved;
    }
    if (!mocks.has(head)) {
      return { error: "'" + head + "' is not a row field or a bound model." };
    }
    if (segments.length === 1) {
      return {
        error: "'" + head + "' is a bound model, not a value. Specify a field on the model.",
      };
    }
    if (schema) return resolveInType(schema.models[head], segments, 1, terminal);
    return resolveEntries(mocks.get(head), "The mock '" + head + "'", segments, 1,
      terminal);
  }

  // Returns { value }, { brokenHop } (through a null sub-object), or { missing }.
  function resolveOwner(segments, scopes) {
    const head = segments[0];
    for (let depth = scopes.length - 1; depth >= 0; depth--) {
      if (scopeHas(scopes[depth], head)) return { owner: scopes[depth].item, first: 0 };
    }
    if (mocks.has(head)) return { owner: mocks.get(head), first: 1 };
    return null;
  }

  function resolveLeaf(segments, scopes) {
    const base = resolveOwner(segments, scopes);
    if (!base) return { missing: true };
    let current = base.owner;
    for (let i = base.first; i < segments.length - 1; i++) {
      const value = current[segments[i]];
      if (value === null || value === undefined) return { brokenHop: true };
      if (typeof value !== 'object') return { missing: true };
      current = value;
    }
    const leafName = segments[segments.length - 1];
    if (typeof current !== 'object' || current === null || !(leafName in current)) {
      return { missing: true };
    }
    return { value: current[leafName] };
  }

  // Null when the list can't be read, which empties the rows.
  function resolveListValue(segments, scopes) {
    const leaf = resolveLeaf(segments, scopes);
    return Array.isArray(leaf.value) ? leaf.value : null;
  }

  // Text as Ultralight writes it: booleans as true/false, numbers in shortest round-trip
  // form, colors as hex, missing values as empty. A unit pipe replaces a style value's
  // own unit.
  function formatLeaf(resolved, unitSuffix, leafKind) {
    const value = resolved.value;
    if (value === undefined || value === null) return '';
    if (typeof value === 'boolean') return value ? 'true' : 'false';
    if (typeof value === 'number') return String(value) + (unitSuffix || '');
    if (typeof value !== 'string') return '';
    if (leafKind === 'color') return colorHex(value) || '';
    if (leafKind === 'style-value' && unitSuffix) {
      const number = parseFloat(value);
      if (!Number.isNaN(number)) return String(number) + unitSuffix;
    }
    return value;
  }

  function warnBadColor(leafKind, resolved, path, message) {
    if (leafKind === 'color' && typeof resolved.value === 'string'
        && colorHex(resolved.value) === null) {
      report('warning', PAGE, message);
    }
  }

  function readCondition(resolved, negate, presence) {
    let value = false;
    if (!resolved.missing && !resolved.brokenHop) {
      if (presence) value = typeof resolved.value === 'object' && resolved.value !== null;
      else value = resolved.value === true;
    }
    return negate ? !value : value;
  }

  // -- Compile -------------------------------------------------------------------------
  //
  // A fragment holds a subtree's bindings, applied in Ultralight's order: sites, then
  // ul-if, then ul-for. Each ul-if body and each row compiles its own fragment when it
  // appears.

  let pageFragment = null;

  function makeFragment() {
    // Listeners are kept so a recompile can remove them from the page's own elements.
    return { sites: [], ifs: [], fors: [], listeners: [] };
  }

  // The full path of a resolved path: a row-scope path is prefixed with its list's path,
  // so a row action reads "player.items.drop" and a root action "player.usePotion".
  function qualifiedPath(segments, resolved, scopes) {
    if (!resolved.inRowScope) return segments;
    return scopes[scopes.length - 1 - resolved.scopeUp].listPath.concat(segments);
  }

  // Without a schema, a ul-on path names an action when a handler is registered for its
  // qualified name, found in the usual order: the innermost row, then outer rows, then
  // the models. Otherwise the usual resolution reports what the path is instead.
  function resolveInferredAction(segments, scopes) {
    for (let depth = scopes.length - 1; depth >= 0; depth--) {
      if (lookup('action', scopes[depth].listPath.concat(segments).join('.'))) {
        return {
          leafKind: 'action',
          hops: segments.length - 1,
          inRowScope: true,
          scopeUp: scopes.length - 1 - depth,
        };
      }
    }
    if (segments.length > 1 && mocks.has(segments[0])
        && lookup('action', segments.join('.'))) {
      return { leafKind: 'action', hops: segments.length - 2 };
    }
    return resolveCompile(segments, 'action', scopes);
  }

  // The handler is looked up when the action fires, so a replaced handler is the one
  // called. With a schema, an action without a handler logs to the console instead.
  function fireAction(name, rowScope) {
    const handler = lookup('action', name);
    if (!handler && !schema) return;
    const row = rowScope ? reactive(rowScope.item) : null;
    api.actions.push({ name, row });
    if (!handler) {
      console.log('[ul-mock] action: ' + name, ...(row ? [rowScope.item] : []));
      return;
    }
    const model = reactive(mocks.get(name.slice(0, name.indexOf('.'))));
    runAs("ul.onAction('" + name + "')", () => (row ? handler(row, model) : handler(model)));
  }

  function compileTextNode(textNode, frag, scopes) {
    const data = textNode.data;
    let open = data.indexOf('{{');
    if (open === -1) return;
    const site = {
      kind: 'text',
      node: textNode,
      scopes,
      literals: [],
      paths: [],
      kinds: [],
      formats: [],
      originalText: data,
    };
    let cursor = 0;
    while (open !== -1) {
      const close = data.indexOf('}}', open + 2);
      if (close === -1) break; // Unterminated: the rest of the text stays literal.
      const inner = data.slice(open + 2, close);
      const parsed = parsePath(inner, false);
      if (parsed.error) {
        report('error', PAGE, '{{' + inner + '}}: ' + parsed.error);
      } else {
        const resolved = resolveCompile(parsed.segments, 'leaf', scopes);
        if (resolved.error) {
          report('error', PAGE, '{{' + inner + '}}: ' + resolved.error);
        } else {
          let format = '';
          if (parsed.pipe) {
            if (FORMAT_PIPE_KINDS.includes(resolved.leafKind) || resolved.unverified) {
              format = parsed.pipe;
            } else {
              report('warning', PAGE, '{{' + inner + '}}: Format pipes take boolean, '
                + 'number, or string fields, so the value is shown unformatted.');
            }
          }
          site.literals.push(data.slice(cursor, open));
          site.paths.push(parsed.segments);
          site.kinds.push(resolved.leafKind);
          site.formats.push(format);
          cursor = close + 2;
        }
      }
      open = data.indexOf('{{', close + 2);
    }
    if (!site.paths.length) return;
    site.literals.push(data.slice(cursor));
    frag.sites.push(site);
  }

  function compileBindingAttr(element, attrName, attrValue, frag, scopes) {
    const attrProblem = (detail, level = 'error') =>
      report(level, PAGE, attrName + '="' + attrValue + '": ' + detail);

    let suffix = '';
    let kind;
    let terminal = 'leaf';
    let allowNegate = false;

    if (attrName === 'ul-text') {
      kind = 'wholetext';
    } else if (attrName === 'ul-show') {
      kind = 'show';
      terminal = 'condition';
      allowNegate = true;
    } else if (attrName === 'ul-value') {
      kind = 'value';
    } else if (attrName.startsWith('ul-class-')) {
      kind = 'class';
      suffix = attrName.slice(9);
      terminal = 'condition';
      allowNegate = true;
    } else if (attrName.startsWith('ul-attr:')) {
      kind = 'attr';
      suffix = attrName.slice(8);
    } else if (attrName.startsWith('ul-style-')) {
      kind = 'style';
      suffix = attrName.slice(9);
    } else if (attrName.startsWith('ul-var-')) {
      kind = 'var';
      suffix = attrName.slice(7);
    } else if (attrName.startsWith('ul-on:')) {
      // ul-on:<event>[.prevent]: submit always prevents the default action, also when the site
      // is dropped (a bad modifier or path, or an action that can't be delivered), so a bound
      // form never navigates.
      const [event, ...modifiers] = attrName.slice(6).split('.');
      const addListener = (handler) => {
        element.addEventListener(event, handler);
        frag.listeners.push({ element, type: event, handler });
      };
      const guardSubmit = () => {
        if (event === 'submit') addListener((e) => e.preventDefault());
      };
      const unknown = modifiers.find((modifier) => modifier !== 'prevent');
      if (unknown !== undefined) {
        attrProblem("Unknown modifier '." + unknown + "' (the only modifier is '.prevent').");
        guardSubmit();
        return;
      }
      const preventDefault = modifiers.length > 0 || event === 'submit';
      const parsed = parsePath(attrValue, false);
      if (parsed.error || parsed.pipe) {
        attrProblem(parsed.error || "Pipes don't apply to actions.");
        guardSubmit();
        return;
      }
      const resolved = schema
        ? resolveCompile(parsed.segments, 'action', scopes)
        : resolveInferredAction(parsed.segments, scopes);
      if (resolved.error) {
        attrProblem(resolved.error);
        guardSubmit();
        return;
      }
      // Ultralight delivers root actions and the actions of the innermost row when that
      // row's list is read straight from a bound model (at any nesting depth); the mockup
      // matches it.
      const deliverable = resolved.hops === 0
        && (!resolved.inRowScope
          || (resolved.scopeUp === 0 && scopes[scopes.length - 1].deliversRowActions));
      if (!deliverable) {
        attrProblem('This action is recorded but cannot be delivered yet (actions reached '
          + 'through an object field or on nested lists are not supported).', 'warning');
      } else if (resolved.inRowScope && !scopes[scopes.length - 1].keyed) {
        attrProblem('This row action is on a list without a key and finds its row by '
          + 'position, so it reaches a different row if rows are added or removed before the '
          + 'next Sync. Declare a key on the list.', 'warning');
      }
      const name = qualifiedPath(parsed.segments, resolved, scopes).join('.');
      const rowScope = resolved.inRowScope
        ? scopes[scopes.length - 1 - resolved.scopeUp]
        : null;
      addListener((e) => {
        if (preventDefault && (deliverable || event === 'submit')) e.preventDefault();
        if (!deliverable) return;
        fireAction(name, rowScope);
      });
      return;
    } else {
      report('error', PAGE, "Unknown binding attribute '" + attrName + "'.");
      return;
    }

    // The HTML parser lowercases attribute names, so uppercase means the attribute was
    // set from script; Ultralight rejects it too.
    if (suffix && /[A-Z]/.test(suffix)) {
      attrProblem('Binding suffixes must be lowercase with dashes.');
      return;
    }
    if (kind === 'attr' && isReservedAttrTarget(suffix)) {
      attrProblem(reservedAttrTargetProblem(suffix));
      return;
    }

    const parsed = parsePath(attrValue, allowNegate);
    if (parsed.error) {
      attrProblem(parsed.error);
      return;
    }

    let unitSuffix = '';
    if (parsed.pipe) {
      if (kind === 'style' || kind === 'var') {
        if (!(parsed.pipe in UNIT_SUFFIX)) {
          attrProblem("Unknown unit pipe '" + parsed.pipe + "'.");
          return;
        }
        unitSuffix = UNIT_SUFFIX[parsed.pipe];
      } else {
        attrProblem('Unit pipes work only in ul-style-* and ul-var-*. Format pipes belong in '
          + '{{ }} text bindings.');
        return;
      }
    }

    const resolved = resolveCompile(parsed.segments, terminal, scopes);
    if (resolved.error) {
      attrProblem(resolved.error);
      return;
    }

    const site = {
      kind,
      node: element,
      scopes,
      name: suffix,
      path: parsed.segments,
      negate: parsed.negate,
      presence: !!resolved.presence,
      unitSuffix,
      leafKind: resolved.leafKind,
    };

    if (kind === 'attr') {
      site.literalBool = suffix.startsWith('aria-');
    } else if (kind === 'var') {
      site.name = '--' + suffix;
    } else if (kind === 'style') {
      if (!CSS.supports(suffix + ':initial') && !suffix.startsWith('--')) {
        attrProblem("Unknown CSS property '" + suffix + "'.");
        return;
      }
    } else if (kind === 'value') {
      // Without a schema there are no Editable flags to check.
      if (schema && !hasFlag(resolved.entry, 'editable')) {
        attrProblem('ul-value requires an Editable field.');
        return;
      }
      const tag = element.tagName;
      if (tag !== 'INPUT' && tag !== 'TEXTAREA' && tag !== 'SELECT') {
        attrProblem('ul-value works only on form controls (input, textarea, select).');
        return;
      }
      site.capturable = !resolved.inRowScope && resolved.hops === 0
        && CAPTURABLE_KINDS.includes(resolved.leafKind);
      if (!site.capturable) {
        attrProblem('This ul-value only writes to the control for now. Two-way capture '
          + 'supports only root-level bool, number, string, and color fields.', 'warning');
      } else {
        // Input writes the mock, or goes to the field's ul.onChange handler, which
        // accepts it by storing it. The re-apply then skips a control that already
        // shows the model's value, so the caret and selection survive, and puts the
        // model's value back into a control whose edit was not stored (or was rejected).
        const capture = () => {
          const owner = mocks.get(site.path[0]);
          if (!owner) return;
          const leafName = site.path[site.path.length - 1];
          const next = controlValue(element, site.leafKind);
          if (next === undefined || owner[leafName] === next) return;
          const path = site.path.join('.');
          const onChange = lookup('change', path);
          if (onChange) {
            runAs("ul.onChange('" + path + "')", () => onChange(next, reactive(owner)));
            scheduleApply();
          } else {
            runAs(PAGE, () => { reactive(owner)[leafName] = next; });
          }
        };
        element.addEventListener('input', capture);
        element.addEventListener('change', capture);
        frag.listeners.push({ element, type: 'input', handler: capture });
        frag.listeners.push({ element, type: 'change', handler: capture });
      }
    }

    if ((kind === 'style' || kind === 'var')
        && !STYLE_LEAF_KINDS.includes(resolved.leafKind) && !resolved.unverified) {
      attrProblem('Style bindings take number, style-value, color, or string fields.');
      return;
    }
    if (kind === 'style') {
      const problem = styleSampleProblem(suffix, resolved.leafKind, parsed.pipe);
      if (problem) {
        attrProblem(problem);
        return;
      }
    }

    frag.sites.push(site);
  }

  // A control's value read the way Ultralight reads it: undefined while it holds no
  // value of the field's kind (a number field mid-edit), and integers rounded half away
  // from zero.
  function controlValue(element, leafKind) {
    if (leafKind === 'boolean') {
      if (element.tagName === 'INPUT') return element.checked;
      return element.value === 'true' ? true : element.value === 'false' ? false : undefined;
    }
    if (leafKind === 'integer' || leafKind === 'number') {
      if (!element.value.trim()) return undefined;
      const number = Number(element.value);
      if (Number.isNaN(number)) return undefined;
      return leafKind === 'integer' ? Math.sign(number) * Math.round(Math.abs(number)) : number;
    }
    return element.value;
  }

  function compileElementSites(element, frag, scopes, skipFor) {
    for (const name of element.getAttributeNames()) {
      if (!name.startsWith('ul-')) continue;
      if (name === 'ul-if' || (skipFor && name === 'ul-for')) continue;
      if (name === 'ul-for') continue; // Handled structurally by the caller.
      compileBindingAttr(element, name, element.getAttribute(name), frag, scopes);
    }
  }

  function compileNode(node, frag, scopes, suppressIf) {
    if (node.nodeType === Node.TEXT_NODE) {
      compileTextNode(node, frag, scopes);
      return;
    }
    if (node.nodeType !== Node.ELEMENT_NODE) return;
    const element = node;

    if (!suppressIf && element.hasAttribute('ul-if')) {
      const conditionValue = element.getAttribute('ul-if');
      const parsed = parsePath(conditionValue, true);
      let resolved = null;
      if (!parsed.error && !parsed.pipe) {
        resolved = resolveCompile(parsed.segments, 'condition', scopes);
      }
      if (parsed.error || parsed.pipe || resolved.error) {
        report('error', PAGE, 'ul-if="' + conditionValue + '": '
          + (parsed.error || resolved?.error || "Pipes don't apply to conditions."));
        // Fall through: the subtree compiles statically so the rest of the page works.
      } else if (!element.parentNode) {
        // A detached fragment root (a row stamp or conditional body root) has no
        // authored position to anchor a placeholder at.
        report('warning', PAGE, 'ul-if on a row or conditional root element is not '
          + 'supported by the mockup; binding the subtree as always-present');
      } else {
        // Keep the original subtree behind a placeholder comment. Each activation
        // clones it, so the subtree's state resets every time it reappears.
        const placeholder = document.createComment('ul-if');
        element.parentNode.insertBefore(placeholder, element);
        element.remove();
        frag.ifs.push({
          pristine: element,
          placeholder,
          scopes,
          path: parsed.segments,
          negate: parsed.negate,
          presence: !!resolved.presence,
          known: false,
          active: false,
          liveRoot: null,
          body: null,
        });
        return;
      }
    }

    if (element.hasAttribute('ul-for')) {
      const listValue = element.getAttribute('ul-for');
      const parsed = parsePath(listValue, false);
      let resolved = null;
      if (!parsed.error && !parsed.pipe) {
        resolved = resolveCompile(parsed.segments, 'list', scopes);
      }
      let template = null;
      for (let child = element.firstChild; child; child = child.nextSibling) {
        if (child.nodeType === Node.ELEMENT_NODE && child.tagName === 'TEMPLATE') {
          template = child;
          break;
        }
      }
      let ok = true;
      if (parsed.error || parsed.pipe || resolved.error) {
        report('error', PAGE, 'ul-for="' + listValue + '": '
          + (parsed.error || resolved?.error || "Pipes don't apply to lists."));
        ok = false;
      } else if (!template) {
        report('error', PAGE,
          'ul-for="' + listValue + '": The container has no <template> row. Add a <template> '
            + 'child holding the row markup.');
        ok = false;
      } else {
        let roots = 0;
        for (let child = template.content.firstChild; child;
             child = child.nextSibling) {
          if (child.nodeType === Node.ELEMENT_NODE) roots++;
        }
        if (roots !== 1) {
          report('error', PAGE, 'ul-for="' + listValue
            + '": The row <template> must have exactly one root element.');
          ok = false;
        }
      }
      if (ok) {
        // A list container holds only the template and rows (static children would
        // look like stale rows), so the other children come out, kept for a recompile.
        const authoredChildren = Array.from(element.childNodes);
        for (const child of authoredChildren) {
          if (child !== template) child.remove();
        }
        compileElementSites(element, frag, scopes, /*skipFor*/ true);
        frag.fors.push({
          container: element,
          template,
          authoredChildren,
          scopes,
          path: parsed.segments,
          listPath: qualifiedPath(parsed.segments, resolved, scopes),
          deliversRowActions: !resolved.inRowScope && resolved.hops === 0,
          rowType: resolved.rowType || null,
          // Without a schema, rows match by object identity (primitives by position).
          keyed: schema ? resolved.keyed : true,
          rows: [],
        });
        return;
      }
      // The region failed to compile; the subtree is treated as static content.
    }

    compileElementSites(element, frag, scopes, /*skipFor*/ false);
    // Their text is script, CSS, or a control's initial value, so {{path}} there stays
    // literal.
    if (/^(script|style|textarea)$/.test(element.localName)) return;
    // Read nextSibling first: a ul-if child replaces itself with a placeholder while
    // it compiles.
    for (let child = element.firstChild; child;) {
      const next = child.nextSibling;
      compileNode(child, frag, scopes, /*suppressIf*/ false);
      child = next;
    }
  }

  function compileFragmentFrom(root, scopes, suppressRootIf) {
    const frag = makeFragment();
    compileNode(root, frag, scopes, suppressRootIf);
    return frag;
  }

  // Schema Vars need no markup: each one writes its custom property on the fragment's
  // root element, after the authored bindings (so it wins over a same-name ul-var-*).
  function appendVarSites(frag, typeKey, root, scopes, pathPrefix) {
    for (const entry of typeEntries(typeKey)) {
      if (!hasFlag(entry, 'var')) continue;
      frag.sites.push({
        kind: 'var',
        node: root,
        scopes,
        name: entry.name,
        path: pathPrefix.concat([entry.name]),
        negate: false,
        presence: false,
        unitSuffix: '',
        leafKind: entry.type,
      });
    }
  }

  function warnRootVarCollisions(frag) {
    const seen = new Set();
    for (const site of frag.sites) {
      if (site.kind !== 'var' || site.node !== document.documentElement) continue;
      if (seen.has(site.name)) {
        report('warning', PAGE, "The document variable '" + site.name
          + "' has more than one writer on this page. The last writer wins.");
      }
      seen.add(site.name);
    }
  }

  // -- Apply ---------------------------------------------------------------------------

  function applyTextSite(site) {
    let out = '';
    for (let i = 0; i < site.paths.length; i++) {
      out += site.literals[i];
      const leaf = resolveLeaf(site.paths[i], site.scopes);
      if (leaf.brokenHop) {
        report('warning', PAGE,
          'A text binding read through a null sub-object, so it shows the default value.');
      }
      const format = site.formats[i];
      if (format && !leaf.missing && !leaf.brokenHop && leaf.value !== undefined) {
        const fn = lookup('format', format);
        if (fn) {
          out += String(fn(leaf.value));
          continue;
        }
        report('warning', PAGE, "Formatter '" + format
          + "' is not registered, so the value is shown unformatted.");
      }
      warnBadColor(site.kinds[i], leaf, site.paths[i],
        'A color that failed to parse reached a text binding, so it shows nothing.');
      out += formatLeaf(leaf, '', site.kinds[i]);
    }
    out += site.literals[site.literals.length - 1];
    if (site.node.data !== out) site.node.data = out;
  }

  function applySite(site) {
    if (site.kind === 'text') {
      applyTextSite(site);
      return;
    }
    const element = site.node;
    const leaf = resolveLeaf(site.path, site.scopes);
    if (leaf.brokenHop) {
      report('warning', PAGE,
        'A binding read through a null sub-object, so it applied the default value.');
    }
    warnBadColor(site.leafKind, leaf, site.path,
      'A color that failed to parse reached a binding, so it was applied as unset.');
    switch (site.kind) {
      case 'wholetext':
        element.textContent = formatLeaf(leaf, '', site.leafKind);
        break;
      case 'show': {
        // Remember the inline display before the first write so showing restores it.
        if (site.showRestore === undefined) {
          site.showRestore = element.style.getPropertyValue('display') || '';
        }
        if (readCondition(leaf, site.negate, site.presence)) {
          if (site.showRestore === '') element.style.removeProperty('display');
          else element.style.setProperty('display', site.showRestore);
        } else {
          element.style.setProperty('display', 'none');
        }
        break;
      }
      case 'class':
        element.classList.toggle(site.name, readCondition(leaf, site.negate, site.presence));
        break;
      case 'attr': {
        const isBool = site.leafKind === 'boolean'
          || (site.leafKind === 'unknown' && typeof leaf.value === 'boolean');
        if (isBool || site.presence) {
          if (site.literalBool) {
            element.setAttribute(site.name,
              readCondition(leaf, site.negate, site.presence) ? 'true' : 'false');
          } else if (readCondition(leaf, site.negate, site.presence)) {
            element.setAttribute(site.name, '');
          } else {
            element.removeAttribute(site.name);
          }
        } else {
          element.setAttribute(site.name, formatLeaf(leaf, '', site.leafKind));
        }
        break;
      }
      case 'style': {
        if (leaf.missing || leaf.brokenHop || leaf.value === undefined) {
          element.style.removeProperty(site.name);
          break;
        }
        // Numbers get the pipe's unit (none without a pipe); strings are written as they
        // are. A color that isn't one never writes.
        const text = formatLeaf(leaf, site.unitSuffix, site.leafKind);
        if (site.leafKind === 'color' && !text) break;
        element.style.setProperty(site.name, text);
        break;
      }
      case 'var':
        element.style.setProperty(site.name,
          formatLeaf(leaf, site.unitSuffix, site.leafKind));
        break;
      case 'value': {
        // Skip a control that already shows the value so its caret and selection
        // survive.
        if (site.leafKind === 'boolean' && element.tagName === 'INPUT') {
          const desired = readCondition(leaf, false, false);
          if (element.checked !== desired) element.checked = desired;
        } else {
          const desired = formatLeaf(leaf, '', site.leafKind);
          if (element.value !== desired) element.value = desired;
        }
        break;
      }
    }
  }

  function applyIf(instance) {
    const leaf = resolveLeaf(instance.path, instance.scopes);
    const desired = readCondition(leaf, instance.negate, instance.presence);
    let justActivated = false;
    if (!instance.known || desired !== instance.active) {
      if (desired && instance.placeholder.parentNode) {
        const clone = instance.pristine.cloneNode(true);
        instance.liveRoot = clone;
        instance.body = compileFragmentFrom(clone, instance.scopes,
          /*suppressRootIf*/ true);
        // Filled in before insertion so it enters the page complete.
        applyFragment(instance.body);
        instance.placeholder.parentNode.insertBefore(clone, instance.placeholder);
        justActivated = true;
      } else if (!desired && instance.liveRoot) {
        instance.liveRoot.remove();
        instance.liveRoot = null;
        instance.body = null;
      }
      instance.active = desired;
      instance.known = true;
    }
    if (instance.active && instance.body && !justActivated) {
      applyFragment(instance.body);
    }
  }

  function createRowInstance(forInstance, entry) {
    const content = forInstance.template.content.cloneNode(true);
    let root = null;
    for (let child = content.firstChild; child; child = child.nextSibling) {
      if (child.nodeType === Node.ELEMENT_NODE) {
        root = child;
        break;
      }
    }
    if (!root) return null;
    const scope = {
      item: entry.item,
      type: forInstance.rowType,
      listPath: forInstance.listPath,
      deliversRowActions: forInstance.deliversRowActions,
      keyed: forInstance.keyed,
    };
    const scopes = forInstance.scopes.concat([scope]);
    const body = compileFragmentFrom(root, scopes, /*suppressRootIf*/ false);
    if (forInstance.rowType) appendVarSites(body, forInstance.rowType, root, scopes, []);
    const row = { key: entry.key, scope, root, body };
    // Filled in before insertion, so each row is one DOM insert.
    applyFragment(body);
    return row;
  }

  // Keyed rows match by object identity and positional rows (and primitives) by index,
  // so a surviving row keeps its DOM nodes. Matches both ends first, then falls back to
  // a key map.
  function reconcile(forInstance, items) {
    const seen = new Set();
    const newOrder = [];
    items.forEach((item, index) => {
      const raw = rawOf(item);
      const isObject = typeof raw === 'object' && raw !== null;
      const byIdentity = isObject && forInstance.keyed;
      const key = byIdentity ? raw : '#' + index;
      if (byIdentity) {
        if (seen.has(key)) {
          report('warning', PAGE, 'A list key appears on more than one row in the same Sync. '
            + 'Keys must be unique among the rows, so the last row wins.');
          return;
        }
        seen.add(key);
      }
      newOrder.push({ key, item: raw });
    });

    const oldRows = forInstance.rows;
    const result = new Array(newOrder.length).fill(null);
    let oldStart = 0;
    let newStart = 0;
    let oldEnd = oldRows.length;
    let newEnd = newOrder.length;
    let oldByKey = null;

    // The DOM node the row at `newIndex` must precede: the next already-placed row.
    const anchorAfter = (newIndex) => {
      for (let i = newIndex + 1; i < result.length; i++) {
        if (result[i]) return result[i].root;
      }
      return null;
    };
    const insertRow = (node, anchor) => forInstance.container.insertBefore(node, anchor);

    while (oldStart < oldEnd && newStart < newEnd) {
      if (!oldRows[oldStart]) { oldStart++; continue; }
      if (!oldRows[oldEnd - 1]) { oldEnd--; continue; }
      if (oldRows[oldStart].key === newOrder[newStart].key) {
        result[newStart++] = oldRows[oldStart];
        oldRows[oldStart++] = null;
        continue;
      }
      if (oldRows[oldEnd - 1].key === newOrder[newEnd - 1].key) {
        result[--newEnd] = oldRows[oldEnd - 1];
        oldRows[--oldEnd] = null;
        continue;
      }
      if (oldRows[oldStart].key === newOrder[newEnd - 1].key) {
        const row = oldRows[oldStart];
        oldRows[oldStart++] = null;
        insertRow(row.root, anchorAfter(newEnd - 1));
        result[--newEnd] = row;
        continue;
      }
      if (oldRows[oldEnd - 1].key === newOrder[newStart].key) {
        const row = oldRows[oldEnd - 1];
        oldRows[--oldEnd] = null;
        let anchor = null;
        for (let i = oldStart; i < oldEnd; i++) {
          if (oldRows[i]) { anchor = oldRows[i].root; break; }
        }
        insertRow(row.root, anchor);
        result[newStart++] = row;
        continue;
      }
      if (!oldByKey) {
        oldByKey = new Map();
        for (let i = oldStart; i < oldEnd; i++) {
          if (oldRows[i]) oldByKey.set(oldRows[i].key, i);
        }
      }
      const hit = oldByKey.get(newOrder[newStart].key);
      const anchor = oldRows[oldStart].root;
      if (hit !== undefined && oldRows[hit]) {
        const row = oldRows[hit];
        oldRows[hit] = null;
        insertRow(row.root, anchor);
        result[newStart++] = row;
      } else {
        const row = createRowInstance(forInstance, newOrder[newStart]);
        if (row) insertRow(row.root, anchor);
        result[newStart++] = row;
      }
    }

    // Remaining new rows: create them, batching contiguous inserts through a fragment.
    if (newStart < newEnd) {
      const anchor = anchorAfter(newEnd - 1);
      const batch = document.createDocumentFragment();
      for (let i = newStart; i < newEnd; i++) {
        const row = createRowInstance(forInstance, newOrder[i]);
        if (row) {
          batch.appendChild(row.root);
          result[i] = row;
        }
      }
      if (batch.firstChild) insertRow(batch, anchor);
    }

    // Remaining old rows: gone.
    for (let i = oldStart; i < oldEnd; i++) {
      if (oldRows[i]) oldRows[i].root.remove();
    }

    // A row matched by position shows whatever item is now at its index.
    result.forEach((row, index) => {
      if (row) row.scope.item = newOrder[index].item;
    });
    forInstance.rows = result.filter(Boolean);
  }

  function applyFor(instance) {
    const items = resolveListValue(instance.path, instance.scopes);
    if (items) {
      reconcile(instance, items);
    } else if (instance.rows.length) {
      // The list is gone from the mock: remove every row.
      for (const row of instance.rows) row.root.remove();
      instance.rows = [];
    }
    for (const row of instance.rows) applyFragment(row.body);
  }

  function applyFragment(frag) {
    for (const site of frag.sites) applySite(site);
    for (const instance of frag.ifs) applyIf(instance);
    for (const instance of frag.fors) applyFor(instance);
  }

  // -- Restore -------------------------------------------------------------------------
  //
  // Mock data set after the first apply needs a recompile, so the page's original markup
  // goes back first.

  function restoreFragment(frag) {
    for (const l of frag.listeners) l.element.removeEventListener(l.type, l.handler);
    for (const site of frag.sites) {
      if (site.kind === 'text') site.node.data = site.originalText;
      // Otherwise the recompile would capture a hidden element's display:none as
      // authored.
      if (site.kind === 'show' && site.showRestore !== undefined) {
        if (site.showRestore === '') site.node.style.removeProperty('display');
        else site.node.style.setProperty('display', site.showRestore);
      }
    }
    for (const instance of frag.ifs) {
      if (instance.liveRoot) instance.liveRoot.remove();
      if (instance.placeholder.parentNode) {
        instance.placeholder.parentNode.insertBefore(instance.pristine,
          instance.placeholder);
        instance.placeholder.remove();
      }
    }
    for (const instance of frag.fors) {
      for (const row of instance.rows) row.root.remove();
      for (const child of instance.authoredChildren) {
        instance.container.appendChild(child);
      }
    }
  }

  function applyAll() {
    if (!applying) return;
    if (mocks.size) {
      if (recompileNeeded) {
        if (pageFragment) restoreFragment(pageFragment);
        pageFragment = null;
        recompileNeeded = false;
      }
      if (!pageFragment) {
        const root = document.documentElement;
        pageFragment = compileFragmentFrom(root, [], /*suppressRootIf*/ true);
        if (schema) {
          for (const [name, typeKey] of Object.entries(schema.models)) {
            appendVarSites(pageFragment, typeKey, root, [], [name]);
          }
        }
        warnRootVarCollisions(pageFragment);
      }
      applyFragment(pageFragment);
    }
    printLoadSummary();
    if (mocks.size && !ulReady) {
      ulReady = true;
      document.documentElement.classList.add('ul-ready');
      resolveReady();
    }
    for (const resolve of applyWaiters.splice(0)) resolve();
  }

  // -- Layers --------------------------------------------------------------------------
  //
  // Mock data is plain data, copied in layer by layer, so later changes to an object a
  // page passed in change nothing, and a scenario can reset the models to a snapshot.

  function addModel(name, raw) {
    mocks.set(name, raw);
    Object.defineProperty(api.data, name, {
      get: () => reactive(mocks.get(name)),
      set: (data) => {
        mergeModel(name, data, /*replace*/ true, /*write*/ true);
        recompile();
      },
      enumerable: true,
      configurable: true,
    });
  }

  function removeModel(name) {
    mocks.delete(name);
    delete api.data[name];
  }

  function recompile() {
    if (pageFragment) recompileNeeded = true;
    scheduleApply();
  }

  // Objects merge field by field; arrays and other values replace.
  function mergeInto(target, data) {
    for (const [key, value] of Object.entries(data)) {
      if (isRecord(value) && isRecord(target[key])) mergeInto(target[key], value);
      else target[key] = value;
    }
  }

  // Stores a checked copy of `data` in the model `name`: merged into its data, or
  // replacing it, when a field the copy left out as rejected keeps its value. The model
  // keeps its object, so ul.data.name stays the same proxy.
  function mergeModel(name, data, replace, write = false) {
    const copy = importModel(name, data, write);
    if (copy === REJECTED) return;
    const target = mocks.get(name);
    if (!target) {
      addModel(name, copy);
    } else if (replace) {
      const raw = rawOf(data);
      for (const key of Object.keys(target)) {
        if (!Object.hasOwn(raw, key)) delete target[key];
      }
      Object.assign(target, copy);
    } else {
      mergeInto(target, copy);
    }
    if (schema) conform(mocks.get(name), schema.models[name], name);
  }

  function mergeLayer(layer, call) {
    layer = rawOf(layer);
    if (!isRecord(layer)) {
      report('error', whereNow(), call + ': expects an object of models, eg { player: { ... } }');
      return false;
    }
    for (const [name, data] of Object.entries(layer)) mergeModel(name, data, false);
    return true;
  }

  // -- Scenarios -----------------------------------------------------------------------

  const SCENARIO_NAME = /^[A-Za-z0-9_-]+$/;
  const scenarios = new Map(); // name -> a checked layer, or a function
  let baseModels = null;       // name -> the model's data after the page's layers
  let requestedScenario = null; // A setScenario() call made before the page's layers loaded
  let scenarioTicket = 0;

  function showScenario(name) {
    for (const model of Array.from(mocks.keys())) {
      if (!baseModels.has(model)) removeModel(model);
    }
    for (const [model, data] of baseModels) mergeModel(model, data, /*replace*/ true);
    handlers.scenario = newTables();
    const scenario = name === null ? null : scenarios.get(name);
    const label = "ul.scenario('" + name + "')";
    if (typeof scenario === 'function') {
      runningScenario = name;
      try {
        runAs(label, scenario);
      } catch (error) {
        report('error', (error instanceof Error && frameSource(error)) || label,
          label + ' threw ' + error);
      } finally {
        runningScenario = null;
      }
    } else if (scenario) {
      mergeLayer(scenario, label);
    }
    recompile();
  }

  // Shows a scenario, first loading scenarios/<name>.js when no file has registered it.
  // `source` and `call` name the request in messages.
  async function switchScenario(name, source, call) {
    const ticket = ++scenarioTicket;
    if (name !== null && !scenarios.has(name)) {
      let detail = '';
      if (loader && SCENARIO_NAME.test(name)) {
        const file = 'scenarios/' + name + '.js';
        const loaded = await loader.load(new URL(file, loader.folder).href, file);
        if (ticket !== scenarioTicket) return;
        detail = loaded ? ' (' + file + ' does not register it)'
          : ' (could not load ' + file + ')';
      }
      if (!scenarios.has(name)) {
        report('error', source, call + ": no scenario named '" + name + "'" + detail);
        return;
      }
    }
    showScenario(name);
  }

  // Without a schema, writes through ul.data store any value, so this copies objects and
  // arrays and keeps everything else as it is.
  function clonePlain(value) {
    if (Array.isArray(value)) return value.map(clonePlain);
    if (!isRecord(value)) return value;
    const out = {};
    for (const [key, item] of Object.entries(value)) out[key] = clonePlain(item);
    return out;
  }

  // A layer's models checked and copied, for showing later.
  function checkedLayer(layer) {
    const out = {};
    for (const [name, data] of Object.entries(layer)) {
      const copy = importModel(name, data, false);
      if (copy !== REJECTED) out[name] = copy;
    }
    return out;
  }

  // -- Public API ----------------------------------------------------------------------

  const methods = {
    mock(layer, data) {
      if (typeof layer === 'string') {
        report('warning', whereNow(), 'ul.mock(name, data) is the old form; use ul.mock({ '
          + layer + ': { ... } })', 'ul.mock(name, data)');
        if (mergeLayer({ [layer]: data }, 'ul.mock')) recompile();
        return api.data[layer];
      }
      if (mergeLayer(layer, 'ul.mock')) recompile();
      return undefined;
    },

    onAction(name, fn) {
      if (typeof name !== 'string' || !name.includes('.') || typeof fn !== 'function') {
        report('error', whereNow(),
          "ul.onAction: expects a name such as 'player.usePotion' and a function");
        return;
      }
      register('action', name, fn);
      checkActionName(name);
      // Without a schema, handlers decide which ul-on paths are actions.
      if (!schema) recompile();
    },

    onChange(path, fn) {
      if (typeof path !== 'string' || !path.includes('.') || typeof fn !== 'function') {
        report('error', whereNow(),
          "ul.onChange: expects a path such as 'deck.volume' and a function");
        return;
      }
      register('change', path, fn);
      checkChangePath(path);
    },

    defineFormat(name, fn) {
      if (typeof name !== 'string' || !name || typeof fn !== 'function') {
        report('error', whereNow(), 'ul.defineFormat: a format needs a name and a function');
        return;
      }
      register('format', name, fn);
      scheduleApply();
    },

    scenario(name, data) {
      if (typeof name !== 'string' || !SCENARIO_NAME.test(name)) {
        report('error', whereNow(),
          "ul.scenario: scenario names use letters, digits, '-', and '_'");
        return;
      }
      data = rawOf(data);
      if (typeof data === 'function') {
        scenarios.set(name, data);
      } else if (isRecord(data)) {
        scenarios.set(name, checkedLayer(data));
      } else {
        report('error', whereNow(), "ul.scenario('" + name + "'): expects an object of "
          + 'models, eg { player: { ... } }, or a function');
      }
    },

    setScenario(name = null) {
      if (!started) {
        requestedScenario = { name, source: whereNow() };
        return nextApply();
      }
      return switchScenario(name, whereNow(), 'ul.setScenario').then(nextApply);
    },
  };

  // Calls queued by ul-mock.js replay in order before the first call made after this
  // file loaded, and after the schema registers, so they are checked against it.
  function flushQueue() {
    if (!loader) return;
    for (const call of loader.queue.splice(0)) {
      replaying = call.origin;
      try {
        const result = methods[call.method](...call.args);
        call.settle?.(result);
      } finally {
        replaying = null;
      }
    }
  }

  let resolveReady = loader?.resolveReady;
  if (!loader) api.ready = new Promise((resolve) => { resolveReady = resolve; });
  api.native = false;
  for (const [name, fn] of Object.entries(methods)) {
    api[name] = (...args) => {
      flushQueue();
      return fn(...args);
    };
  }
  Object.defineProperty(api, SCHEMA_HOOK, {
    value: (doc, defaults) => {
      registerSchema(doc, defaults);
      flushQueue();
    },
  });
  window.ul = api;

  // `failed` lists the files ul-mock.js could not load.
  async function start(failed = []) {
    if (started) return;
    started = true;
    flushQueue();
    for (const file of failed) {
      report('error', file.source, 'could not load ' + file.url + ' (skipped)');
    }
    baseModels = new Map();
    for (const [name, raw] of mocks) baseModels.set(name, clonePlain(raw));
    const param = new URLSearchParams(location.search).get('ul-scenario');
    if (param !== null) {
      await switchScenario(param, PAGE, '?ul-scenario=' + param);
    } else if (requestedScenario?.name != null) {
      await switchScenario(requestedScenario.name, requestedScenario.source,
        'ul.setScenario');
    }
    applying = true;
    scheduleApply();
  }

  if (loader) {
    loader.start = start;
  } else if (document.readyState === 'loading') {
    document.addEventListener('DOMContentLoaded', () => start(), { once: true });
  } else {
    queueMicrotask(() => start());
  }
})();
