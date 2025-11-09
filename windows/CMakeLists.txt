# Project-level configuration.
cmake_minimum_required(VERSION 3.14)
project(runner LANGUAGES CXX)

# The name of the executable created for the application. Change this to change
# the on-disk name of your application.
set(BINARY_NAME "screen_recorder")

# Any new source files that you add to your application should be added here.
# This allows the build system to see your new files and compile them
# automatically.
#
# The `lib/main.dart` file is already included by default.
list(APPEND APPLICATION_SOURCES
  "runner/main.cpp"
  "runner/flutter_window.cpp"
  "runner/utils.cpp"
  "runner/screen_recorder_plugin.cpp"
  "runner/run_loop.cpp"
  "runner/win32_window.cpp"
)

# Used to conditionally compile tool-specific code.
set(EPHEMERAL_DIR "${CMAKE_CURRENT_SOURCE_DIR}/ephemeral")

# List of absolute paths to libraries that should be bundled with the
# application. This list could contain prebuilt libraries, or libraries created
# by an external build triggered from this build file.
set(APPLICATION_LIBRARIES)

# List of absolute paths to frameworks that should be bundled with the
# application.
set(APPLICATION_FRAMEWORKS)

# The unique GTK application identifier for this application. See:
# https://wiki.gnome.org/HowDoI/ChooseApplicationID
set(APPLICATION_ID "com.example.screen_recorder")

# The Windows UWP application ID. This must be a GUID.
set(APPLICATION_WIN_UWP_ID "01234567-89AB-CDEF-0123-456789ABCDEF")

# The Windows high DPI flag. This must be either "PerMonitor" or
# "PerMonitorV2".
set(APPLICATION_DPI_AWARENESS "PerMonitorV2")

# The Windows runner build configuration. This must be either "Debug" or
# "Release".
set(APPLICATION_BUILD_CONFIG "Debug")

# The Windows runner architecture. This must be either "x64" or "arm64".
set(APPLICATION_ARCH "x64")

# The Windows runner mode. This must be either "win32" or "uwp".
set(APPLICATION_RUNNER_MODE "win32")

# Use the Flutter tooling utilities to configure the build.
include("${EPHEMERAL_DIR}/generated_config.cmake")

# === Installation ===
# Support files are copied into place next to the executable, so that it can
# run without requiring that it be run from a specific location.
set(BINARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIG>")
set(INSTALL_BINARY_OUTPUT_DIRECTORY ".")

# List of absolute paths to libraries that should be bundled with the
# application. This list could contain prebuilt libraries, or libraries created
# by an external build triggered from this build file.
list(APPEND INSTALL_APPLICATION_LIBRARIES
  "${FLUTTER_ENGINE_DIR}/flutter_windows.dll"
)

# List of absolute paths to frameworks that should be bundled with the
# application.
list(APPEND INSTALL_APPLICATION_FRAMEWORKS)

# The unique GTK application identifier for this application.
set(INSTALL_APPLICATION_ID "com.example.screen_recorder")

# The Windows UWP application ID. This must be a GUID.
set(INSTALL_APPLICATION_WIN_UWP_ID "01234567-89AB-CDEF-0123-456789ABCDEF")

# The Windows high DPI flag. This must be either "PerMonitor" or
# "PerMonitorV2".
set(INSTALL_APPLICATION_DPI_AWARENESS "PerMonitorV2")

# The Windows runner build configuration. This must be either "Debug" or
# "Release".
set(INSTALL_APPLICATION_BUILD_CONFIG "Release")

# The Windows runner architecture. This must be either "x64" or "arm64".
set(INSTALL_APPLICATION_ARCH "x64")

# The Windows runner mode. This must be either "win32" or "uwp".
set(INSTALL_APPLICATION_RUNNER_MODE "win32")

# Use the Flutter tooling utilities to configure the build.
include("${EPHEMERAL_DIR}/generated_install_config.cmake")

