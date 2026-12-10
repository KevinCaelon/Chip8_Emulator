//
// Created by kevin on 12/10/26.

#include "../emulator.h"

#include <filesystem>
#include <fstream>
#include <iostream>

/**
 * Open the binary rom file and loads it into the memory.
 * @param filepath path of the file.
 * @return status of the operation.
 */
bool Chip8::LoadRom(std::string filepath)
{

    std::ifstream file(filepath, std::ios::binary | std::ios::ate);

    if (!file)
    {
        std::cout << "Failed to open file: " << filepath << std::endl;
        return false;
    }

    if (file.is_open())
    {
        const auto size = std::filesystem::file_size(filepath);
        const auto buffer = new char[size];

        // Start at the beginning of the file
        file.seekg(0, std::ios::beg);
        file.read(buffer, static_cast<long>(size));
        file.close();

        for (int i = 0; i < size; ++i)
        {
            this->memory[this->StartAddress + i] = buffer[i];
        }

        delete[] buffer;
        return true;
    }

    std::cout << "Could not open file: " << filepath << std::endl;
    return false;
}
