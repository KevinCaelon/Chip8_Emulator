#ifndef CHIP8_EMULATOR_API_H
#define CHIP8_EMULATOR_API_H
#include <pybind11/embed.h>
#include "error.h"

namespace py = pybind11;

class RomMetaData
{

public:

    struct QUIRK
    {
        std::string id;
        bool default_behaviour{};
    };

    // Default modern chip 8 quirks
    // QUIRK* quirks = new QUIRK[7];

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

    void CopyQuirk(QUIRK dest_quirks[]);

};


#endif //CHIP8_EMULATOR_API_H
