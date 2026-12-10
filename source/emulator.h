//
// Created by kevin on 12/10/26.
//

#ifndef CHIP8_EMULATOR_EMULATOR_H
#define CHIP8_EMULATOR_EMULATOR_H

#pragma once
#include <cstdint>
#include <string>
#include <vector>

class Chip8
{

public:
    uint8_t registers[16]{};
    uint8_t memory[4096]{};
    uint16_t index{};
    uint16_t pc{};
    uint16_t stack[16]{};
    uint8_t stack_pointer{};
    uint8_t delayTimer{};
    uint8_t soundTimer{};
    uint8_t keypad[16]{};
    uint32_t video[64 * 32]{};
    uint16_t opcode{};

    static constexpr unsigned int FontSet_SIZE = 80;

    // struct fontset
    // {
    //     uint8_t font;
    // };
    //
    // std::vector<fontset> FontSet;
    uint8_t FontSet[FontSet_SIZE] =
    {
        0xF0, 0x90, 0x90, 0x90, 0xF0, // 0
        0x20, 0x60, 0x20, 0x20, 0x70, // 1
        0xF0, 0x10, 0xF0, 0x80, 0xF0, // 2
        0xF0, 0x10, 0xF0, 0x10, 0xF0, // 3
        0x90, 0x90, 0xF0, 0x10, 0x10, // 4
        0xF0, 0x80, 0xF0, 0x10, 0xF0, // 5
        0xF0, 0x80, 0xF0, 0x90, 0xF0, // 6
        0xF0, 0x10, 0x20, 0x40, 0x40, // 7
        0xF0, 0x90, 0xF0, 0x90, 0xF0, // 8
        0xF0, 0x90, 0xF0, 0x10, 0xF0, // 9
        0xF0, 0x90, 0xF0, 0x90, 0x90, // A
        0xE0, 0x90, 0xE0, 0x90, 0xE0, // B
        0xF0, 0x80, 0x80, 0x80, 0xF0, // C
        0xE0, 0x90, 0x90, 0x90, 0xE0, // D
        0xF0, 0x80, 0xF0, 0x80, 0xF0, // E
        0xF0, 0x80, 0xF0, 0x80, 0x80  // F
    };

    unsigned int FontStartAddress = 0x050;
    unsigned int StartAddress = 0x200;

    Chip8() {
        // Initialize program counter
        pc = StartAddress;

        // Loading fonts
        for (int i = 0; i < FontSet_SIZE; ++i)
        {
            memory[FontStartAddress + i] = FontSet[i];
        }
    }

    bool LoadRom(std::string filepath);
};


#endif //CHIP8_EMULATOR_EMULATOR_H
