#pragma once
#ifndef CHIP8_EMULATOR_WINDOW_H
#define CHIP8_EMULATOR_WINDOW_H

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <sstream>
#include "error.h"

using emu_err = Error::Emulator_Error;

class Display
{
    struct Pixel
    {
        float x,y;
        bool active;
    };

    private:
        SDL_Window *Window{};
        SDL_Renderer *Renderer{};
        SDL_Texture *Texture{};
        int WindowWidth;
        int WindowHeight;
        int LogicalHeight, LogicalWidth;


    public:
        Display(int width, int height, int logWidth, int logHeight);

        ~Display()
        {
            SDL_DestroyRenderer(this->Renderer);
            SDL_DestroyWindow(this->Window);
            SDL_DestroyTexture(this->Texture);
            SDL_Quit();
        }

    emu_err InitializeWindow(const std::string& appname, const std::string& appidentifier);

    void Render(uint32_t buffer[], int pitch) const;

    bool ProcessInput(uint8_t* keys);
    void PixelToTexture(uint32_t* texture, bool pixels[32][64], uint32_t primaryColor, uint32_t secondaryColor) const;
};


#endif //CHIP8_EMULATOR_WINDOW_H
