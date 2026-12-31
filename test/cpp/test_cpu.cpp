#include  <gtest/gtest.h>
#include "emulator.h"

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

TEST_F(EmulatorTest, RandomNumberGenerator_Test)
{
    const int result = emulator->RandomNumberGenerator();
    EXPECT_GE(result, 0);
    EXPECT_LE(result, 255);
}

TEST_F(EmulatorTest, OP_00E0_Test)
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

TEST_F(EmulatorTest, OP_00EE_Test)
{
    emulator->stack_pointer = 3;
    emulator->stack[2] = 0xF00Fu;

    emulator->OP_00EE();

    EXPECT_EQ(emulator->stack_pointer, 2);
    EXPECT_EQ(emulator->pc, 0xF00Fu);
}


TEST_F(EmulatorTest, OP_1NNN_Test)
{
    emulator->opcode = 0x1444u;

    emulator->OP_1NNN();

    EXPECT_EQ(emulator->pc, 0x0444u);
}


TEST_F(EmulatorTest, OP_2NNN_Test)
{
    emulator->opcode = 0x2444u;
    emulator->pc = 0xFFFFu;

    emulator->OP_2NNN();

    EXPECT_EQ(emulator->pc, 0x0444u);
    EXPECT_EQ(emulator->stack_pointer, 1);
    EXPECT_EQ(emulator->stack[emulator->stack_pointer - 1], 0xFFFFu);
}


TEST_F(EmulatorTest, OP_3XNN_WhenRegisterEqualConstant_Test)
{

    emulator->pc = 0x0300u;
    emulator->memory[0x300u] = 0x31u;
    emulator->memory[0x300u + 1] = 0x2Au;
    emulator->registers[1] = 0x2Au;

    emulator->Cycle();

    EXPECT_EQ(emulator->pc, 0x0304u);
}


TEST_F(EmulatorTest, OP_3XNN_WhenRegisterDoesNotEqualConstant_Test)
{
    emulator->pc = 0x0300u;
    emulator->memory[0x300u] = 0x31u;
    emulator->memory[0x300u + 1] = 0x2Au;
    emulator->registers[1] = 0x2Bu;

    emulator->Cycle();

    EXPECT_EQ(emulator->pc, 0x0302u);
}


TEST_F(EmulatorTest, OP_4XNN_WhenRegisterDoesNotEqualConstant_Test)
{
    emulator->pc = 0x0300u;
    emulator->memory[0x300u] = 0x41u;
    emulator->memory[0x300u + 1] = 0x2Au;
    emulator->registers[1] = 0x2Bu;

    emulator->Cycle();

    EXPECT_EQ(emulator->pc, 0x0304u);
}


TEST_F(EmulatorTest, OP_4XNN_WhenRegisterEqualConstant_Test)
{
    emulator->pc = 0x0300u;
    emulator->memory[0x300u] = 0x41u;
    emulator->memory[0x300u + 1] = 0x2Au;
    emulator->registers[1] = 0x2Au;

    emulator->Cycle();

    EXPECT_EQ(emulator->pc, 0x0302u);
}


TEST_F(EmulatorTest, OP_5XY0_Test)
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


TEST_F(EmulatorTest, OP_6XNN_Test)
{
    emulator->opcode = 0x62FFu;

    emulator->OP_6XNN();

    const uint8_t register_index = (emulator->opcode & 0x0F00u) >> 8u;
    EXPECT_EQ(emulator->registers[register_index], 0xFFu);
}


TEST_F(EmulatorTest, OP_7XNN_Test)
{
    emulator->opcode = 0x73FFu;
    emulator->registers[0x3u] = 0x0Fu;

    emulator->OP_7XNN();
    EXPECT_EQ(emulator->registers[0x3u], 0x0Eu);
}


TEST_F(EmulatorTest, OP_8XY0_Test)
{
    emulator->opcode = 0x83A0u;
    emulator->registers[0xAu] = 0x0Fu;

    emulator->OP_8XY0();
    EXPECT_EQ(emulator->registers[0x3u], 0x0Fu);
}


TEST_F(EmulatorTest, OP_8XY1_Test)
{
    emulator->opcode = 0x83A1u;
    emulator->registers[0x3u] = 0xF0u;
    emulator->registers[0xAu] = 0x0Fu;

    emulator->OP_8XY1();
    EXPECT_EQ(emulator->registers[0x3u], 0xFFu);
}


