#ifndef CHIP8_EMULATOR_ERROR_H
#define CHIP8_EMULATOR_ERROR_H
#include <sstream>

class Error
{
public:
    enum CODE
    {
        SUCCESS = 0,
        Is_A_DIRECTORY = 1 << 0,
        PERMISSION_DENIED = 1 << 1,
        FILE_NOT_FOUND = 1 << 2,
        FILE_TOO_BIG = 1 << 3,
        FILE_ERROR = FILE_TOO_BIG | FILE_NOT_FOUND | PERMISSION_DENIED,
        PYTHON_ERROR = 1 << 4,
        INITIALIZATION_ERROR = 1 << 5,
        FAILURE = FILE_ERROR | Is_A_DIRECTORY | PYTHON_ERROR | INITIALIZATION_ERROR,
    };

    struct Emulator_Error
    {
        CODE code{};
        std::stringstream message{};
    };
};

#endif //CHIP8_EMULATOR_ERROR_H
