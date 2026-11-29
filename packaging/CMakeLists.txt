cmake_minimum_required(VERSION 3.21)

# Root of a prebuilt xqt package (libxqt_<version>/): picks <Windows|Linux|MacOS>/<Arch>
# for the current build, adds it to CMAKE_PREFIX_PATH so find_package(xqt) finds it,
# and exposes LIBXQT_DIR. Copied into the package by .github/workflows/build-xqt.yml.

if(WIN32)
    set(_XQT_OS "Windows")
elseif(APPLE)
    set(_XQT_OS "MacOS")
elseif(UNIX)
    set(_XQT_OS "Linux")
else()
    message(FATAL_ERROR "[xqt] Unsupported OS: ${CMAKE_SYSTEM_NAME}")
endif()

string(TOLOWER "${CMAKE_SYSTEM_PROCESSOR}" _PROC_LOWER)
if(_PROC_LOWER MATCHES "aarch64|arm64")
    set(_XQT_ARCH "arm64")
elseif(_PROC_LOWER MATCHES "x86_64|amd64|x64")
    set(_XQT_ARCH "amd64")
else()
    message(FATAL_ERROR "[xqt] Unsupported CPU architecture: ${CMAKE_SYSTEM_PROCESSOR}")
endif()

set(_XQT_TARGET_DIR "${CMAKE_CURRENT_SOURCE_DIR}/${_XQT_OS}/${_XQT_ARCH}")
if(NOT EXISTS "${_XQT_TARGET_DIR}")
    message(FATAL_ERROR "[xqt] Prebuilt xqt not found for ${_XQT_OS}/${_XQT_ARCH} at:${_XQT_TARGET_DIR}")
endif()

message(STATUS "[xqt] Using prebuilt package for: ${_XQT_OS}/${_XQT_ARCH}")

set(_NEW_PREFIX_PATH "${_XQT_TARGET_DIR};${CMAKE_PREFIX_PATH}")
set(CMAKE_PREFIX_PATH "${_NEW_PREFIX_PATH}" PARENT_SCOPE)
set(LIBXQT_DIR "${_XQT_TARGET_DIR}" PARENT_SCOPE)
