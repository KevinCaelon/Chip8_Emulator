#include <gtest/gtest.h>
#include "display.h"
#include "error.h"

namespace
{
    struct DisplayTest: testing::Test
    {
        Display* display{};

        DisplayTest()
        {
            display = new Display(1600, 800, 64, 32);
        }

        ~DisplayTest() override
        {
            delete display;
        }
    };
}


TEST_F (DisplayTest, Initialization)
{
    auto [code, message] = display->InitializeWindow("yeah", "bruh");

    EXPECT_EQ(code, 0) << message.str() << std::endl << std::flush;
}