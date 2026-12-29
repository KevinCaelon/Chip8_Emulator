#include <gtest/gtest.h>
#include "emulator.h"

TEST(EmulatorTimerTest, SoundTimerTestWhenTimerIsNotZero)
{
    Chip8 chip8;

    chip8.soundTimer = 10;

    chip8.TimeCycle();

    EXPECT_EQ(chip8.soundTimer, 9);
}


TEST(EmulatorTimerTest, SoundTimerTestWhenTimerIsZero)
{
    Chip8 chip8;

    chip8.soundTimer = 0;

    chip8.TimeCycle();

    EXPECT_EQ(chip8.soundTimer, 0);
}


TEST(EmulatorTimerTest, DelayTimerTestWhenTimerIsNotZero)
{
    Chip8 chip8;

    chip8.delayTimer = 10;

    chip8.TimeCycle();

    EXPECT_EQ(chip8.delayTimer, 9);
}


TEST(EmulatorTimerTest, DelayTimerTestWhenTimerIsZero)
{
    Chip8 chip8;

    chip8.delayTimer = 0;

    chip8.TimeCycle();

    EXPECT_EQ(chip8.delayTimer, 0);
}
