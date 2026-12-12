//
// Created by kevin on 12/10/26.

#include "../emulator.h"

#include <cstring>
#include <filesystem>
#include <fstream>
#include <iostream>

/**
 * Open the binary rom file and loads it into the memory.
 * @param filepath path of the file.
 * @return status of the operation.
 */
bool Chip8::LoadRom(const std::string& filepath)
{

    std::ifstream file(filepath, std::ios::binary | std::ios::ate);

    if (!file)
    {
        std::cout << "Failed to open file: " << filepath << std::endl;
        return false;
    }

    if (file.is_open())
    {
        const auto size = std::filesystem::file_size(filepath);
        const auto buffer = new char[size];

        // Start at the beginning of the file and stores data inside buffer
        file.seekg(0, std::ios::beg);
        file.read(buffer, static_cast<long>(size));
        file.close();

        for (int i = 0; i < size; ++i)
        {
            this->memory[this->StartAddress + i] = buffer[i];
        }

        delete[] buffer;
        std::cout << "Loaded file: " << filepath << std::endl;
        return true;
    }

    std::cout << "Could not open file: " << filepath << std::endl; // redundant
    return false;
}


/**
 * Clears the screen
 */
void Chip8::OP_00E0()
{
    memset(this->video, 0, sizeof(this->video));
}


/**
 * Returns from a subroutine.
 */
void Chip8::OP_00EE()
{
    // TODO
}


/**
 * Jumps to address NNN.
 */
void Chip8::OP_1NNN()
{
    //get the address NNN from opcode 1NNN
    const uint16_t address = ( opcode & 0x0FFFu ) >> 8u;

    pc = address;
}


/**
 * Calls subroutine at NNN
 */
void Chip8::OP_2NNN()
{
    // TODO
}


/**
 * Skips the next instruction if VX equals NN (usually the next instruction is a jump to skip a code block).
 */
void Chip8::OP_3XNN()
{
    const uint8_t register_address = ( opcode & 0x0F00u ) >> 8u;
    const uint8_t constant = opcode & 0x00FFu;

    if (registers[register_address] == constant)
    {
        pc += 2;
    }
}


/**
 * Skips the next instruction if VX does not equal NN (usually the next instruction is a jump to skip a code block).
 */
void Chip8::OP_4XNN()
{
    const uint8_t register_address = ( opcode & 0x0F00u ) >> 8u;
    const uint8_t constant = opcode & 0x00FFu;

    if (registers[register_address] != constant)
    {
        // increasing program counter to skip next instruction
        pc += 2;
    }
}


/**
 * Skips the next instruction if VX equals VY (usually the next instruction is a jump to skip a code block).
 */
void Chip8::OP_5XY0()
{
    const uint8_t first_register = ( opcode & 0x0F00u ) >> 8u;
    const uint8_t second_register = ( opcode & 0x00F0u ) >> 4u;

    if (registers[first_register] == registers[second_register])
    {
        pc += 2;
    }
}


/**
 * Sets VX to NN.
 */
void Chip8::OP_6XNN()
{
    const uint8_t register_address = ( opcode & 0x0F00u ) >> 8u;
    const uint8_t constant = opcode & 0x00FFu;

    registers[register_address] = constant;
}


/**
 * Adds NN to VX (carry flag is not changed).
 */
void Chip8::OP_7XNN()
{
    const uint8_t register_address = ( opcode & 0x0F00u ) >> 8u;
    const uint8_t constant = opcode & 0x00FFu;

    registers[register_address] += constant;
}


/**
 * Sets VX to the value of VY.
 */
void Chip8::OP_8XY0()
{
    const uint8_t first_register = ( opcode & 0x0F00u ) >> 8u;
    const uint8_t second_register = ( opcode & 0x00F0u ) >> 4u;

    registers[first_register] = registers[second_register];
}


/**
 * Sets VX to VX or VY. (bitwise OR operation).
 */
void Chip8::OP_8XY1()
{
    const uint8_t first_register = ( opcode & 0x0F00u ) >> 4u;
    const uint8_t second_register = ( opcode & 0x00F0u ) >> 4u;

    registers[first_register] |= registers[second_register];
}


/**
 * Sets VX to VX and VY. (bitwise AND operation).
 */
void Chip8::OP_8XY2()
{
    const uint8_t first_register = ( opcode & 0x0F00u ) >> 8u;
    const uint8_t second_register = ( opcode & 0x00F0u ) >> 4u;

    registers[first_register] &= registers[second_register];
}


/**
 * Sets VX to VX xor VY.
 */
void Chip8::OP_8XY3()
{
    const uint8_t first_register = ( opcode & 0x0F00u ) >> 8u;
    const uint8_t second_register = ( opcode & 0x00F0u ) >> 4u;

    registers[first_register] ^= registers[second_register];
}


/**
 * Adds VY to VX. VF is set to 1 when there's an overflow, and to 0 when there is not.
 */
void Chip8::OP_8XY4()
{
    const uint8_t first_register = ( opcode & 0x0F00u ) >> 8u;
    const uint8_t second_register = ( opcode & 0x00F0u ) >> 4u;

    const uint16_t sum = registers[first_register] + registers[second_register];

    registers[0xF] = 0xFF > sum ? 1 : 0;

    registers[first_register] = sum & 0xFFu;
}


/**
 * VY is subtracted from VX. VF is set to 0 when there's an underflow, and 1 when there is not. (i.e. VF set to 1 if VX >= VY and 0 if not).
 */
void Chip8::OP_8XY5()
{
    const uint8_t first_register = ( opcode & 0x0F00u ) >> 8u;
    const uint8_t second_register = ( opcode & 0x00F0u ) >> 4u;

    if (registers[first_register] > registers[second_register])
    {
        registers[0xFF] = 1;
        registers[first_register] = 0x00u;
    }
    else
    {
        registers[0xFF] = 0;
        registers[first_register] -= registers[second_register];
    }
}