//
// Created by kevin on 12/26/26.
//

#ifndef CHIP8_EMULATOR_ERROR_H
#define CHIP8_EMULATOR_ERROR_H
#include <exception>
#include <string>
#include <sstream>

class Error
{
    public:
        struct Emulator_Error
        {
            bool code;
            std::stringstream message;
        };
};

#endif //CHIP8_EMULATOR_ERROR_H