TEST_F(EmulatorTest, OP_8XY1_WhenQuirkIsActive_Test)
{
    emulator->opcode = 0x83A1u;
    emulator->registers[0x3u] = 0xF0u;
    emulator->registers[0xAu] = 0x0Fu;
    emulator->quirks[5].default_behaviour = true;

    emulator->OP_8XY1();
    EXPECT_EQ(emulator->registers[0x3u], 0xFFu);
    EXPECT_EQ(emulator->registers[0xFu], 0x0u);
}


TEST_F(EmulatorTest, OP_8XY2_Test)
{
    emulator->opcode = 0x83A2u;
    emulator->registers[0x3u] = 0xF0u;
    emulator->registers[0xAu] = 0x0Fu;

    emulator->OP_8XY2();
    EXPECT_EQ(emulator->registers[0x3u], 0x00u);
}


TEST_F(EmulatorTest, OP_8XY2_WhenQuirkIsActive_Test)
{
    emulator->opcode = 0x83A2u;
    emulator->registers[0x3u] = 0xF0u;
    emulator->registers[0xAu] = 0x0Fu;
    emulator->quirks[5].default_behaviour = true;

    emulator->OP_8XY2();
    EXPECT_EQ(emulator->registers[0x3u], 0x00u);
    EXPECT_EQ(emulator->registers[0xFu], 0x0u);
}


TEST_F(EmulatorTest, OP_8XY3_Test)
{
    emulator->opcode = 0x83A3u;
    emulator->registers[0x3u] = 0xFFu;
    emulator->registers[0xAu] = 0x00u;

    emulator->OP_8XY3();
    EXPECT_EQ(emulator->registers[0x3u], 0xFFu);
}


TEST_F(EmulatorTest, OP_8XY3_WhenQuirkIsActive_Test)
{
    emulator->opcode = 0x83A3u;
    emulator->registers[0x3u] = 0xFFu;
    emulator->registers[0xAu] = 0x00u;
    emulator->quirks[5].default_behaviour = true;

    emulator->OP_8XY3();
    EXPECT_EQ(emulator->registers[0x3u], 0xFFu);
    EXPECT_EQ(emulator->registers[0xFu], 0x0u);
}


TEST_F(EmulatorTest, OP_8X4_WhenOverFlow_Test)
{
    emulator->opcode = 0x83A4u;
    emulator->registers[0x3u] = 0xFFu;
    emulator->registers[0xAu] = 0x0Fu;

    emulator->OP_8XY4();
    EXPECT_EQ(emulator->registers[0x3u], 0x0Eu);
    EXPECT_EQ(emulator->registers[0xFu], 0x01u);
}


TEST_F(EmulatorTest, OP_8X4_WhenNoOverFlow_Test)
{
    emulator->opcode = 0x83A4u;
    emulator->registers[0x3u] = 0x0Fu;
    emulator->registers[0xAu] = 0x0Fu;

    emulator->OP_8XY4();
    EXPECT_EQ(emulator->registers[0x3u], 0x1Eu);
    EXPECT_EQ(emulator->registers[0xFu], 0x00u);
}


TEST_F(EmulatorTest, OP_8XY5_WhenUnderFlow_Test)
{
    emulator->opcode = 0x83A5u;
    emulator->registers[0x3u] = 0x01u;
    emulator->registers[0xAu] = 0x02u;

    emulator->OP_8XY5();
    EXPECT_EQ(emulator->registers[0x3u], 0xFFu);
    EXPECT_EQ(emulator->registers[0xFu], 0x00u);
}


TEST_F(EmulatorTest, OP_8XY5_WhenNoUnderFlow_Test)
{
    emulator->opcode = 0x83A5u;
    emulator->registers[0x3u] = 0x0Au;
    emulator->registers[0xAu] = 0x02u;

    emulator->OP_8XY5();
    EXPECT_EQ(emulator->registers[0x3u], 0x08u);
    EXPECT_EQ(emulator->registers[0xFu], 0x01u);
}


TEST_F(EmulatorTest, OP_8XY6_Test)
{
    emulator->opcode = 0x83A6u;
    emulator->registers[0x3u] = 0x00u;
    emulator->registers[0xAu] = 0xFFu;

    emulator->OP_8XY6();
    EXPECT_EQ(emulator->registers[0x3u], 0x7Fu);
    EXPECT_EQ(emulator->registers[0xFu], 0x01u);
}


