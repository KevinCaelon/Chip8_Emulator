#include <gtest/gtest.h>
#include "emulator.h"

namespace
{
    struct EmulatorTimerTest: testing::Test
    {
        Chip8* emulator{};

        EmulatorTimerTest()
        {
            emulator = new Chip8();
        }

        ~EmulatorTimerTest() override
        {
            delete emulator;
        }
    };
}

TEST_F(EmulatorTimerTest, SoundTimerTestWhenTimerIsNotZero)
{

    emulator->soundTimer = 10;

    emulator->TimeCycle();

    EXPECT_EQ(emulator->soundTimer, 9) << "Doesn't reduces sound timer";
}


TEST_F(EmulatorTimerTest, SoundTimerTestWhenTimerIsZero)
{
    emulator->soundTimer = 0;

    emulator->TimeCycle();

    EXPECT_EQ(emulator->soundTimer, 0) << "Reduces sound timer when timer is zero";
}


TEST_F(EmulatorTimerTest, DelayTimerTestWhenTimerIsNotZero)
{
    emulator->delayTimer = 10;

    emulator->TimeCycle();

    EXPECT_EQ(emulator->delayTimer, 9) << "Doesn't reduces delay timer";
}


TEST_F(EmulatorTimerTest, DelayTimerTestWhenTimerIsZero)
{
    emulator->delayTimer = 0;

    emulator->TimeCycle();

    EXPECT_EQ(emulator->delayTimer, 0) << "Reduces delay timer when timer is zero";
}
