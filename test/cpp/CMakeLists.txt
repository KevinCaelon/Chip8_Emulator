cmake_minimum_required(VERSION 4.3)
project(chip8_tests LANGUAGES CXX)
enable_testing()
find_package(GTest REQUIRED)

add_executable(
        chip8_tests
        test_cpu.cpp
        test_cycles.cpp
        ../../source/intern/emulator.cpp
        ../../source/emulator.h
)

target_link_libraries(chip8_tests PRIVATE GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(chip8_tests)