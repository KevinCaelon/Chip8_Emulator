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
    emulator->opcode = 0x83AEu;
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

    EXPECT_EQ(emulator->registers[0xAu] & ~0x67u, 0u);
}

TEST_F(EmulatorTest, OP_DXYNTestDrawsSpriteAndPreservesIndex)
{
    emulator->opcode = 0xD121u;
    emulator->registers[0x1u] = 10;
    emulator->registers[0x2u] = 5;
    emulator->index = 0x300u;
    emulator->memory[emulator->index] = 0xB0u;

    emulator->OP_DXYN();

    EXPECT_TRUE(emulator->video[5][10]);
    EXPECT_FALSE(emulator->video[5][11]);
    EXPECT_TRUE(emulator->video[5][12]);
    EXPECT_TRUE(emulator->video[5][13]);
    EXPECT_FALSE(emulator->video[5][14]);
    EXPECT_EQ(emulator->registers[0xFu], 0);
    EXPECT_EQ(emulator->index, 0x300u);
}

TEST_F(EmulatorTest, OP_DXYNTestSetsCollisionFlagWhenPixelIsCleared)
{
    emulator->opcode = 0xD121u;
    emulator->registers[0x1u] = 10;
    emulator->registers[0x2u] = 5;
    emulator->index = 0x300u;
    emulator->memory[emulator->index] = 0x80u;
    emulator->video[5][10] = true;

    emulator->OP_DXYN();

    EXPECT_FALSE(emulator->video[5][10]);
    EXPECT_EQ(emulator->registers[0xFu], 1);
}

TEST_F(EmulatorTest, OP_DXYNTestClipsSpriteAtScreenEdges)
{
    emulator->opcode = 0xD121u;
    emulator->registers[0x1u] = 63;
    emulator->registers[0x2u] = 31;
    emulator->index = 0x300u;
    emulator->memory[emulator->index] = 0xC0u;
    emulator->memory[emulator->index + 1] = 0x80u;

    emulator->OP_DXYN();

    EXPECT_TRUE(emulator->video[31][63]);
    EXPECT_EQ(emulator->registers[0xFu], 0);
    EXPECT_EQ(emulator->index, 0x300u);
}

TEST_F(EmulatorTest, OP_EX9ETestSkipsWhenKeyIsPressed)
{
    emulator->opcode = 0xE19Eu;
    emulator->registers[0x1u] = 0x1Au;
    emulator->keypad[0xAu] = 1;
    emulator->pc = 0x300u;

    emulator->OP_EX9E();

    EXPECT_EQ(emulator->pc, 0x302u);
}

TEST_F(EmulatorTest, OP_EX9ETestDoesNotSkipWhenKeyIsNotPressed)
{
    emulator->opcode = 0xE19Eu;
    emulator->registers[0x1u] = 0x0Au;
    emulator->pc = 0x300u;

    emulator->OP_EX9E();

    EXPECT_EQ(emulator->pc, 0x300u);
}

TEST_F(EmulatorTest, OP_EXA1TestSkipsWhenKeyIsNotPressed)
{
    emulator->opcode = 0xE1A1u;
    emulator->registers[0x1u] = 0x0Au;
    emulator->pc = 0x300u;

    emulator->OP_EXA1();

    EXPECT_EQ(emulator->pc, 0x302u);
}

TEST_F(EmulatorTest, OP_EXA1TestDoesNotSkipWhenKeyIsPressed)
{
    emulator->opcode = 0xE1A1u;
    emulator->registers[0x1u] = 0x0Au;
    emulator->keypad[0xAu] = 1;
    emulator->pc = 0x300u;

    emulator->OP_EXA1();

    EXPECT_EQ(emulator->pc, 0x300u);
}

TEST_F(EmulatorTest, OP_FX07TestCopiesDelayTimerToRegister)
{
    emulator->opcode = 0xF507u;
    emulator->delayTimer = 0x7Bu;

    emulator->OP_FX07();

    EXPECT_EQ(emulator->registers[0x5u], 0x7Bu);
}

