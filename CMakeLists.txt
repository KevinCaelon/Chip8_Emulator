cmake_minimum_required(VERSION 4.3)
project(Chip8_Emulator)

set(CMAKE_CXX_STANDARD 23)

find_package(SDL3 REQUIRED CONFIG COMPONENTS SDL3-shared)

add_executable(
        Chip8_Emulator main.cpp
        source/intern/window.cpp
        source/window.h
        source/intern/emulator.cpp
        source/emulator.h
        source/intern/audio.cpp
        source/audio.h

)


target_link_libraries(Chip8_Emulator PRIVATE SDL3::SDL3)