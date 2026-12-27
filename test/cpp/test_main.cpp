//
// Created by kevin on 12/27/26.
//

#include  <gtest/gtest.h>
#include "../../source/emulator.h"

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

TEST_F(EmulatorTest, RandomNumberGeneratorTest)
{
    const uint8_t result = emulator->RandomNumberGenerator();
    EXPECT_GE(result, 0);
    EXPECT_LE(result, 255);
}

int main(int argc, char **argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}