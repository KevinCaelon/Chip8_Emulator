cmake_minimum_required(VERSION 4.3)
project(chip8_tests LANGUAGES CXX)
enable_testing()

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(GTest REQUIRED)
find_package(SDL3 REQUIRED CONFIG COMPONENTS SDL3-shared)

set(Emulator_Dir "${CMAKE_CURRENT_SOURCE_DIR}/../..")

set(Emulator_Source
    ${Emulator_Dir}/source/intern/emulator.cpp
    ${Emulator_Dir}/source/intern/display.cpp
        test_load_rom.cpp
)

add_executable(
chip8_tests
        test_cpu.cpp
        test_cycles.cpp
        test_timers.cpp
        test_display.cpp
        test_load_rom.cpp

        ${Emulator_Source}
)

target_include_directories(chip8_tests PRIVATE "${Emulator_Dir}/source")

target_link_libraries(chip8_tests PRIVATE GTest::gtest_main SDL3::SDL3)

include(GoogleTest)
gtest_discover_tests(chip8_tests)

target_compile_definitions(
        chip8_tests PRIVATE
        ROM_METADATA_DIR="${Emulator_Dir}/python_api"
)