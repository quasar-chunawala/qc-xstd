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

include(FetchContent)

fetchcontent_declare(googletest
GIT_REPOSITORY
        https://github.com/google/googletest.git
    GIT_TAG main
)

fetchcontent_makeavailable(googletest)


message("QX_TESTS_ROOT : ${QX_TESTS_ROOT}")

set(QX_TESTS_HEADERS
    "${QX_CORE_ROOT}/utilities/contract_assert.h"
    "${QX_CORE_ROOT}/utilities/exception_guard.h"
)

set(QX_TESTS_SOURCES
    "${QX_TESTS_ROOT}/contract_assert_test/contract_assert_test.cpp"
    "${QX_TESTS_ROOT}/forward_list_test/forward_list_test.cpp"
    "${QX_TESTS_ROOT}/shared_ptr_test/shared_ptr_test.cpp"
    "${QX_TESTS_ROOT}/spsc_queue_test/spsc_queue_test.cpp"
    "${QX_TESTS_ROOT}/string_test/string_test.cpp"
    "${QX_TESTS_ROOT}/threadsafe_queue_test/threadsafe_queue_test.cpp"
    "${QX_TESTS_ROOT}/threadsafe_stack_test/threadsafe_stack_test.cpp"
    "${QX_TESTS_ROOT}/unique_ptr_test/unique_ptr_test.cpp"
    "${QX_TESTS_ROOT}/variant_test/variant_test.cpp"
    "${QX_TESTS_ROOT}/vector_test/vector_test.cpp"
)

add_executable(qxlibtests)

target_sources(qxlibtests
    PRIVATE
        ${QX_TESTS_SOURCES}
        ${QX_TESTS_HEADERS}
)

target_link_libraries(qxlibtests
    PRIVATE
        qxlib::qxlib
        GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(qxlibtests)

