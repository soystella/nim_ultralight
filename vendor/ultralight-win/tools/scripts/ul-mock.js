/*
 * ul-mock.js: mock up an Ultralight data-bound page in a browser.
 *
 * A page needs one tag:
 *
 *   <script src="ul-mock.js"></script>
 *
 * In a browser this file loads the mock data in layers, and a later layer wins:
 *
 *   1. ul-mock-runtime.js, ul-schema.js (your schema and the app's values saved with
 *      it), and mock-data.js, from this file's folder.
 *   2. The files named in the tag's data-mock attribute (space-separated, relative to
 *      the page):  <script src="ul-mock.js" data-mock="shop-data.js"></script>
 *   3. The page's own <script type="ul-mock"> blocks, in page order.
 *
 * Then it renders the page. A file that fails to load is an error, and the rest still
 * load. Scenario files load by name when a scenario is requested (see
 * ul-mock-runtime.js, which describes the API). The mock data arrives after
 * DOMContentLoaded, so wait for ul.ready before reading it. Calls to the ul API made
 * before ul-mock-runtime.js loads run once it does.
 *
 * Inside Ultralight this file loads nothing and the app's data takes over, so the tag
 * can stay in the page. The API is still defined there: ul.native is true, ul.ready
 * resolves after the first update, ul.errors stays empty, and the other calls do
 * nothing.
 *
 * gen-mock-data.py rewrites this file on every run, so don't edit it.
 */
(() => {
  'use strict';

  const METHODS = ['mock', 'onAction', 'onChange', 'defineFormat', 'scenario', 'setScenario'];

  if (/\bUltralight\//.test(navigator.userAgent)) {
    const root = document.documentElement;
    const ready = new Promise((resolve) => {
      if (root.classList.contains('ul-ready')) {
        resolve();
        return;
      }
      const observer = new MutationObserver(() => {
        if (root.classList.contains('ul-ready')) {
          observer.disconnect();
          resolve();
        }
      });
      observer.observe(root, { attributes: true, attributeFilter: ['class'] });
    });
    // Ultralight can define `ul` for its own APIs, so extend it rather than replace it.
    // ul-mock-runtime.js defines the same members.
    const inert = () => {};
    Object.assign(window.ul ??= {}, {
      native: true,
      ready,
      data: {},
      actions: [],
      errors: [],
      mock: inert, onAction: inert, onChange: inert, defineFormat: inert, scenario: inert,
      setScenario: () => Promise.resolve(),
    });
    return;
  }

  const tag = document.currentScript;
  const folder = tag ? tag.src : document.baseURI;
  const parent = document.head || document.documentElement;

  // ul-mock-runtime.js takes over this object: it replays the queued calls, resolves
  // `ready`, names problems after `sources`, loads scenario files through `load`, and
  // sets `start`, which runs once every file and block has run.
  const hook = {
    queue: [],
    resolveReady: null,
    start: null,
    folder,
    sources: new WeakMap(), // script element -> the name its problems are reported under
    load,
  };
  const ul = window.ul = {
    native: false,
    ready: new Promise((resolve) => { hook.resolveReady = resolve; }),
    data: {},
    actions: [],
    errors: [],
  };
  for (const method of METHODS) {
    ul[method] = (...args) => {
      // The Error records the caller, which the runtime names in its messages.
      const call = { method, args, origin: new Error(), settle: null };
      hook.queue.push(call);
      if (method === 'setScenario') return new Promise((resolve) => { call.settle = resolve; });
      return undefined;
    };
  }
  Object.defineProperty(ul, Symbol.for('ul-mock.loader'), { value: hook });

  // Resolves to whether the file loaded.
  function load(url, source) {
    return new Promise((resolve) => {
      const script = document.createElement('script');
      script.src = url;
      script.async = false; // Inserted scripts then run in insertion order.
      hook.sources.set(script, source);
      script.onload = script.onerror = (event) => {
        script.remove();
        resolve(event.type === 'load');
      };
      parent.appendChild(script);
    });
  }

  const page = decodeURIComponent(location.pathname.split('/').pop()) || 'the page';
  const files = ['ul-mock-runtime.js', 'ul-schema.js', 'mock-data.js'].map((name) =>
    ({ source: name, url: new URL(name, folder).href }));
  for (const name of (tag?.getAttribute('data-mock') ?? '').split(/\s+/)) {
    if (name) files.push({ source: name, url: new URL(name, document.baseURI).href });
  }
  const parsed = new Promise((resolve) => {
    if (document.readyState === 'loading') {
      document.addEventListener('DOMContentLoaded', resolve, { once: true });
    } else {
      resolve();
    }
  });

  Promise.all([Promise.all(files.map((file) => load(file.url, file.source))), parsed])
    .then(([loaded]) => {
      // The browser ignores these blocks; a copy of each runs as a plain script.
      let count = 0;
      for (const block of document.querySelectorAll('script[type="ul-mock"]')) {
        const script = document.createElement('script');
        script.textContent = block.textContent;
        hook.sources.set(script, page + ' block ' + ++count);
        parent.appendChild(script);
        script.remove();
      }
      const failed = files.filter((file, index) => !loaded[index]);
      if (hook.start) {
        hook.start(failed);
      } else {
        for (const file of failed) console.error('[ul-mock] could not load ' + file.url);
      }
    });
})();
