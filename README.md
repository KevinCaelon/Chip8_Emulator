<div style="display: flex; justify-content: center"><h1>Chip 8 Emulator</h1></div>

---

## Description
A simple implementation of chip 8 emulator written in C++ using SDL 3.0 for managing and rendering windows. [CHIP-8](https://en.wikipedia.org/wiki/CHIP-8) is an interpreted programming language, developed by Joseph Weisbecker. It was initially used on the COSMAC VIP and Telmac 1800 8-bit microcomputers in the mid-1970s

It implements 34 out of 35 opcode inside CHIP-8 except for opcode 0NNN.

---

![tetris_gameplay](assets/Tetris.gif)
![astro_dodge_gameplay](assets/AstroDodge.gif)

---

## Install dependencies
Install pybind11 and SDL3 in fedora
```bash
sudo dnf install pybind11-devel SDL3-devel
```
Or install pybind 11 and SDL3 according to your os

Python dependencies
```bash
uv sync
```

## Run program

Create a new directory name debug and change into it
```bash
cmake -B build
cd build
```

Build the executable using make
```bash
make
```

Running emulator from the same directory

```bash
./Chip8_Emulator <path to the ch8 rom>
```

---

## File structure
```
.
├── main.cpp        entry point for emulator
├── roms            place your roms here
├── python_api      python api for emulator
└── source          store cpp headers
    └── intern      class source files (.cpp)

```

---

## Test

Running python test
```bash
pytest test/python/test_main.py
```

Running cpp test
Creating new directory for test build files and change your current working dir to that 
```bash
cd test/cpp
cmake -B test_build
cd test_build
```
Build and run the test files
```bash
make
./chip8_tests
```

---
This repo doesn't contain any Chip8 rom but can be downloaded from [Chip8Archive](https://github.com/JohnEarnest/chip8Archive/tree/master/roms) or [this](https://johnearnest.github.io/chip8Archive/).