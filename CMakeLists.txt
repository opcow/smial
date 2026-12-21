# Must be set before cmake_minimum_required so sub-projects with old min-version don't error
set(CMAKE_POLICY_VERSION_MINIMUM 3.5)
cmake_minimum_required(VERSION 3.20)
project(smial CXX)
if(APPLE)
  enable_language(OBJCXX)  # src/macos.mm
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

# ── nlohmann/json ────────────────────────────────────────────────────────────
FetchContent_Declare(nlohmann_json
  GIT_REPOSITORY https://github.com/nlohmann/json.git
  GIT_TAG        v3.11.3
  GIT_SHALLOW    TRUE
)
FetchContent_MakeAvailable(nlohmann_json)

# ── hidapi ───────────────────────────────────────────────────────────────────
FetchContent_Declare(hidapi
  GIT_REPOSITORY https://github.com/libusb/hidapi.git
  GIT_TAG        hidapi-0.14.0
  GIT_SHALLOW    TRUE
  OVERRIDE_FIND_PACKAGE
)
# Static on macOS/Linux: a shared libhidapi is linked via @rpath/$ORIGIN to the build
# tree and isn't shipped, so the released binary couldn't start. (Windows keeps the DLL;
# it's copied next to smial.exe below and packaged.) CMP0077 NEW lets this plain
# variable override hidapi's option(BUILD_SHARED_LIBS ... ON).
if(NOT WIN32)
  set(CMAKE_POLICY_DEFAULT_CMP0077 NEW)
  set(BUILD_SHARED_LIBS OFF)
endif()
FetchContent_MakeAvailable(hidapi)
unset(BUILD_SHARED_LIBS)

