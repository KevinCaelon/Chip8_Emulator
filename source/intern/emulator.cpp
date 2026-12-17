//
// Created by kevin on 12/10/26.

#include "../emulator.h"

#include <cstring>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <random>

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
 * Generate a random number between 0 - 255
 * @return uint8_t between 0 - 255
 */
uint8_t Chip8::RandomNumberGenerator()
{
    // Create a random device using OS/hardware
    std::random_device rnd;

    // Provide the seed
    std::mt19937 randgen(rnd());

    // Define the range
    std::uniform_int_distribution<uint8_t> dist(0, 255u);

    return dist(randgen);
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
    // decrement the pointer cause stack points to one address above the one that calls subroutine
    --stack_pointer;
    pc = stack[stack_pointer];
}


/**
 * Jumps to address NNN.
 */
void Chip8::OP_1NNN()
{
    //get the address NNN from opcode 1NNN
    const uint16_t address = opcode & 0x0FFFu;

    pc = address;
}


/**
 * Calls subroutine at NNN
 */
void Chip8::OP_2NNN()
{
    const uint16_t address = opcode & 0x0FFFu;

    // store the next pc in the stack and increment the stack pointer
    stack[stack_pointer] = pc;
    ++stack_pointer;
    pc = address;
}


/**
 * Skips the next instruction if VX equals NN (usually the next instruction is a jump to skip a code block).
 */
void Chip8::OP_3XNN()
{
    const uint8_t VX = ( opcode & 0x0F00u ) >> 8u;
    const uint8_t constant = opcode & 0x00FFu;

    if (registers[VX] == constant)
    {
        pc += 2;
    }
}


/**
 * Skips the next instruction if VX does not equal NN (usually the next instruction is a jump to skip a code block).
 */
void Chip8::OP_4XNN()
{
    const uint8_t VX = ( opcode & 0x0F00u ) >> 8u;
    const uint8_t constant = opcode & 0x00FFu;

    if (registers[VX] != constant)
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
    const uint8_t VX = ( opcode & 0x0F00u ) >> 8u;
    const uint8_t VY = ( opcode & 0x00F0u ) >> 4u;

    if (registers[VX] == registers[VY])
    {
        pc += 2;
    }
}


/**
 * Sets VX to NN.
 */
void Chip8::OP_6XNN()
{
    const uint8_t VX = ( opcode & 0x0F00u ) >> 8u;
    const uint8_t constant = opcode & 0x00FFu;

    registers[VX] = constant;
}


/**
 * Adds NN to VX (carry flag is not changed).
 */
void Chip8::OP_7XNN()
{
    const uint8_t VX = ( opcode & 0x0F00u ) >> 8u;
    const uint8_t constant = opcode & 0x00FFu;

    registers[VX] += constant;
}


/**
 * Sets VX to the value of VY.
 */
void Chip8::OP_8XY0()
{
    const uint8_t VX = ( opcode & 0x0F00u ) >> 8u;
    const uint8_t VY = ( opcode & 0x00F0u ) >> 4u;

    registers[VX] = registers[VY];
}


/**
 * Sets VX to VX or VY. (bitwise OR operation).
 */
void Chip8::OP_8XY1()
{
    const uint8_t VX = ( opcode & 0x0F00u ) >> 4u;
    const uint8_t VY = ( opcode & 0x00F0u ) >> 4u;

    registers[VX] |= registers[VY];
}


/**
 * Sets VX to VX and VY. (bitwise AND operation).
 */
void Chip8::OP_8XY2()
{
    const uint8_t VX = ( opcode & 0x0F00u ) >> 8u;
    const uint8_t VY = ( opcode & 0x00F0u ) >> 4u;

    registers[VX] &= registers[VY];
}


/**
 * Sets VX to VX xor VY.
 */
void Chip8::OP_8XY3()
{
    const uint8_t VX = ( opcode & 0x0F00u ) >> 8u;
    const uint8_t VY = ( opcode & 0x00F0u ) >> 4u;

    registers[VX] ^= registers[VY];
}


/**
 * Adds VY to VX. VF is set to 1 when there's an overflow, and to 0 when there is not.
 */
void Chip8::OP_8XY4()
{
    const uint8_t VX = ( opcode & 0x0F00u ) >> 8u;
    const uint8_t VY = ( opcode & 0x00F0u ) >> 4u;

    const uint16_t sum = registers[VX] + registers[VY];

    registers[0xF] = 0xFF < sum ? 1 : 0;

    registers[VX] = sum & 0xFFu;
}


/**
 * VY is subtracted from VX. VF is set to 0 when there's an underflow, and 1 when there is not. (i.e. VF set to 1 if VX >= VY and 0 if not).
 */
void Chip8::OP_8XY5()
{
    const uint8_t VX = ( opcode & 0x0F00u ) >> 8u;
    const uint8_t VY = ( opcode & 0x00F0u ) >> 4u;

    if (registers[VX] >= registers[VY])
    {
        registers[0xF] = 1;
    }
    else
    {
        // underflow
        registers[0xF] = 0;
    }

    registers[VX] -= registers[VY];
}


