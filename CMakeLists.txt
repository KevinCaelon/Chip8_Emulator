cmake_minimum_required(VERSION 4.3)
project(Chip8_Emulator LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)

find_package(SDL3 REQUIRED CONFIG COMPONENTS SDL3-shared)
find_package(Python3 REQUIRED COMPONENTS Interpreter Development)
find_package(pybind11 CONFIG REQUIRED)

add_executable(
        Chip8_Emulator
        main.cpp
        source/intern/display.cpp
        source/display.h
        source/intern/emulator.cpp
        source/emulator.h
        source/intern/audio.cpp
        source/audio.h
        source/intern/rom.cpp
        source/rom.h
        source/error.h
)

target_link_libraries(Chip8_Emulator PRIVATE SDL3::SDL3 pybind11::embed Python3::Python)

target_compile_definitions(
        Chip8_Emulator PRIVATE
        ROM_METADATA_DIR="${CMAKE_CURRENT_SOURCE_DIR}/python_api"
)