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
    emulator->stack[2] = 0xF00Fu;

    emulator->OP_00EE();

    EXPECT_EQ(emulator->stack_pointer, 2);
    EXPECT_EQ(emulator->pc, 0xF00Fu);
}


TEST_F(EmulatorTest, OP_1NNNTest)
{
    emulator->opcode = 0x1444u;

    emulator->OP_1NNN();

    EXPECT_EQ(emulator->pc, 0x0444u);
}


TEST_F(EmulatorTest, OP_2NNNTest)
{
    emulator->opcode = 0x2444u;
    emulator->pc = 0xFFFFu;

    emulator->OP_2NNN();

    EXPECT_EQ(emulator->pc, 0x0444u);
    EXPECT_EQ(emulator->stack_pointer, 1);
    EXPECT_EQ(emulator->stack[emulator->stack_pointer - 1], 0xFFFFu);
}


TEST_F(EmulatorTest, OP_3XNNTestWhenRegisterEqualConstant)
{

    emulator->pc = 0x0300u;
    emulator->memory[0x300u] = 0x31u;
    emulator->memory[0x300u + 1] = 0x2Au;
    emulator->registers[1] = 0x2Au;

    emulator->Cycle();

    EXPECT_EQ(emulator->pc, 0x0304u);
}


TEST_F(EmulatorTest, OP_3XNNTestWhenRegisterDoesNotEqualConstant)
{
    emulator->pc = 0x0300u;
    emulator->memory[0x300u] = 0x31u;
    emulator->memory[0x300u + 1] = 0x2Au;
    emulator->registers[1] = 0x2Bu;

    emulator->Cycle();

    EXPECT_EQ(emulator->pc, 0x0302u);
}


TEST_F(EmulatorTest, OP_4XNNTestWhenRegisterDoesNotEqualConstant)
{
    emulator->pc = 0x0300u;
    emulator->memory[0x300u] = 0x41u;
    emulator->memory[0x300u + 1] = 0x2Au;
    emulator->registers[1] = 0x2Bu;

    emulator->Cycle();

    EXPECT_EQ(emulator->pc, 0x0304u);
}


TEST_F(EmulatorTest, OP_4XNNTestWhenRegisterEqualConstant)
{
    emulator->pc = 0x0300u;
    emulator->memory[0x300u] = 0x41u;
    emulator->memory[0x300u + 1] = 0x2Au;
    emulator->registers[1] = 0x2Au;

    emulator->Cycle();

    EXPECT_EQ(emulator->pc, 0x0302u);
}


TEST_F(EmulatorTest, OP_5XY0Test)
{
    emulator->pc = 0x0300u;

    // Test if both register 1 and 2 have value
    emulator->registers[0x1u] = 0x01u;
    emulator->registers[0x2u] = 0x01u;
    emulator->memory[0x300u] = 0x51u;
    emulator->memory[0x300u + 1] = 0x20u;

    emulator->Cycle();
    EXPECT_EQ(emulator->pc, 0x304u);

    // Test if register 1 and 2 have different value
    emulator->registers[0x3u] = 0x30u;
    emulator->memory[0x304u] = 0x51u;
    emulator->memory[0x304u + 1] = 0x30u;

    emulator->Cycle();
    EXPECT_EQ(emulator->pc, 0x306u);
}


TEST_F(EmulatorTest, OP_6XNNTest)
{
    emulator->opcode = 0x62FFu;

    emulator->OP_6XNN();

    const uint8_t register_index = (emulator->opcode & 0x0F00u) >> 8u;
    EXPECT_EQ(emulator->registers[register_index], 0xFFu);
}


TEST_F(EmulatorTest, OP_7XNNTest)
{
    emulator->opcode = 0x73FFu;
    emulator->registers[0x3u] = 0x0Fu;

    emulator->OP_7XNN();
    EXPECT_EQ(emulator->registers[0x3u], 0x0Eu);
}


TEST_F(EmulatorTest, OP_8XY0Test)
{
    emulator->opcode = 0x83A0u;
    emulator->registers[0xAu] = 0x0Fu;

    emulator->OP_8XY0();
    EXPECT_EQ(emulator->registers[0x3u], 0x0Fu);
}


TEST_F(EmulatorTest, OP_8XY1Test)
{
    emulator->opcode = 0x83A1u;
    emulator->registers[0x3u] = 0xF0u;
    emulator->registers[0xAu] = 0x0Fu;

    emulator->OP_8XY1();
    EXPECT_EQ(emulator->registers[0x3u], 0xFFu);
}


TEST_F(EmulatorTest, OP_8XY2Test)
{
    emulator->opcode = 0x83A2u;
    emulator->registers[0x3u] = 0xF0u;
    emulator->registers[0xAu] = 0x0Fu;

    emulator->OP_8XY2();
    EXPECT_EQ(emulator->registers[0x3u], 0x00u);
}


TEST_F(EmulatorTest, OP_8X3Test)
{
    emulator->opcode = 0x83A3u;
    emulator->registers[0x3u] = 0xFFu;
    emulator->registers[0xAu] = 0x00u;

    emulator->OP_8XY3();
    EXPECT_EQ(emulator->registers[0x3u], 0xFFu);
}


