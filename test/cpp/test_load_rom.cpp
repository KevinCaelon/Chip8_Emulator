#include <filesystem>
#include <fstream>
#include <gtest/gtest.h>

#include "emulator.h"


namespace
{
    struct LoadRomTest: testing::Test
    {
        Chip8* emulator{};

        LoadRomTest()
        {
            emulator = new Chip8();
        }

        ~LoadRomTest() override
        {
            delete emulator;
        }
    };
}

TEST_F(LoadRomTest, TestMatchMemory)
{
    std::filesystem::path filepath = std::filesystem::canonical("../assets/Tetris.ch8");

    std::ifstream file(filepath, std::ios::binary | std::ios::ate);

    if (file.is_open())
    {
        const auto size = std::filesystem::file_size(filepath);
        emulator->LoadRom(filepath);

        const auto memory = new char[size];
        file.seekg(0, std::ios::beg);
        file.read(memory, static_cast<long>(size));

        for (auto i = 0; i < size; ++i)
        {
            uint16_t address = emulator->StartAddress + i;
            ASSERT_EQ(emulator->memory[address], static_cast<uint8_t>(memory[i])) << "Binary value doesnt match at address: " << address << ".\n";
        }

        delete[] memory;
        file.close();
    }
    else
    {
        ADD_FAILURE() << "Can't open the rom file: " << filepath;
    }
}


TEST_F(LoadRomTest, FileTooBigError)
{
    auto [code, message] = emulator->LoadRom("../assets/BIG.ch8");

    EXPECT_EQ(code, Error::FILE_TOO_BIG) << "Did not throw error when opening file bigger than available memory";
}


TEST_F(LoadRomTest, FileNotFoundTest)
{
    auto [code, message] = emulator->LoadRom("../assets/Bruh.ch8");

    EXPECT_EQ(code, Error::FILE_NOT_FOUND) << "Did not throw error when opening non existing file" << std::endl;
}


TEST_F(LoadRomTest, OpeningADirectoryTest)
{
    auto[code, message] = emulator->LoadRom("../assets");

    EXPECT_EQ(code, Error::Is_A_DIRECTORY) << "Did not throw error when opening directory" << std::endl;
}