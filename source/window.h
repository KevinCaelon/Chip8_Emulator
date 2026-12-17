//
// Created by kevin on 12/10/26.
//
#pragma once
#ifndef CHIP8_EMULATOR_WINDOW_H
#define CHIP8_EMULATOR_WINDOW_H

#include <bits/basic_string.h>
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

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
            SDL_Quit();
        }

    bool InitializeWindow(const std::string& appname, const std::string& appidentifier);

    void Render(uint32_t buffer[], int pitch) const;

    bool ProcessInput(uint8_t keys[16]);
    void PixelToTexture(uint32_t* texture, bool pixels[32][64], uint32_t primaryColor, uint32_t secondaryColor) const;
};


#endif //CHIP8_EMULATOR_WINDOW_H
