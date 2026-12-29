#include <filesystem>
#include <fstream>
#include <gtest/gtest.h>

#include "emulator.h"


TEST(TestLoadRom, LoadRomTest)
{
    std::filesystem::path filepath = std::filesystem::canonical("../assets/Tetris.ch8");

    std::ifstream file(filepath, std::ios::binary | std::ios::ate);

    if (file.is_open())
    {
        Chip8 chip8;
        const auto size = std::filesystem::file_size(filepath);
        chip8.LoadRom(filepath);

        const auto memory = new char[size];
        file.seekg(0, std::ios::beg);
        file.read(memory, static_cast<long>(size));

        for (auto i = 0; i < size; ++i)
        {
            uint16_t address = chip8.StartAddress + i;
            ASSERT_EQ(chip8.memory[address], static_cast<uint8_t>(memory[i])) << "Binary value doesnt match at address: " << address << ".\n";
        }

        delete[] memory;
        file.close();
    }
    else
    {
        ADD_FAILURE() << "Can't open the rom file: " << filepath;
    }


}