#include <gtest/gtest.h>

#include "../../source/emulator.h"

namespace
{
    void WriteOpcode(Chip8& emulator, uint16_t address, uint16_t opcode)
    {
        emulator.memory[address] = static_cast<uint8_t>(opcode >> 8u);
        emulator.memory[address + 1] = static_cast<uint8_t>(opcode & 0xFFu);
    }
}

TEST(EmulatorCycleTest, ExecutesInstructionsAndSkipsNextInstruction)
{
    Chip8 emulator;

    WriteOpcode(emulator, 0x0200, 0x6105); // V1 = 0x05
    WriteOpcode(emulator, 0x0202, 0x7103); // V1 += 0x03
    WriteOpcode(emulator, 0x0204, 0x3108); // Skip next instruction if V1 == 0x08
    WriteOpcode(emulator, 0x0206, 0x6201); // Must be skipped
    WriteOpcode(emulator, 0x0208, 0x6307); // V3 = 0x07
    WriteOpcode(emulator, 0x020A, 0x1430); // Jump to 0x430

    emulator.Cycle();
    EXPECT_EQ(emulator.registers[1], 0x05);
    EXPECT_EQ(emulator.pc, 0x0202);

    emulator.Cycle();
    EXPECT_EQ(emulator.registers[1], 0x08);
    EXPECT_EQ(emulator.pc, 0x0204);

    emulator.Cycle();
    EXPECT_EQ(emulator.pc, 0x0208);

    emulator.Cycle();
    EXPECT_EQ(emulator.registers[2], 0);
    EXPECT_EQ(emulator.registers[3], 0x07);
    EXPECT_EQ(emulator.pc, 0x020A);

    emulator.Cycle();
    EXPECT_EQ(emulator.pc, 0x0430);
}
