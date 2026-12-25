//
// Created by kevin on 12/23/26.
//

#ifndef CHIP8_EMULATOR_API_H
#define CHIP8_EMULATOR_API_H
#include <pybind11/embed.h>

namespace py = pybind11;

class RomMetaData
{
private:
    enum QUIRKS
    {
        False,
        True
    };
public:
    std::string title{};
    std::string description{};
    /**
     * The preferred number of cycles per frame to run the ROM at.
     */
    uint32_t tickrate{};
    uint32_t primaryColor{};
    uint32_t secondaryColor{};

    explicit RomMetaData();
    void Load(const std::string rom_path);
};


#endif //CHIP8_EMULATOR_API_H
