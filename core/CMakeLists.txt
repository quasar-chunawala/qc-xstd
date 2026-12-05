cmake_minimum_required(VERSION 3.3...4.0)

include(architecture)
include(check_compiler)
set(arch "")
qxlibget_target(arch)
message(STATUS "Architecture : ${arch}")

set(compiler "")
set(version "")
qxlibcheck_compiler(compiler version)
message(STATUS "Compiler: ${compiler}")
message(STATUS "Version: ${version}")

if(${compiler} STREQUAL "GCC" AND ${version} VERSION_GREATER_EQUAL 16)
  set(QX_CXX_STANDARD 26)
else()
  set(QX_CXX_STANDARD 20)
endif()

set(CMAKE_CXX_STANDARD ${QX_CXX_STANDARD})              # C++ standard
set(CMAKE_CXX_STANDARD_REQUIRED ON)     # Error, if the compiler doesn't support it

set(CORE_SOURCES "")

set(CORE_HEADERS
    "${QX_CORE_ROOT}/concurrency/threadsafe_queue.h"
    "${QX_CORE_ROOT}/concurrency/threadsafe_stack.h"
    "${QX_CORE_ROOT}/configuration/hardening.h"
    "${QX_CORE_ROOT}/containers/forward_list.h"
    "${QX_CORE_ROOT}/containers/vector.h"
    "${QX_CORE_ROOT}/lock_free/spsc_queue.h"
    "${QX_CORE_ROOT}/smart_pointers/shared_ptr.h"
    "${QX_CORE_ROOT}/smart_pointers/unique_ptr.h"
    "${QX_CORE_ROOT}/string/string.h"
    "${QX_CORE_ROOT}/tagged_union/poly_array.h"
    "${QX_CORE_ROOT}/tagged_union/utilities.h"
    "${QX_CORE_ROOT}/tagged_union/utils.h"
    "${QX_CORE_ROOT}/tagged_union/variant.h"
    "${QX_CORE_ROOT}/tagged_union/visit.h"
    "${QX_CORE_ROOT}/utilities/exception_guard.h"
    "${QX_CORE_ROOT}/utilities/contract_assert.h"
)

# qxlib is a header-only library
add_library(qxlib INTERFACE)
add_library(qxlib::qxlib ALIAS qxlib)

target_sources(qxlib
    INTERFACE 
        FILE_SET HEADERS
        BASE_DIRS "${QX_ROOT}"
        FILES ${CORE_HEADERS}
)

set_target_properties(qxlib PROPERTIES VERIFY_INTERFACE_HEADER_SETS ON)

target_compile_features(qxlib INTERFACE cxx_std_${CMAKE_CXX_STANDARD})
if(MSVC)
    target_compile_options(qxlib INTERFACE /W4 /permissive-)
else()
    target_compile_options(qxlib INTERFACE -Wall -Wextra -Wpedantic)
endif()

if(CPP26_REFLECTIONS_SUPPORTED)
    target_compile_options(qxlib INTERFACE -freflection)
endif()