TEST_F(EmulatorTest, OP_8XY6_WhenQuirkIsActive_Test)
{
    emulator->opcode = 0x83A6u;
    emulator->registers[0x3u] = 0xFFu;
    emulator->quirks[0].default_behaviour = true;

    emulator->OP_8XY6();
    EXPECT_EQ(emulator->registers[0x3u], 0x7Fu);
    EXPECT_EQ(emulator->registers[0xFu], 0x01u);
}


TEST_F(EmulatorTest, OP_8XY7_WhenUnderflow_Test)
{
    emulator->opcode = 0x83A7u;
    emulator->registers[0x3u] = 0x0Fu;
    emulator->registers[0xAu] = 0x0Eu;

    emulator->OP_8XY7();
    EXPECT_EQ(emulator->registers[0x3u], 0xFFu);
    EXPECT_EQ(emulator->registers[0xFu], 0x00u);
}


TEST_F(EmulatorTest, OP_8XY7_WhenNoUnderflow_Test)
{
    emulator->opcode = 0x83A7u;
    emulator->registers[0x3u] = 0x01u;
    emulator->registers[0xAu] = 0x0Fu;

    emulator->OP_8XY7();
    EXPECT_EQ(emulator->registers[0x3u], 0x0Eu);
    EXPECT_EQ(emulator->registers[0xFu], 0x01u);
}


TEST_F(EmulatorTest, OP_8XYE_Test)
{
    emulator->opcode = 0x83AEu;
    emulator->registers[0x3u] = 0x00u;
    emulator->registers[0xAu] = 0xFFu;

    emulator->OP_8XYE();
    EXPECT_EQ(emulator->registers[0x3u], 0xFEu);
    EXPECT_EQ(emulator->registers[0xFu], 0x01u);
}


TEST_F(EmulatorTest, OP_8XYE_WhenQuirkIsActive_Test)
{
    emulator->opcode = 0x83AEu;
    emulator->registers[0x3u] = 0xFFu;
    emulator->quirks[0].default_behaviour = true;

    emulator->OP_8XYE();
    EXPECT_EQ(emulator->registers[0x3u], 0xFEu);
    EXPECT_EQ(emulator->registers[0xFu], 0x01u);
}


TEST_F(EmulatorTest, OP_9XY0_WhenRegistersAreNotEqual_Test)
{
    emulator->pc = 0x0300u;
    emulator->memory[0x300u] = 0x91u;
    emulator->memory[0x300u + 1] = 0x20u;
    emulator->registers[1] = 0x2Bu;
    emulator->registers[2] = 0x2Cu;

    emulator->Cycle();

    EXPECT_EQ(emulator->pc, 0x0304u);
}


TEST_F(EmulatorTest, OP_9XY0_WhenRegistersAreEqual_Test)
{
    emulator->pc = 0x0300u;
    emulator->memory[0x300u] = 0x91u;
    emulator->memory[0x300u + 1] = 0x20u;
    emulator->registers[1] = 0x2Bu;
    emulator->registers[2] = 0x2Bu;

    emulator->Cycle();

    EXPECT_EQ(emulator->pc, 0x0302u);
}


TEST_F(EmulatorTest, OP_ANNN_Test)
{
    emulator->opcode = 0xA9A7u;

    emulator->OP_ANNN();
    EXPECT_EQ(emulator->index, 0x9A7u);
}


TEST_F(EmulatorTest, OP_BNNN_Test)
{
    emulator->opcode = 0xB1FFu;
    emulator->registers[0x0u] = 0x0Fu;

    emulator->OP_BNNN();
    EXPECT_EQ(emulator->pc, 0x20Eu);
}


TEST_F(EmulatorTest, OP_BNNN_WhenQuirkIsActive_Test)
{
    emulator->opcode = 0xB1FFu;
    emulator->registers[0x0u] = 0x0Fu;
    emulator->registers[0x1u] = 0x06u;
    emulator->quirks[3].default_behaviour = true;

    emulator->OP_BNNN();
    EXPECT_EQ(emulator->pc, 0x205u);
}


TEST_F(EmulatorTest, OP_CXNN_Test)
{
    emulator->opcode = 0xCA67u;

    emulator->OP_CXNN();

    EXPECT_EQ(emulator->registers[0xAu] & ~0x67u, 0u);
}

