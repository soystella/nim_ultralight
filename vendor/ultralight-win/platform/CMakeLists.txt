# Standalone build for the Ultralight Platform reference implementations.
# This file is used by the exported/published tree (and by SDK consumers via
# SDK/platform); the Ultralight all-in-one build compiles these sources
# directly into AppCore and does not use it.
cmake_minimum_required(VERSION 3.15)
project(UltralightPlatform C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Point this at an extracted Ultralight SDK root (the directory containing
# include/, bin/, lib/). When this tree is built from SDK/platform inside an
# SDK, the default resolves it automatically.
set(UL_SDK_PATH "${CMAKE_CURRENT_SOURCE_DIR}/.." CACHE PATH
    "Path to the Ultralight SDK root (contains include/)")

if (NOT EXISTS "${UL_SDK_PATH}/include/Ultralight/Ultralight.h")
    message(FATAL_ERROR "UL_SDK_PATH does not look like an Ultralight SDK root: ${UL_SDK_PATH}")
endif ()

add_library(Platform STATIC)
add_library(Ultralight::Platform ALIAS Platform)

set_property(TARGET Platform PROPERTY POSITION_INDEPENDENT_CODE ON)

target_include_directories(Platform
    PUBLIC
        "${CMAKE_CURRENT_SOURCE_DIR}/include"
        "${UL_SDK_PATH}/include"
    PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/src"
)

# Pre-generated shader headers (DXBC byte arrays and GLSL text).
target_include_directories(Platform PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/shaders/generated/headers")

target_sources(Platform PRIVATE
    src/GPUDriver.cpp
    src/Factories.cpp
    src/logger/FileLogger.cpp
    src/filesystem/FileUtils.cpp
)

if (WIN32)
    # Both D3D backends compile; the framework-style DRIVER_* tokens select
    # what the umbrella header exposes and are on by default here.
    target_compile_definitions(Platform PUBLIC DRIVER_D3D11 DRIVER_D3D12)
    target_compile_definitions(Platform PRIVATE _UNICODE UNICODE NOMINMAX)

    target_sources(Platform PRIVATE
        src/gpu/d3d11/GPUContextD3D11.cpp
        src/gpu/d3d11/GPUDriverD3D11.cpp
        src/gpu/d3d11/SwapChainD3D11.cpp
        src/gpu/d3d12/GPUContextD3D12.cpp
        src/gpu/d3d12/GPUDriverD3D12.cpp
        src/gpu/d3d12/SwapChainD3D12.cpp
        src/gpu/d3d12/DescriptorAllocator.cpp
        src/gpu/d3d12/D3D12MemAlloc.cpp
        src/fonts/FontLoaderWin.cpp
        src/fonts/TextAnalysisSource.cpp
        src/filesystem/FileSystemWin.cpp
        src/clipboard/ClipboardWin.cpp
        src/surface/DIBSurface.cpp
        src/audio/AudioOutputWASAPI.cpp
    )

    target_link_libraries(Platform PUBLIC
        d3d11 d3d12 dxgi d3dcompiler Dwrite Shlwapi Usp10 Ole32 Avrt)
elseif (APPLE)
    target_sources(Platform PRIVATE
        src/FactoriesMac.mm
        src/gpu/metal/GPUContextMetal.mm
        src/gpu/metal/GPUDriverMetal.mm
        src/fonts/FontLoaderMac.mm
        src/filesystem/FileSystemMac.mm
        src/clipboard/ClipboardMac.mm
        src/audio/AudioOutputCoreAudio.cpp
    )

    set_property(TARGET Platform APPEND_STRING PROPERTY COMPILE_FLAGS "-fobjc-arc")

    target_link_libraries(Platform PUBLIC
        "-framework Metal" "-framework QuartzCore" "-framework CoreText"
        "-framework CoreFoundation" "-framework Foundation" "-framework AppKit"
        "-framework AudioToolbox" "-framework CoreAudio")

    # Compile the shipped MSL to a metallib when the Metal toolchain is
    # available; the committed source text is the fallback input.
    list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")
    include(CompileMetalShaders)
    compile_metal_shaders_if_needed(Platform)
else ()
    # Linux. GLFW 3.4 or newer comes from the system (the AppCore framework
    # vendors its own copy; standalone consumers install glfw3 development
    # packages, or build GLFW from source on distributions that ship 3.3).
    # The GL context requires glfwInit() to have run before creation.
    find_package(glfw3 3.4 QUIET)
    if (NOT glfw3_FOUND)
        find_package(PkgConfig REQUIRED)
        pkg_check_modules(GLFW3 REQUIRED glfw3>=3.4)
    endif ()

    target_sources(Platform PRIVATE
        src/gpu/gl/GPUContextGL.cpp
        src/gpu/gl/GPUDriverGL.cpp
        src/gpu/gl/gl.c
        src/fonts/FontLoaderLinux.cpp
        src/filesystem/FileSystemBasic.cpp
        src/clipboard/ClipboardX11.cpp
        src/surface/XShmSurface.cpp
        src/audio/AudioOutputPulse.cpp
    )

    # Vendored glad + KHR headers.
    target_include_directories(Platform PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src/gpu/gl")

    # The clipboard speaks X11 directly (its own connections); the audio sink
    # loads libpulse at run time (dlopen), never at link time.
    find_package(X11 REQUIRED)
    if (glfw3_FOUND)
        target_link_libraries(Platform PUBLIC glfw fontconfig X11::X11 ${CMAKE_DL_LIBS})
    else ()
        target_include_directories(Platform PRIVATE ${GLFW3_INCLUDE_DIRS})
        target_link_libraries(Platform PUBLIC ${GLFW3_LIBRARIES} fontconfig X11::X11 ${CMAKE_DL_LIBS})
    endif ()
endif ()
