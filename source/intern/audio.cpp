//
// Created by kevin on 12/18/26.
//

#include "../audio.h"

emu_err Audio::Initialize()
{
    emu_err error{};

    if (!SDL_Init(SDL_INIT_AUDIO))
    {
        error.message << "Couldn't Initialize Audio: " << SDL_GetError();
        error.code = Error::FAILURE;
        return error;
    }

    this->audio_spec.channels = 1;
    this->audio_spec.format = SDL_AUDIO_F32;
    this->audio_spec.freq = 8000;
    stream = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &this->audio_spec, NULL, NULL);
    if (!stream)
    {
        error.message << "Couldn't Open Audio Device: " << SDL_GetError();
        error.code = Error::FAILURE;
        return error;
    }

    SDL_ResumeAudioStreamDevice(stream);

    error.message << "Audio Initialized successfully";
    error.code = Error::SUCCESS;
    return error;
}


void Audio::PlayAudio()
{
    constexpr int minimum_audio = (8000 * sizeof (float)) / 2;  /* 8000 float samples per second. Half of that. */
    if (SDL_GetAudioStreamQueued(stream) < minimum_audio) {
        static float samples[256];

        /* generate a 440Hz pure tone */
        for (float & sample : samples) {
            constexpr int freq = 440;
            const float phase = this->current_sine_sample * freq / 8000.0f;
            sample = SDL_sinf(phase * 2 * SDL_PI_F);
            this->current_sine_sample++;
        }

        /* wrapping around to avoid floating-point errors */
        this->current_sine_sample %= 8000;

        /* feed the new data to the stream. It will queue at the end, and trickle out as the hardware needs more data. */
        SDL_PutAudioStreamData(stream, samples, sizeof (samples));
    }
}