/**
 * Shifts VX to the right by 1, then stores the least significant bit of VX prior to the shift into VF.
 */
void Chip8::OP_8XY6()
{
    const uint8_t VX = ( opcode & 0x0F00u ) >> 8u;

    registers[0xF] = registers[VX] & 0x01u;
    registers[VX] >>= 1;
}


/**
 * Sets VX to VY minus VX. VF is set to 0 when there's an underflow, and 1 when there is not. (i.e. VF set to 1 if VY >= VX).
 */
void Chip8::OP_8XY7()
{
    const uint8_t VX = ( opcode & 0x0F00u ) >> 8u;
    const uint8_t VY = ( opcode & 0x00F0u ) >> 4u;

    if (registers[VY] >= registers[VX])
    {
        registers[0xF] = 1;
    }
    else
    {
        // underflow
        registers[0xF] = 0;
    }

    registers[VX] = registers[VY] - registers[VX];

}

/**
 * Shifts VX to the left by 1, then sets VF to 1 if the most significant bit of VX prior to that shift was set, or to 0 if it was unset.
 */
void Chip8::OP_8XYE()
{
    const uint8_t VX = ( opcode & 0x0F00u ) >> 8u;

    registers[0xF] = ( registers[VX] & 0x80u ) >> 7u;

    registers[VX] <<= 1;
}


/**
 * Skips the next instruction if VX does not equal VY. (Usually the next instruction is a jump to skip a code block).
 */
void Chip8::OP_9XY0()
{
    const uint8_t VX = ( opcode & 0x0F00u ) >> 8u;
    const uint8_t VY = ( opcode & 0x00F0u ) >> 4u;

    if ( registers[VX] != registers[VY] )
    {
        pc += 2;
    }
}

/**
 * Sets I to the address NNN.
 */
void Chip8::OP_ANNN()
{
    const uint16_t address = opcode & 0x0FFFu;

    index = address;
}


/**
 * Jumps to the address NNN plus V0.
 */
void Chip8::OP_BNNN()
{
    const uint16_t address = opcode & 0x0FFFu;

    pc = address + registers[0x0];
}


/**
 * Sets VX to the result of a bitwise and operation on a random number (Typically: 0 to 255) and NN.
 */
void Chip8::OP_CXNN()
{
    const uint8_t VX = ( opcode & 0x0F00u ) >> 8u;
    const uint8_t constant = opcode & 0x00FFu;

    registers[VX] = RandomNumberGenerator() & constant;
}

/**
 * Draws a sprite at coordinate (VX, VY) that has a width of 8 pixels and a height of N pixels.
 * Each row of 8 pixels is read as bit-coded starting from memory location I;
 * I value does not change after the execution of this instruction.
 * As described above, VF is set to 1 if any screen pixels are flipped from set to unset when the sprite is drawn, and to 0 if that does not happen.
 */
void Chip8::OP_DXYN()
{
    const uint8_t VX = ( opcode & 0x0F00u ) >> 8u;
    const uint8_t VY = ( opcode & 0x00F0u ) >> 4u;
    const uint8_t height = opcode & 0x000Fu;
    bool unset = false;

    const uint8_t x = registers[VX] % 64;
    const uint8_t y = registers[VY] % 32;

    for (int row = 0; row < height; ++row)
    {
        if ( ( y + row ) > 31) break;

        uint8_t sprite_array = memory[index + row];
        for (int col = 0; col < 8; ++col)
        {
            if ( ( x + col ) > 63) break;

            // this output as 8bit but I want 1 bit per video index
            unset = video[y + row][x + col] == 1;

            video[y + row][x + col] = ( sprite_array >> ( 7 - col ) & 0x01u ) ^ video[y + row][x + col];
        }
    }

    registers[0xF] = unset ? 1 : 0;
}


/**
 * Skips the next instruction if the key stored in VX(only consider the lowest nibble) is pressed (usually the next instruction is a jump to skip a code block).
 */
void Chip8::OP_EX9E()
{
    const uint8_t VX = ( opcode & 0x0F00u ) >> 8u;

    if (key == keypad[registers[VX]])
    {
        pc += 2;
    }
}


/**
 * Skips the next instruction if the key stored in VX(only consider the lowest nibble) is not pressed (usually the next instruction is a jump to skip a code block).
 */
void Chip8::OP_EXA1()
{
    const uint8_t VX = ( opcode & 0x0F00u ) >> 8u;

    if (key != keypad[registers[VX]])
    {
        pc += 2;
    }
}


/**
 * Sets VX to the value of the delay timer.
 */
void Chip8::OP_FX07()
{
    const uint8_t VX = ( opcode & 0x0F00u ) >> 8u;

    registers[VX] = delayTimer;
}


/**
 * A key press is awaited, and then stored in VX (blocking operation, all instruction halted until next key event, delay and sound timers should continue processing).
 */
