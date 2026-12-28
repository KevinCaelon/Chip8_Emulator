//
// Created by kevin on 12/27/26.
//

#include  <gtest/gtest.h>
#include "../../source/emulator.h"

namespace
{
    struct EmulatorTest: testing::Test
    {
        Chip8* emulator{};

        EmulatorTest()
        {
          emulator = new Chip8();
        }

        ~EmulatorTest() override
        {
          delete emulator;
        }
    };
}

TEST_F(EmulatorTest, RandomNumberGeneratorTest)
{
    const int result = emulator->RandomNumberGenerator();
    EXPECT_GE(result, 0);
    EXPECT_LE(result, 255);
}

TEST_F(EmulatorTest, OP_00E0Test)
{
    for (int row = 0; row < 32; row++)
    {
        for (int col = 0; col < 64; col++)
        {
            emulator->video[row][col] = true;
        }
    }

    emulator->OP_00E0();

    for (const auto & row : emulator->video)
    {
        for (bool cell : row)
        {
            EXPECT_EQ(cell, false);
        }
    }
}

TEST_F(EmulatorTest, OP_00EETest)
{
    emulator->stack_pointer = 3;
    emulator->stack[2] = 0xF00F;

    emulator->OP_00EE();

    EXPECT_EQ(emulator->stack_pointer, 2);
    EXPECT_EQ(emulator->pc, 0xF00F);
}


TEST_F(EmulatorTest, OP_1NNNTest)
{
    emulator->opcode = 0x1444;

    emulator->OP_1NNN();

    EXPECT_EQ(emulator->pc, 0x0444);
}


TEST_F(EmulatorTest, OP_2NNNTest)
{
    emulator->opcode = 0x2444;
    emulator->pc = 0xFFFF;

    emulator->OP_2NNN();

    EXPECT_EQ(emulator->pc, 0x0444);
    EXPECT_EQ(emulator->stack_pointer, 1);
    EXPECT_EQ(emulator->stack[emulator->stack_pointer - 1], 0xFFFF);
}


TEST_F(EmulatorTest, OP_3XNNTestWhenRegisterEqualConstant)
{

    emulator->pc = 0x0300;
    emulator->memory[0x300] = 0x31;
    emulator->memory[0x300 + 1] = 0x2A;
    emulator->registers[1] = 0x2A;

    emulator->Cycle();

    EXPECT_EQ(emulator->pc, 0x0304);
}


TEST_F(EmulatorTest, OP_3XNNTestWhenRegisterDoesNotEqualConstant)
{
    emulator->pc = 0x0300;
    emulator->memory[0x300] = 0x31;
    emulator->memory[0x300 + 1] = 0x2A;
    emulator->registers[1] = 0x2B;

    emulator->Cycle();

    EXPECT_EQ(emulator->pc, 0x0302);
}


TEST_F(EmulatorTest, OP_4XNNTestWhenRegisterDoesNotEqualConstant)
{
    emulator->pc = 0x0300;
    emulator->memory[0x300] = 0x41;
    emulator->memory[0x300 + 1] = 0x2A;
    emulator->registers[1] = 0x2B;

    emulator->Cycle();

    EXPECT_EQ(emulator->pc, 0x0304);
}


TEST_F(EmulatorTest, OP_4XNNTestWhenRegisterEqualConstant)
{
    emulator->pc = 0x0300;
    emulator->memory[0x300] = 0x41;
    emulator->memory[0x300 + 1] = 0x2A;
    emulator->registers[1] = 0x2A;

    emulator->Cycle();

    EXPECT_EQ(emulator->pc, 0x0302);
}


TEST_F(EmulatorTest, OP_5XY0Test)
{
    emulator->registers[1] = 0x01;
    emulator->registers[2] = 0x01;
    emulator->pc = 0x0300;
    emulator->memory[0x300] = 0x51;
    emulator->memory[0x300 + 1] = 0x20;

    emulator->Cycle();
    EXPECT_EQ(emulator->pc, 0x304);
}


int main(int argc, char **argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}