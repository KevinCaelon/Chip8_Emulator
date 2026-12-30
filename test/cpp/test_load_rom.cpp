#include <filesystem>
#include <fstream>
#include <gtest/gtest.h>

#include "emulator.h"


namespace fs = std::filesystem;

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

        fs::path resolve_path(const std::string& path)
        {
            const fs::path current_path = fs::current_path().parent_path();

            return current_path / path;
        }
    };
}

TEST_F(LoadRomTest, TestMatchMemory)
{
    std::filesystem::path filepath = resolve_path("assets/Tetris.ch8");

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
    auto [code, message] = emulator->LoadRom(resolve_path("assets/BIG.ch8"));

    EXPECT_EQ(code, Error::FILE_TOO_BIG) << "Expecting error when opening file bigger than available memory but got: " << message.str() << std::endl << std::flush;
}


TEST_F(LoadRomTest, FileNotFoundTest)
{
    auto [code, message] = emulator->LoadRom(resolve_path("assets/Bruh.ch8"));

    EXPECT_EQ(code, Error::FILE_NOT_FOUND) << "Did not throw error when opening non existing file" << std::endl;
}


TEST_F(LoadRomTest, OpeningADirectoryTest)
{
    auto[code, message] = emulator->LoadRom(resolve_path("assets"));

    EXPECT_EQ(code, Error::Is_A_DIRECTORY) << "Did not throw error when trying to load directory" << std::endl;
}