void Chip8::OP_FX0A()
{
    const uint8_t VX = ( opcode & 0x0F00u ) >> 8u;

    if (key)
    {
        for (int i = 0; i < 16; ++i)
        {
            if (key == keypad[i])
            {
                registers[VX] = i;
            }
        }
    }
    else
    {
        pc -= 2;
    }

    // if (keypad[0])
    // {
    //     registers[VX] = 0;
    // }
    // else if (keypad[1])
    // {
    //     registers[VX] = 1;
    // }
    // else if (keypad[2])
    // {
    //     registers[VX] = 2;
    // }
    // else if (keypad[3])
    // {
    //     registers[VX] = 3;
    // }
    // else if (keypad[4])
    // {
    //     registers[VX] = 4;
    // }
    // else if (keypad[5])
    // {
    //     registers[VX] = 5;
    // }
    // else if (keypad[6])
    // {
    //     registers[VX] = 6;
    // }
    // else if (keypad[7])
    // {
    //     registers[VX] = 7;
    // }
    // else if (keypad[8])
    // {
    //     registers[VX] = 8;
    // }
    // else if (keypad[9])
    // {
    //     registers[VX] = 9;
    // }
    // else if (keypad[10])
    // {
    //     registers[VX] = 10;
    // }
    // else if (keypad[11])
    // {
    //     registers[VX] = 11;
    // }
    // else if (keypad[12])
    // {
    //     registers[VX] = 12;
    // }
    // else if (keypad[13])
    // {
    //     registers[VX] = 13;
    // }
    // else if (keypad[14])
    // {
    //     registers[VX] = 14;
    // }
    // else if (keypad[15])
    // {
    //     registers[VX] = 15;
    // }
    // else
    // {
    //     pc -= 2;
    // }


}


/**
 * Sets the delay timer to VX.
 */
void Chip8::OP_FX15()
{
    const uint8_t VX = ( opcode & 0x0F00u ) >> 8u;

    delayTimer = registers[VX];
}


/**
 * Sets the sound timer to VX.
 */
void Chip8::OP_FX18()
{
    const uint8_t VX = ( opcode & 0x0F00u ) >> 8u;

    soundTimer = registers[VX];
}


/**
 * Adds VX to I. VF is not affected.
 */
void Chip8::OP_FX1E()
{
    const uint8_t VX = ( opcode & 0x0F00u ) >> 8u;

    index += registers[VX];
}


/**
 * Sets I to the location of the sprite for the character in VX (only consider the lowest nibble). Characters 0-F (in hexadecimal) are represented by a 4x5 font.
 */
void Chip8::OP_FX29()
{
    const uint8_t VX = ( opcode & 0x0F00u ) >> 8u;
    const uint8_t digit = registers[VX];

    index = FontStartAddress + ( digit * 5);
}


/**
 * Stores the binary-coded decimal representation of VX, with the hundreds digit in memory at location in I, the tens digit at location I+1, and the ones digit at location I+2.
 */
void Chip8::OP_FX33()
{
    const uint8_t VX = ( opcode & 0x0F00u ) >> 8u;
    uint8_t digit = registers[VX];

    memory[index + 2] = digit % 10;
    digit /= 10;
    memory[index + 1] = digit % 10;
    digit /= 10;
    memory[index] = digit;
}


/**
 * Stores from V0 to VX (including VX) in memory, starting at address I. The offset from I is increased by 1 for each value written, but I itself is left unmodified.
 */
void Chip8::OP_FX55()
{
    const uint8_t VX = ( opcode & 0x0F00u ) >> 8u;

    for (uint8_t i = 0; i <= VX; ++i)
    {
        memory[index + i] = registers[i];
    }
}


/**
 * Fills from V0 to VX (including VX) with values from memory, starting at address I. The offset from I is increased by 1 for each value read, but I itself is left unmodified.
 */
void Chip8::OP_FX65()
{
    const uint8_t VX = ( opcode & 0x0F00u ) >> 8u;

    for (uint8_t i = 0; i <= VX; ++i)
    {
        registers[i] = memory[index + i];
    }
}


void Chip8::Cycle()
{
    // decode the instruction
    opcode = ( memory[pc] << 8u ) | memory[pc + 1];

    // Incrementing the pc
    pc += 2;

    // Decode the instruction to know what to execute next
    (this->*(table[(opcode & 0xF000u) >> 12u]))();

}


/**
 * Decrement delay and sound timer @60 hertz
 */
void Chip8::TimeCycle()
{
    if (delayTimer > 0) --delayTimer;
    if (soundTimer > 0) --soundTimer;
}


void Chip8::Table0()
{
    ((this)->*(table0[opcode & 0x000Fu]))();
}


void Chip8::Table8()
{
    ((this)->*(table8[opcode & 0x000Fu]))();
}


void Chip8::TableE()
{
    ((this)->*(tableE[opcode & 0x000Fu]))();
}


void Chip8::TableF()
{
    ((this)->*(tableF[opcode & 0x00FFu]))();
}


void Chip8::OP_NULL() {}
