//
// Created by kevin on 12/26/26.
//

#ifndef CHIP8_EMULATOR_ERROR_H
#define CHIP8_EMULATOR_ERROR_H
#include <sstream>

class Error
{
public:
    enum CODE
    {
        SUCCESS = true,
        FAILURE = false,
    };

    struct Emulator_Error
    {
        CODE code;
        std::stringstream message;
    };
};

#endif //CHIP8_EMULATOR_ERROR_H
