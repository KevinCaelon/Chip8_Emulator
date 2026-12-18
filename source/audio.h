//
// Created by kevin on 12/18/26.
//

#ifndef CHIP8_EMULATOR_AUDIO_H
#define CHIP8_EMULATOR_AUDIO_H
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

class Audio
{
private:
    SDL_AudioStream *stream;
    int current_sine_sample;
    SDL_AudioSpec audio_spec{};

public:
    Audio(const int sine_sample)
    {
        this->stream = NULL;
        current_sine_sample = sine_sample;
    }

    bool Initialize();
    void PlayAudio();
};


#endif //CHIP8_EMULATOR_AUDIO_H
