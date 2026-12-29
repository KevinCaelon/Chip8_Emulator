#ifndef CHIP8_EMULATOR_AUDIO_H
#define CHIP8_EMULATOR_AUDIO_H
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include "error.h"

using emu_err = Error::Emulator_Error;

class Audio
{
private:
    SDL_AudioStream *stream;
    int current_sine_sample;
    SDL_AudioSpec audio_spec{};

public:
    explicit Audio(const int sine_sample)
    {
        this->stream = NULL;
        current_sine_sample = sine_sample;
    }

    ~Audio()
    {
        SDL_DestroyAudioStream(this->stream);
    }

    emu_err Initialize();
    void PlayAudio();
};


#endif //CHIP8_EMULATOR_AUDIO_H
