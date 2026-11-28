# Ultralight Platform reference implementations

Reference implementations of Ultralight's Platform API: GPU drivers,
contexts, and swap chains (Direct3D 11/12, Metal, OpenGL), font loaders,
file systems, clipboards, audio outputs, a file logger, and the MIME-type
map. AppCore is built from these sources; you can read them, copy them into
your own engine, or build them standalone against the public Ultralight SDK
(`CMakeLists.txt` in this directory, `UL_SDK_PATH` pointing at an extracted
SDK).

This subtree is published under the Zlib license with each Ultralight
release, as the SDK's `platform/` folder (the license file is included
there).

Layout: `include/Platform/` holds the public headers, grouped by the
interface implemented (`gpu/`, `filesystem/`, `fonts/`, `clipboard/`,
`audio/`, `logger/`, `surface/`), with `<Platform/Platform.h>` as the
umbrella and `<Platform/Factories.h>` as the portable creation surface;
`src/` mirrors it.

Linux builds of the standalone tree resolve GLFW from the system and need
glfw3 3.4 or newer (the X11 platform; the reference GL context is a 4.2 core
context), plus fontconfig, X11 and Xext (the clipboard and the shared-memory
surface speak X directly), the GL
development headers, and the PulseAudio client headers (the audio sink loads
the library at run time).
