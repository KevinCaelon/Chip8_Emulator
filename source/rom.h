//
// Created by kevin on 12/23/26.
//

#ifndef CHIP8_EMULATOR_API_H
#define CHIP8_EMULATOR_API_H
#include <pybind11/embed.h>
#include "error.h"

namespace py = pybind11;

class RomMetaData
{
private:
    struct QUIRK
    {
        std::string id;
        bool default_behaviour;
    };

    struct PLATFORM
    {
        std::string name;
        QUIRK quirks[7];
    };

public:

    // Dfault modern chip 8 quirks
    QUIRK quirks[7] = {
        {.id = "shift", .default_behaviour = false},
        {.id = "memoryIncrementByX", .default_behaviour = false},
        {.id = "memoryLeaveIUnchanged", .default_behaviour = false},
        {.id = "wrap", .default_behaviour = false},
        {.id = "jump", .default_behaviour = false},
        {.id = "vblank",.default_behaviour = false},
        {.id = "logic", .default_behaviour = false},
    };

    std::string title{};
    std::string description{};
    /**
     * The preferred number of cycles per frame to run the ROM at.
     */
    uint32_t tickrate{};
    uint32_t primaryColor{};
    uint32_t secondaryColor{};
    std::vector<std::string> platforms{};
    std::string currentPlatform{};

    explicit RomMetaData();
    Error::Emulator_Error LoadRomData(const std::string& rom_path);

    Error::Emulator_Error LoadPlatformQuirk();

    void setCurrentPlatform(const std::string& platform);

    // prefer original chip8 if is in platform if not then modern if not again then close program with message
    // load required platform quirk in Quirk and then use it when running opcodes.
};


#endif //CHIP8_EMULATOR_API_H