TEST_F(EmulatorTest, OP_DXYN_DrawsSpriteAndPreservesIndex_Test)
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

TEST_F(EmulatorTest, OP_DXYN_SetsCollisionFlagWhenPixelIsCleared_Test)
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

TEST_F(EmulatorTest, OP_DXYN_ClipsSpriteAtScreenEdges_Test)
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

TEST_F(EmulatorTest, OP_DXYN_WrapsSpriteAtScreenEdges_WhenWrapQuirkIsActive_Test)
{
    emulator->opcode = 0xD122u;
    emulator->registers[0x1u] = 60;
    emulator->registers[0x2u] = 31;
    emulator->index = 0x300u;
    emulator->memory[emulator->index] = 0xFFu;
    emulator->memory[emulator->index + 1] = 0x80u;
    emulator->quirks[2].default_behaviour = true;

    emulator->OP_DXYN();

    for (int x = 60; x < 64; ++x)
    {
        EXPECT_TRUE(emulator->video[31][x]);
    }
    for (int x = 0; x < 4; ++x)
    {
        EXPECT_TRUE(emulator->video[31][x]);
    }
    EXPECT_TRUE(emulator->video[0][60]);
    EXPECT_EQ(emulator->index, 0x300u);
}

TEST_F(EmulatorTest, OP_DXYN_WaitsForVBlankBeforeSubsequentDraw_WhenVBlankQuirkIsActive_Test)
{
    emulator->opcode = 0xD011u;
    emulator->registers[0x0u] = 10;
    emulator->registers[0x1u] = 5;
    emulator->index = 0x300u;
    emulator->memory[emulator->index] = 0x80u;
    emulator->quirks[4].default_behaviour = true;
    const auto vblank_wait = std::chrono::milliseconds(10);
    emulator->vblankSleepfor = vblank_wait;

    const auto start = std::chrono::steady_clock::now();
    emulator->OP_DXYN();
    emulator->OP_DXYN();
    const auto elapsed = std::chrono::duration_cast<std::chrono::microseconds>(
        std::chrono::steady_clock::now() - start);

    EXPECT_FALSE(emulator->video[5][10]);
    EXPECT_GE(elapsed.count(),
              std::chrono::duration_cast<std::chrono::microseconds>(vblank_wait).count());
}

TEST_F(EmulatorTest, OP_EX9E_SkipsWhenKeyIsPressed_Test)
{
    emulator->opcode = 0xE19Eu;
    emulator->registers[0x1u] = 0x1Au;
    emulator->keypad[0xAu] = 1;
    emulator->pc = 0x300u;

    emulator->OP_EX9E();

    EXPECT_EQ(emulator->pc, 0x302u);
}

TEST_F(EmulatorTest, OP_EX9E_DoesNotSkipWhenKeyIsNotPressed_Test)
{
    emulator->opcode = 0xE19Eu;
    emulator->registers[0x1u] = 0x0Au;
    emulator->pc = 0x300u;

    emulator->OP_EX9E();

    EXPECT_EQ(emulator->pc, 0x300u);
}

TEST_F(EmulatorTest, OP_EXA1_SkipsWhenKeyIsNotPressed_Test)
{
    emulator->opcode = 0xE1A1u;
    emulator->registers[0x1u] = 0x0Au;
    emulator->pc = 0x300u;

    emulator->OP_EXA1();

    EXPECT_EQ(emulator->pc, 0x302u);
}

TEST_F(EmulatorTest, OP_EXA1_DoesNotSkipWhenKeyIsPressed_Test)
{
    emulator->opcode = 0xE1A1u;
    emulator->registers[0x1u] = 0x0Au;
    emulator->keypad[0xAu] = 1;
    emulator->pc = 0x300u;

    emulator->OP_EXA1();

    EXPECT_EQ(emulator->pc, 0x300u);
}

TEST_F(EmulatorTest, OP_FX07_CopiesDelayTimerToRegister_Test)
{
    emulator->opcode = 0xF507u;
    emulator->delayTimer = 0x7Bu;

    emulator->OP_FX07();

    EXPECT_EQ(emulator->registers[0x5u], 0x7Bu);
}