# ── GLFW ─────────────────────────────────────────────────────────────────────
FetchContent_Declare(glfw
  GIT_REPOSITORY https://github.com/glfw/glfw.git
  GIT_TAG        3.4
  GIT_SHALLOW    TRUE
)
set(GLFW_BUILD_DOCS     OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS    OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(glfw)

# ── Dear ImGui ───────────────────────────────────────────────────────────────
# docking branch: enables multi-viewport so popups (e.g. the keycode picker) can
# float as separate OS windows, draggable outside the main window.
# Pinned to a docking release tag rather than the moving branch, so a fresh
# configure (or CI) can't pull in API removals unannounced. 1.92+ also rasterizes
# fonts at each viewport's framebuffer scale, which is what keeps text sharp on Retina.
FetchContent_Declare(imgui
  GIT_REPOSITORY https://github.com/ocornut/imgui.git
  GIT_TAG        v1.93.1-docking
  GIT_SHALLOW    TRUE
)
FetchContent_MakeAvailable(imgui)

find_package(OpenGL REQUIRED)

add_library(imgui_lib STATIC
  ${imgui_SOURCE_DIR}/imgui.cpp
  ${imgui_SOURCE_DIR}/imgui_draw.cpp
  ${imgui_SOURCE_DIR}/imgui_tables.cpp
  ${imgui_SOURCE_DIR}/imgui_widgets.cpp
  ${imgui_SOURCE_DIR}/backends/imgui_impl_glfw.cpp
  ${imgui_SOURCE_DIR}/backends/imgui_impl_opengl3.cpp
)
target_include_directories(imgui_lib PUBLIC
  ${imgui_SOURCE_DIR}
  ${imgui_SOURCE_DIR}/backends
)
target_link_libraries(imgui_lib PUBLIC glfw OpenGL::GL)

# ── nativefiledialog-extended ─────────────────────────────────────────────────
FetchContent_Declare(nfd
  GIT_REPOSITORY https://github.com/btzy/nativefiledialog-extended.git
  GIT_TAG        v1.2.1
  GIT_SHALLOW    TRUE
)
FetchContent_MakeAvailable(nfd)

# ── smial ─────────────────────────────────────────────────────────────────────
add_executable(smial
  src/main.cpp
  src/hid.cpp
  src/protocol.cpp
  src/keycodes.cpp
  src/layout.cpp
  src/preset.cpp
  src/gui.cpp
  src/cli.cpp
)

target_include_directories(smial PRIVATE src)

# Version, shown in the GUI and by `smial --version`. -DSMIAL_VERSION=x.y.z wins (CI
# passes the tag on release builds); otherwise git describe, so a build from between
# releases says so (e.g. 0.7.0-2-g1ec3e31). Set when CMake configures, not on every build.
if(NOT SMIAL_VERSION)
  execute_process(
    COMMAND git describe --tags --dirty
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    OUTPUT_VARIABLE SMIAL_GIT_DESCRIBE OUTPUT_STRIP_TRAILING_WHITESPACE
    ERROR_QUIET)
  string(REGEX REPLACE "^v" "" SMIAL_VERSION "${SMIAL_GIT_DESCRIBE}")
endif()
if(NOT SMIAL_VERSION)
  set(SMIAL_VERSION "0.0.0")
endif()
# Numeric part only (0.7.0), for places that require it such as the macOS Info.plist.
string(REGEX MATCH "^[0-9]+(\\.[0-9]+)*" SMIAL_VERSION_NUMBER "${SMIAL_VERSION}")
if(NOT SMIAL_VERSION_NUMBER)
  set(SMIAL_VERSION_NUMBER "0.0.0")
endif()
message(STATUS "Smial version: ${SMIAL_VERSION}")
target_compile_definitions(smial PRIVATE SMIAL_VERSION="${SMIAL_VERSION}")

# hidapi exports platform-specific targets; pick the right one
if(WIN32)
  set(HIDAPI_TARGET hidapi::winapi)
elseif(APPLE)
  set(HIDAPI_TARGET hidapi::darwin)
else()
  # Linux hidraw backend (needs libudev) — matches the hidraw udev rule below
  set(HIDAPI_TARGET hidapi::hidraw)
endif()

target_link_libraries(smial PRIVATE
  imgui_lib
  ${HIDAPI_TARGET}
  nlohmann_json::nlohmann_json
  nfd
  OpenGL::GL
)

if(APPLE)
  # Native title bar, accent color
  target_sources(smial PRIVATE src/macos.mm)
  set_source_files_properties(src/macos.mm PROPERTIES COMPILE_OPTIONS "-fobjc-arc")
  target_link_libraries(smial PRIVATE "-framework Cocoa")
endif()

if(WIN32)
  # exe/window icon
  enable_language(RC)
  target_sources(smial PRIVATE icon/smial.rc)
  # setupapi needed by hidapi on Windows; dwmapi for rounded-corner window attribute
  target_link_libraries(smial PRIVATE setupapi dwmapi)
  # Windows subsystem (no console ever created); CLI re-attaches via AttachConsole
  set_target_properties(smial PROPERTIES WIN32_EXECUTABLE TRUE)
  target_link_options(smial PRIVATE /ENTRY:mainCRTStartup)
  # copy hidapi.dll next to the exe after build
  add_custom_command(TARGET smial POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
      $<TARGET_FILE:hidapi::winapi>
      $<TARGET_FILE_DIR:smial>
  )
elseif(APPLE)
  # hidapi on macOS needs IOKit and CoreFoundation
  target_link_libraries(smial PRIVATE
    "-framework IOKit"
    "-framework CoreFoundation"
  )
  # Suppress macOS OpenGL deprecation warnings (OpenGL still works, just deprecated since 10.14)
  target_compile_definitions(smial PRIVATE GL_SILENCE_DEPRECATION)

  # Build as Smial.app so it launches from Finder/Dock. The binary inside is still
  # the CLI too: Smial.app/Contents/MacOS/Smial <command>.
  set_target_properties(smial PROPERTIES
    MACOSX_BUNDLE                         TRUE
    OUTPUT_NAME                           Smial
    MACOSX_BUNDLE_INFO_PLIST              ${CMAKE_CURRENT_SOURCE_DIR}/cmake/Info.plist.in
    MACOSX_BUNDLE_BUNDLE_NAME             Smial
    MACOSX_BUNDLE_ICON_FILE               smial.icns
    MACOSX_BUNDLE_GUI_IDENTIFIER          com.github.opcow.smial
    MACOSX_BUNDLE_SHORT_VERSION_STRING    ${SMIAL_VERSION_NUMBER}
    MACOSX_BUNDLE_BUNDLE_VERSION          ${SMIAL_VERSION_NUMBER}
    MACOSX_BUNDLE_COPYRIGHT               "See LICENSE"
  )
  # Ad-hoc sign the whole bundle. The linker only signs the executable, which leaves
  # Info.plist unsealed; a downloaded (quarantined) bundle like that is reported by
  # Gatekeeper as "damaged". A bundle-wide ad-hoc signature turns that into the usual
  # "unverified developer" prompt (right-click > Open). Not a Developer ID signature.
  # The icon (drawn by icon/make_icon.swift) is copied here, not through
  # MACOSX_PACKAGE_LOCATION, because that copy can run after signing and break the seal.
  set_property(TARGET smial APPEND PROPERTY
    LINK_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/icon/smial.icns)
  add_custom_command(TARGET smial POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory $<TARGET_BUNDLE_CONTENT_DIR:smial>/Resources
    COMMAND ${CMAKE_COMMAND} -E copy
      ${CMAKE_CURRENT_SOURCE_DIR}/icon/smial.icns
      $<TARGET_BUNDLE_CONTENT_DIR:smial>/Resources/smial.icns
    COMMAND codesign --force --deep --sign - $<TARGET_BUNDLE_DIR:smial>
    COMMENT "Ad-hoc signing Smial.app"
  )
else()
  # Linux: hidapi uses the hidraw backend (install libudev-dev)
  # nfd uses GTK3 (install libgtk-3-dev) or xdg-desktop-portal
  # HID device access without root requires a udev rule, e.g.:
  #   /etc/udev/rules.d/70-keychron.rules:
  #   SUBSYSTEM=="hidraw", ATTRS{idVendor}=="3434", ATTRS{idProduct}=="0610", MODE="0666"
endif()
