
# The page loaded at startup when config.ini leaves initial_url empty (can be overridden
# from the command line).
set(DEFAULT_PAGE_URL "file:///ui/welcome.html" CACHE STRING "Default page URL")


# EXPERIMENTAL:
# Set this to TRUE to embed assets directly into the executable.
set(SHOULD_EMBED_FILES FALSE)

# Generate the configuration header
configure_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/src/Config.h.in
    ${CMAKE_CURRENT_BINARY_DIR}/src/Config.h
    @ONLY
)

set(SOURCE_FILES "src/Browser.h"
                 "src/Browser.cpp"
                 "src/Page.h"
                 "src/Page.cpp"
                 "src/Toolbar.h"
                 "src/Toolbar.cpp"
                 "src/UI.h"
                 "src/UI.cpp"
                 "src/main.cpp"
                 "src/config/IniParser.h"
                 "src/config/IniParser.cpp"
                 "src/config/RuntimeConfig.h"
                 "src/config/RuntimeConfig.cpp"
                 "${CMAKE_CURRENT_BINARY_DIR}/src/Config.h")

if (SHOULD_EMBED_FILES)
	set(SOURCE_FILES ${SOURCE_FILES}
					 "src/platform/EmbeddedFileSystem.h"
					 "src/platform/EmbeddedFileSystem.cpp")
    add_app(MiniBrowser EMBED_FILES NEEDS_INSPECTOR SOURCES ${SOURCE_FILES})
else ()
    add_app(MiniBrowser NEEDS_INSPECTOR SOURCES ${SOURCE_FILES})
endif ()

# Add the binary dir to include paths so Config.h can be found
target_include_directories(MiniBrowser PRIVATE ${CMAKE_CURRENT_BINARY_DIR}/src)

# Install config.ini to output directory (only if not already present, to preserve local edits)
if (UL_PLATFORM MATCHES "macos")
    set(_CONFIG_INI_DEST "${INSTALL_DIR}/MiniBrowser/MiniBrowser.app/Contents/Resources/config.ini")
else ()
    set(_CONFIG_INI_DEST "${INSTALL_DIR}/MiniBrowser/config.ini")
endif ()
install(CODE "
    set(_src \"${CMAKE_CURRENT_SOURCE_DIR}/config.ini\")
    set(_dst \"\${CMAKE_INSTALL_PREFIX}/${_CONFIG_INI_DEST}\")
    # A directory at the destination is never legitimate: an earlier install
    # rule's '<dst>/../' destination made CMake create config.ini as a
    # directory (with the file nested inside) on macOS. Remove it so the
    # tree self-heals.
    if(IS_DIRECTORY \"\${_dst}\")
        message(STATUS \"Removing bad config.ini directory: \${_dst}\")
        file(REMOVE_RECURSE \"\${_dst}\")
    endif()
    if(NOT EXISTS \"\${_dst}\")
        message(STATUS \"Installing: \${_dst}\")
        get_filename_component(_dst_dir \"\${_dst}\" DIRECTORY)
        file(INSTALL \"\${_src}\" DESTINATION \"\${_dst_dir}\" USE_SOURCE_PERMISSIONS)
    else()
        message(STATUS \"Skipping (already exists): \${_dst}\")
    endif()
")
