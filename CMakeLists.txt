cmake_minimum_required(VERSION 3.3...4.0)

project(qxlib VERSION 1.0)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")

include(set_qxlib_dirs)

# #################################################################
# Global Settings
# #################################################################
include(architecture)
include(check_compiler)
set(arch "")
qxlibget_target(arch)

set(compiler "")
set(version "")
qxlibcheck_compiler(compiler version)

if(${compiler} STREQUAL "GCC" AND ${version} VERSION_GREATER_EQUAL 16)
  set(QX_CXX_STANDARD 26)
else()
  set(QX_CXX_STANDARD 20)
endif()

set(CMAKE_CXX_STANDARD ${QX_CXX_STANDARD})              # C++ standard
set(CMAKE_CXX_STANDARD_REQUIRED ON)                       # Error, if the compiler doesn't support it
set(CMAKE_CXX_EXTENSIONS OFF)

option(ENABLE_CLANG_TIDY "" OFF)

# #################################################################
# Project components
# #################################################################
enable_testing()

add_subdirectory(core)
add_subdirectory(tests)