TEST_F(EmulatorTest, OP_FX0A_StoresPressedKeyAndRepeatsInstruction_Test)
{
    emulator->opcode = 0xF50Au;
    emulator->keypad[0xAu] = 1;
    emulator->pc = 0x302u;

    emulator->OP_FX0A();

    EXPECT_EQ(emulator->registers[0x5u], 0x0Au);
    EXPECT_EQ(emulator->pc, 0x302u);
}

TEST_F(EmulatorTest, OP_FX0A_RepeatsInstructionWhenNoKeyIsPressed_Test)
{
    emulator->opcode = 0xF50Au;
    emulator->pc = 0x302u;

    emulator->OP_FX0A();

    EXPECT_EQ(emulator->pc, 0x300u);
}

TEST_F(EmulatorTest, OP_FX15_CopiesRegisterToDelayTimer_Test)
{
    emulator->opcode = 0xF515u;
    emulator->registers[0x5u] = 0x37u;

    emulator->OP_FX15();

    EXPECT_EQ(emulator->delayTimer, 0x37u);
}

TEST_F(EmulatorTest, OP_FX18_CopiesRegisterToSoundTimer_Test)
{
    emulator->opcode = 0xF518u;
    emulator->registers[0x5u] = 0x49u;

    emulator->OP_FX18();

    EXPECT_EQ(emulator->soundTimer, 0x49u);
}

TEST_F(EmulatorTest, OP_FX1E_AddsRegisterToIndexWithoutChangingFlag_Test)
{
    emulator->opcode = 0xF51Eu;
    emulator->index = 0x300u;
    emulator->registers[0x5u] = 0x24u;
    emulator->registers[0xFu] = 0xA5u;

    emulator->OP_FX1E();

    EXPECT_EQ(emulator->index, 0x324u);
    EXPECT_EQ(emulator->registers[0xFu], 0xA5u);
}

TEST_F(EmulatorTest, OP_FX29_SelectsFontForLowNibble_Test)
{
    emulator->opcode = 0xF529u;
    emulator->registers[0x5u] = 0x1Bu;

    emulator->OP_FX29();

    EXPECT_EQ(emulator->index, emulator->FontStartAddress + 0x0Bu * 5u);
}

TEST_F(EmulatorTest, OP_FX33_StoresBinaryCodedDecimalDigits_Test)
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

TEST_F(EmulatorTest, OP_FX55_StoresRegistersThroughXWithChangingIndex_Test)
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
    EXPECT_EQ(emulator->index, 0x303u) << "Index should increment by VX + 1";;
}


TEST_F(EmulatorTest, OP_FX55_StoresRegistersThroughXWithoutChangingIndex_Test)
{
    emulator->opcode = 0xF255u;
    emulator->index = 0x300u;
    emulator->registers[0] = 0x12u;
    emulator->registers[1] = 0x34u;
    emulator->registers[2] = 0x56u;
    emulator->memory[0x303u] = 0xA5u;
    emulator->quirks[1].default_behaviour = true;

    emulator->OP_FX55();

    EXPECT_EQ(emulator->memory[0x300u], 0x12u);
    EXPECT_EQ(emulator->memory[0x301u], 0x34u);
    EXPECT_EQ(emulator->memory[0x302u], 0x56u);
    EXPECT_EQ(emulator->memory[0x303u], 0xA5u);
    EXPECT_EQ(emulator->index, 0x300u) << "Index should remain unchanged";
}


TEST_F(EmulatorTest, OP_FX65_LoadsRegistersThroughXWithChangingIndex_Test)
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
    EXPECT_EQ(emulator->index, 0x303u) << "Index should increment by VX + 1";
}


TEST_F(EmulatorTest, OP_FX65_LoadsRegistersThroughXWithoutChangingIndex_Test)
{
    emulator->opcode = 0xF265u;
    emulator->index = 0x300u;
    emulator->memory[0x300u] = 0x12u;
    emulator->memory[0x301u] = 0x34u;
    emulator->memory[0x302u] = 0x56u;
    emulator->registers[3] = 0xA5u;
    emulator->quirks[1].default_behaviour = true;

    emulator->OP_FX65();

    EXPECT_EQ(emulator->registers[0], 0x12u);
    EXPECT_EQ(emulator->registers[1], 0x34u);
    EXPECT_EQ(emulator->registers[2], 0x56u);
    EXPECT_EQ(emulator->registers[3], 0xA5u);
    EXPECT_EQ(emulator->index, 0x300u) << "Index should remain unchanged";
}



int main(int argc, char **argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}