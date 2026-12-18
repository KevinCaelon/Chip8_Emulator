//
// Created by kevin on 12/18/26.
//

#include "../audio.h"

bool Audio::Initialize()
{
    if (!SDL_Init(SDL_INIT_AUDIO))
    {
        SDL_Log("Couldn't Initialize Audio");
        return false;
    }

    this->audio_spec.channels = 1;
    this->audio_spec.format = SDL_AUDIO_F32;
    this->audio_spec.freq = 8000;
    stream = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &this->audio_spec, NULL, NULL);
    if (!stream)
    {
        SDL_Log("Couldn't Open Audio Device");
        return false;
    }

    SDL_ResumeAudioStreamDevice(stream);

    return true;
}

void Audio::PlayAudio()
{
    constexpr int minimum_audio = (8000 * sizeof (float)) / 2;  /* 8000 float samples per second. Half of that. */
    if (SDL_GetAudioStreamQueued(stream) < minimum_audio) {
        static float samples[256];

        /* generate a 440Hz pure tone */
        for (int i = 0; i < SDL_arraysize(samples); i++) {
            constexpr int freq = 440;
            const float phase = this->current_sine_sample * freq / 8000.0f;
            samples[i] = SDL_sinf(phase * 2 * SDL_PI_F);
            this->current_sine_sample++;
        }

        /* wrapping around to avoid floating-point errors */
        this->current_sine_sample %= 8000;

        /* feed the new data to the stream. It will queue at the end, and trickle out as the hardware needs more data. */
        SDL_PutAudioStreamData(stream, samples, sizeof (samples));
    }
}
