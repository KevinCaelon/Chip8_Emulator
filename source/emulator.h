#ifndef CHIP8_EMULATOR_EMULATOR_H
#define CHIP8_EMULATOR_EMULATOR_H

#pragma once
#include <cstdint>
#include <random>
#include <string>
#include <sstream>

#include "error.h"
#include "rom.h"

using emu_err = Error::Emulator_Error;

class Chip8
{

private:
	using OpcodeHandler = void (Chip8::*)();
	OpcodeHandler table[0xF + 1]{};
	OpcodeHandler table0[0xE + 1]{};
	OpcodeHandler table8[0xE + 1]{};
	OpcodeHandler tableE[0xE + 1]{};
	OpcodeHandler tableF[0x65 + 1]{};
	void Table0();
	void Table8();
	void TableE();
	void TableF();
	void OP_NULL();

public:
    uint8_t registers[16]{};
    uint8_t memory[4096]{};
    uint16_t index;
    uint16_t pc{};
    uint16_t stack[16]{};
    uint8_t stack_pointer;
    uint8_t delayTimer;
    uint8_t soundTimer;
    uint8_t keypad[16]{};
    bool video[32][64]{};
    uint16_t opcode{};

	std::string quirks_id[6] = {"shift", "memoryLeaveIUnchanged", "wrap", "jump", "vblank", "logic"};
	bool vblankAvailable = true;
	std::chrono::duration<float, std::chrono::microseconds::period> vblankSleepfor{};
	RomMetaData::QUIRK quirks[6];

    static constexpr unsigned int FontSet_SIZE = 80;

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
    	index = 0;
    	stack_pointer = 0;
    	delayTimer = 0;
    	soundTimer = 0;

        // Initialize program counter
        pc = StartAddress;

        // Loading fonts
        for (int i = 0; i < FontSet_SIZE; ++i)
        {
            memory[FontStartAddress + i] = FontSet[i];
        }

        // Set up function pointer table
		table[0x0] = &Chip8::Table0;

    	for (int i = 1; i <= 0xE; ++i)
    	{
    		table0[i] = &Chip8::OP_NULL;
    		table8[i] = &Chip8::OP_NULL;
    		tableE[i] = &Chip8::OP_NULL;
    	}
    	table0[0x0] = &Chip8::OP_00E0;
    	table0[0xE] = &Chip8::OP_00EE;

		table[0x1] = &Chip8::OP_1NNN;
		table[0x2] = &Chip8::OP_2NNN;
		table[0x3] = &Chip8::OP_3XNN;
		table[0x4] = &Chip8::OP_4XNN;
		table[0x5] = &Chip8::OP_5XY0;
		table[0x6] = &Chip8::OP_6XNN;
		table[0x7] = &Chip8::OP_7XNN;
		table[0x8] = &Chip8::Table8;

    	table8[0x0] = &Chip8::OP_8XY0;
    	table8[0x1] = &Chip8::OP_8XY1;
    	table8[0x2] = &Chip8::OP_8XY2;
    	table8[0x3] = &Chip8::OP_8XY3;
    	table8[0x4] = &Chip8::OP_8XY4;
    	table8[0x5] = &Chip8::OP_8XY5;
    	table8[0x6] = &Chip8::OP_8XY6;
    	table8[0x7] = &Chip8::OP_8XY7;
    	table8[0xE] = &Chip8::OP_8XYE;

		table[0x9] = &Chip8::OP_9XY0;
		table[0xA] = &Chip8::OP_ANNN;
		table[0xB] = &Chip8::OP_BNNN;
		table[0xC] = &Chip8::OP_CXNN;
		table[0xD] = &Chip8::OP_DXYN;
		table[0xE] = &Chip8::TableE;

    	tableE[0x1] = &Chip8::OP_EXA1;
    	tableE[0xE] = &Chip8::OP_EX9E;

		table[0xF] = &Chip8::TableF;

    	for (size_t i = 0; i <= 0x65; i++)
    	{
    		tableF[i] = &Chip8::OP_NULL;
    	}

    	tableF[0x07] = &Chip8::OP_FX07;
    	tableF[0x0A] = &Chip8::OP_FX0A;
    	tableF[0x15] = &Chip8::OP_FX15;
    	tableF[0x18] = &Chip8::OP_FX18;
    	tableF[0x1E] = &Chip8::OP_FX1E;
    	tableF[0x29] = &Chip8::OP_FX29;
    	tableF[0x33] = &Chip8::OP_FX33;
    	tableF[0x55] = &Chip8::OP_FX55;
    	tableF[0x65] = &Chip8::OP_FX65;
    }

    emu_err LoadRom(const std::string& filepath);

    uint8_t RandomNumberGenerator();
    void OP_00E0();
    void OP_00EE();
    void OP_1NNN();
    void OP_2NNN();
    void OP_3XNN();
    void OP_4XNN();
    void OP_5XY0();
    void OP_6XNN();
    void OP_7XNN();
    void OP_8XY0();
    void OP_8XY1();
    void OP_8XY2();
    void OP_8XY3();
    void OP_8XY4();
    void OP_8XY5();
    void OP_8XY6();
    void OP_8XY7();
    void OP_8XYE();
    void OP_9XY0();
    void OP_ANNN();
    void OP_BNNN();
    void OP_CXNN();
    void OP_DXYN();
    void OP_EX9E();
    void OP_EXA1();
    void OP_FX07();
    void OP_FX0A();
    void OP_FX15();
    void OP_FX18();
    void OP_FX1E();
    void OP_FX29();
    void OP_FX33();
    void OP_FX55();
    void OP_FX65();
    void Cycle();
    void TimeCycle();
};


#endif //CHIP8_EMULATOR_EMULATOR_H