TEST_F(EmulatorTest, OP_8X4TestWhenOverFlow)
{
    emulator->opcode = 0x83A4u;
    emulator->registers[0x3u] = 0xFFu;
    emulator->registers[0xAu] = 0x0Fu;

    emulator->OP_8XY4();
    EXPECT_EQ(emulator->registers[0x3u], 0x0Eu);
    EXPECT_EQ(emulator->registers[0xFu], 0x01u);
}


TEST_F(EmulatorTest, OP_8X4TestWhenNoOverFlow)
{
    emulator->opcode = 0x83A4u;
    emulator->registers[0x3u] = 0x0Fu;
    emulator->registers[0xAu] = 0x0Fu;

    emulator->OP_8XY4();
    EXPECT_EQ(emulator->registers[0x3u], 0x1Eu);
    EXPECT_EQ(emulator->registers[0xFu], 0x00u);
}


TEST_F(EmulatorTest, OP_8XY5TestWhenUnderFlow)
{
    emulator->opcode = 0x83A5u;
    emulator->registers[0x3u] = 0x01u;
    emulator->registers[0xAu] = 0x02u;

    emulator->OP_8XY5();
    EXPECT_EQ(emulator->registers[0x3u], 0xFFu);
    EXPECT_EQ(emulator->registers[0xFu], 0x00u);
}


TEST_F(EmulatorTest, OP_8XY5TestWhenNoUnderFlow)
{
    emulator->opcode = 0x83A5u;
    emulator->registers[0x3u] = 0x0Au;
    emulator->registers[0xAu] = 0x02u;

    emulator->OP_8XY5();
    EXPECT_EQ(emulator->registers[0x3u], 0x08u);
    EXPECT_EQ(emulator->registers[0xFu], 0x01u);
}


TEST_F(EmulatorTest, OP_8XY6Test)
{
    emulator->opcode = 0x83A6u;
    emulator->registers[0x3u] = 0xFFu;

    emulator->OP_8XY6();
    EXPECT_EQ(emulator->registers[0x3u], 0x7Fu);
    EXPECT_EQ(emulator->registers[0xFu], 0x01u);
}


TEST_F(EmulatorTest, OP_8XY7TestWhenUnderflow)
{
    emulator->opcode = 0x83A7u;
    emulator->registers[0x3u] = 0x0Fu;
    emulator->registers[0xAu] = 0x0Eu;

    emulator->OP_8XY7();
    EXPECT_EQ(emulator->registers[0x3u], 0xFFu);
    EXPECT_EQ(emulator->registers[0xFu], 0x00u);
}


TEST_F(EmulatorTest, OP_8XY7TestWhenNoUnderflow)
{
    emulator->opcode = 0x83A7u;
    emulator->registers[0x3u] = 0x01u;
    emulator->registers[0xAu] = 0x0Fu;

    emulator->OP_8XY7();
    EXPECT_EQ(emulator->registers[0x3u], 0x0Eu);
    EXPECT_EQ(emulator->registers[0xFu], 0x01u);
}


TEST_F(EmulatorTest, OP_8XYETest)
{
    emulator->opcode = 0x83A6u;
    emulator->registers[0x3u] = 0xFFu;

    emulator->OP_8XYE();
    EXPECT_EQ(emulator->registers[0x3u], 0xFEu);
    EXPECT_EQ(emulator->registers[0xFu], 0x01u);
}


TEST_F(EmulatorTest, OP_9XY0TestWhenRegistersAreNotEqual)
{
    emulator->pc = 0x0300u;
    emulator->memory[0x300u] = 0x91u;
    emulator->memory[0x300u + 1] = 0x20u;
    emulator->registers[1] = 0x2Bu;
    emulator->registers[2] = 0x2Cu;

    emulator->Cycle();

    EXPECT_EQ(emulator->pc, 0x0304u);
}


TEST_F(EmulatorTest, OP_9XY0TestWhenRegistersAreEqual)
{
    emulator->pc = 0x0300u;
    emulator->memory[0x300u] = 0x91u;
    emulator->memory[0x300u + 1] = 0x20u;
    emulator->registers[1] = 0x2Bu;
    emulator->registers[2] = 0x2Bu;

    emulator->Cycle();

    EXPECT_EQ(emulator->pc, 0x0302u);
}


TEST_F(EmulatorTest, OP_ANNNTest)
{
    emulator->opcode = 0xA9A7u;

    emulator->OP_ANNN();
    EXPECT_EQ(emulator->index, 0x9A7u);
}


TEST_F(EmulatorTest, OP_BNNNTest)
{
    emulator->opcode = 0xB0FFu;
    emulator->registers[0x0u] = 0x0Fu;

    emulator->OP_BNNN();
    EXPECT_EQ(emulator->pc, 0x10Eu);
}


TEST_F(EmulatorTest, OP_CXNNTest)
{
    emulator->opcode = 0xCA67u;

    emulator->OP_CXNN();

    EXPECT_GE(emulator->registers[0xAu], 0x0u);
    EXPECT_LE(emulator->registers[0xAu], 0xFFu);
}




int main(int argc, char **argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}