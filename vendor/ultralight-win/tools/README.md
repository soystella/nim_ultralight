# Ultralight - Tools

Various developer tools for the Ultralight SDK:

 * MiniBrowser - Simple browser app, can be used to test capabilities of the renderer
 * scripts/gen-mock-data.py - Sets up a mockup of a data-bound page in a browser
   with mock data, and checks pages against your app's data-binding schema
   (dom::data::Context::schema() or DumpSchema()). Run `python scripts/gen-mock-data.py --help` for usage.
 * scripts/ul-mock.js - The script a mocked-up page loads. In a browser it loads
   ul-mock-runtime.js, your schema, and your mock data; inside Ultralight it loads
   nothing.
 * scripts/ul-mock-runtime.js - The browser runtime gen-mock-data.py copies next to your
   page. It renders the page's bindings from mock data and reports, in the browser
   console, mock data and markup that don't match your schema.
 * scripts/gen-typescript.py - Generates TypeScript declarations for page code from your app's
   JS API schema (js::API::schema() or DumpSchema()). Run `python scripts/gen-typescript.py --help` for usage.
