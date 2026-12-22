<div style="display: flex; justify-content: center"><h1>Chip 8 Emulator</h1></div>

## Description
A simple implementation of chip 8 emulator written in C++ using SDL 3.0 for managing and rendering windows. [CHIP-8](https://en.wikipedia.org/wiki/CHIP-8) is an interpreted programming language, developed by Joseph Weisbecker. It was initially used on the COSMAC VIP and Telmac 1800 8-bit microcomputers in the mid-1970s

It implements 34 out of 35 opcode inside CHIP-8 except for opcode 0NNN.


## Run program

Create a new directory name debug and change into it
```bash
mkdir debug
cd debug
```

Build the executable using make
```bash
cmake ..
make
```

Running the emulator the the same directory

```bash
Chip8_Emulator <path to the ch8 rom>
```

### File structure
```
.
├── main.cpp (entry point)
├── README.md
└── source 
    ├─── (class header files)
    └── intern 
        └── ( class source files)

```