TEST_F(EmulatorTest, OP_FX0ATestStoresPressedKeyAndRepeatsInstruction)
{
    emulator->opcode = 0xF50Au;
    emulator->keypad[0xAu] = 1;
    emulator->pc = 0x302u;

    emulator->OP_FX0A();

    EXPECT_EQ(emulator->registers[0x5u], 0x0Au);
    EXPECT_EQ(emulator->pc, 0x302u);
}

TEST_F(EmulatorTest, OP_FX0ATestRepeatsInstructionWhenNoKeyIsPressed)
{
    emulator->opcode = 0xF50Au;
    emulator->pc = 0x302u;

    emulator->OP_FX0A();

    EXPECT_EQ(emulator->pc, 0x300u);
}

TEST_F(EmulatorTest, OP_FX15TestCopiesRegisterToDelayTimer)
{
    emulator->opcode = 0xF515u;
    emulator->registers[0x5u] = 0x37u;

    emulator->OP_FX15();

    EXPECT_EQ(emulator->delayTimer, 0x37u);
}

TEST_F(EmulatorTest, OP_FX18TestCopiesRegisterToSoundTimer)
{
    emulator->opcode = 0xF518u;
    emulator->registers[0x5u] = 0x49u;

    emulator->OP_FX18();

    EXPECT_EQ(emulator->soundTimer, 0x49u);
}

TEST_F(EmulatorTest, OP_FX1ETestAddsRegisterToIndexWithoutChangingFlag)
{
    emulator->opcode = 0xF51Eu;
    emulator->index = 0x300u;
    emulator->registers[0x5u] = 0x24u;
    emulator->registers[0xFu] = 0xA5u;

    emulator->OP_FX1E();

    EXPECT_EQ(emulator->index, 0x324u);
    EXPECT_EQ(emulator->registers[0xFu], 0xA5u);
}

TEST_F(EmulatorTest, OP_FX29TestSelectsFontForLowNibble)
{
    emulator->opcode = 0xF529u;
    emulator->registers[0x5u] = 0x1Bu;

    emulator->OP_FX29();

    EXPECT_EQ(emulator->index, emulator->FontStartAddress + 0x0Bu * 5u);
}

TEST_F(EmulatorTest, OP_FX33TestStoresBinaryCodedDecimalDigits)
{
    emulator->opcode = 0xF533u;
    emulator->registers[0x5u] = 231;
    emulator->index = 0x300u;

    emulator->OP_FX33();

    EXPECT_EQ(emulator->memory[0x300u], 2);
    EXPECT_EQ(emulator->memory[0x301u], 3);
    EXPECT_EQ(emulator->memory[0x302u], 1);
    EXPECT_EQ(emulator->index, 0x300u);
}

TEST_F(EmulatorTest, OP_FX55TestStoresRegistersThroughXWithoutChangingIndex)
{
    emulator->opcode = 0xF255u;
    emulator->index = 0x300u;
    emulator->registers[0] = 0x12u;
    emulator->registers[1] = 0x34u;
    emulator->registers[2] = 0x56u;
    emulator->memory[0x303u] = 0xA5u;

    emulator->OP_FX55();

    EXPECT_EQ(emulator->memory[0x300u], 0x12u);
    EXPECT_EQ(emulator->memory[0x301u], 0x34u);
    EXPECT_EQ(emulator->memory[0x302u], 0x56u);
    EXPECT_EQ(emulator->memory[0x303u], 0xA5u);
    EXPECT_EQ(emulator->index, 0x300u);
}

TEST_F(EmulatorTest, OP_FX65TestLoadsRegistersThroughXWithoutChangingIndex)
{
    emulator->opcode = 0xF265u;
    emulator->index = 0x300u;
    emulator->memory[0x300u] = 0x12u;
    emulator->memory[0x301u] = 0x34u;
    emulator->memory[0x302u] = 0x56u;
    emulator->registers[3] = 0xA5u;

    emulator->OP_FX65();

    EXPECT_EQ(emulator->registers[0], 0x12u);
    EXPECT_EQ(emulator->registers[1], 0x34u);
    EXPECT_EQ(emulator->registers[2], 0x56u);
    EXPECT_EQ(emulator->registers[3], 0xA5u);
    EXPECT_EQ(emulator->index, 0x300u);
}



int main(int argc, char **argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}