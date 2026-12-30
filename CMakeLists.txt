# Copyright 2026 Andreas Burnickl
# SPDX-License-Identifier: GPL-3.0-or-later
#
# The tests on the host: the library against a mock of the Arduino core, on GoogleTest. The
# library is built as gnu++11, as avr-gcc builds it for Arduino; only the tests are C++17,
# which GoogleTest needs; the presets cxx20 and clang-cxx20 build all of it as C++20. The
# warnings and the presets' instrumentation come from cmake/checks.cmake.
#
#   cmake --workflow --preset default    # the tests
#   make cxx20                           # the tests as C++20, by GCC and by clang
#   cmake --workflow --preset sanitize   # under ASan and UBSan
#   tools/coverage.sh                    # the tests, and what they reach

cmake_minimum_required(VERSION 3.25)
project(XmegaTimer LANGUAGES CXX)
enable_testing()
# For clangd, which reads it through .clangd.
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(cmake/checks.cmake)
find_package(GTest REQUIRED)
include(GoogleTest)

# The standards of the build on the host: the library as gnu++11, the tests as C++17, and what
# must not compile or must warn in both; or, under the presets cxx20 and clang-cxx20, all of it
# as C++20, which removes and changes what C++17 still allows, as an increment of a volatile or a
# reversed operator==.
if(XMEGATIMER_CXX20)
  set(library_standard gnu++20)
  set(test_standard cxx_std_20)
  set(check_standards c++20)
else()
  set(library_standard gnu++11)
  set(test_standard cxx_std_17)
  set(check_standards gnu++11 c++17)
endif()

# Utl, the library XmegaTimer depends on, as the submodule extern/Utl. A sketch takes the version
# library.properties pins, which tools/project.sh installs for the board; the tests compile the
# library against the same, so the submodule has to be at that version.
file(STRINGS library.properties depends REGEX "^depends=")
string(REGEX MATCH "Utl \\(=([0-9.]+)\\)" utl_depends "${depends}")
if(NOT utl_depends)
  message(FATAL_ERROR "library.properties pins no version of Utl in its depends=.")
endif()
set(utl_pinned ${CMAKE_MATCH_1})
set(utl_dir ${CMAKE_SOURCE_DIR}/extern/Utl)
file(STRINGS ${utl_dir}/library.properties utl_version REGEX "^version=")
if(NOT utl_version STREQUAL "version=${utl_pinned}")
  message(FATAL_ERROR "extern/Utl is not Utl ${utl_pinned}, which library.properties pins: "
                      "check out its tag v${utl_pinned}, or make setup where it is empty.")
endif()

# The mock of the Arduino core, which the library and Utl share.
add_library(arduino_mock STATIC test/mock/Arduino.cpp)
target_include_directories(arduino_mock PUBLIC test/mock)
target_compile_options(arduino_mock PRIVATE -std=${library_standard} ${CHECK_WARNINGS}
                                            ${CHECK_INSTRUMENT})

# Utl's sources, which the library's errors take: built against the mock, without the project's
# warnings and not counted by --coverage, as they are not the project's code; under the
# sanitizers as the tests are.
file(GLOB_RECURSE utl_sources CONFIGURE_DEPENDS ${utl_dir}/src/utl/*.cpp)
add_library(utl STATIC ${utl_sources})
target_include_directories(utl SYSTEM PUBLIC ${utl_dir}/src)
target_link_libraries(utl PUBLIC arduino_mock)
set(utl_instrument ${CHECK_INSTRUMENT})
list(REMOVE_ITEM utl_instrument --coverage -fcondition-coverage)
target_compile_options(utl PRIVATE -std=${library_standard} ${utl_instrument})

# Recursive, as a module has a folder of its own (docs/coding-style.md F-12). A test is named as
# the class it tests and Test, or a family of functions and _test (testing.md TS-5); the mock
# and the cases of what must not compile or must warn are no tests of their own.
file(GLOB_RECURSE library_sources CONFIGURE_DEPENDS src/xmega_timer/*.cpp)
file(GLOB_RECURSE test_sources CONFIGURE_DEPENDS test/*Test.cpp test/*_test.cpp)
list(FILTER test_sources EXCLUDE REGEX "/test/(mock|compile_fail|compile_warn)/")

# One library and one test program per variant: a switch that changes what is compiled makes
# a build of its own. A variant is added with its defines, as add_variant(tcc4 DEFINES
# XMEGATIMER_USE_TCC4=1), and in tools/project.sh for the examples. F_CPU is the 32 MHz of
# XMegaForArduino's ATxmega32E5, as its board defines it.
function(add_variant name)
  cmake_parse_arguments(PARSE_ARGV 1 arg "" "" "DEFINES")

  add_library(xmega_timer_${name} STATIC ${library_sources} test/mock/avr/io.cpp)
  target_include_directories(xmega_timer_${name} PUBLIC src)
  target_link_libraries(xmega_timer_${name} PUBLIC utl)
  target_compile_definitions(xmega_timer_${name} PUBLIC F_CPU=32000000uL ${arg_DEFINES})
  target_compile_options(xmega_timer_${name} PRIVATE -std=${library_standard} ${CHECK_WARNINGS}
                                                  ${CHECK_INSTRUMENT})
  target_link_options(xmega_timer_${name} PUBLIC ${CHECK_INSTRUMENT})

  add_executable(xmega_timer_test_${name} ${test_sources})
  target_compile_features(xmega_timer_test_${name} PRIVATE ${test_standard})
  # The root, so that a test includes its helpers as "test/...", as Google wants an include
  # to name the directory.
  target_include_directories(xmega_timer_test_${name} PRIVATE ${CMAKE_SOURCE_DIR})
  target_compile_options(xmega_timer_test_${name} PRIVATE ${CHECK_WARNINGS}
                                                       ${CHECK_INSTRUMENT})
  target_link_libraries(xmega_timer_test_${name} PRIVATE xmega_timer_${name}
                                                      GTest::gtest_main)
  # Each test in a process of its own, as ctest runs them: Timer is a singleton that init()
  # takes once.
  gtest_discover_tests(xmega_timer_test_${name} TEST_PREFIX ${name}/)
endfunction()

add_variant(default)
# TCC4, which the core's tone() and analogWrite() use, switched on: its four channels.
add_variant(tcc4 DEFINES XMEGATIMER_USE_TCC4=1)

add_compile_fail_tests(DIRECTORY ${CMAKE_SOURCE_DIR}/test/compile_fail STANDARDS ${check_standards}
                       INCLUDES ${CMAKE_SOURCE_DIR}/src ${CMAKE_SOURCE_DIR}/test/mock
                                ${utl_dir}/src)
add_compile_warn_tests(DIRECTORY ${CMAKE_SOURCE_DIR}/test/compile_warn STANDARDS ${check_standards}
                       INCLUDES ${CMAKE_SOURCE_DIR}/src ${CMAKE_SOURCE_DIR}/test/mock
                                ${utl_dir}/src)
