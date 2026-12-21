cmake_minimum_required(VERSION 4.0)
project(lab3_translator)

set(CMAKE_CXX_STANDARD 17)

include_directories(${CMAKE_SOURCE_DIR})
include_directories(gtest)
include_directories(includes)

find_package(Threads REQUIRED)

# Программа-транслятор
add_executable(translator
        samples/sample_translator.cpp
        includes/tstack.h
        includes/token.h
        includes/translator.h)

# Тесты
add_executable(run_tests
        gtest/gtest-all.cc
        gtest/gtest.h
        tests/test_main.cpp
        includes/tstack.h
        includes/token.h
        includes/translator.h
        tests/test_translator.cpp
        tests/test_stack.cpp)
target_link_libraries(run_tests Threads::Threads)