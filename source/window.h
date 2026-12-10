//
// Created by kevin on 12/10/26.
//
#pragma once
#ifndef CHIP8_EMULATOR_WINDOW_H
#define CHIP8_EMULATOR_WINDOW_H

#include <bits/basic_string.h>
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

class Window
{
public:

    struct Pixel
    {
        float x,y;
        bool active;
    };

    struct SDL_State
    {
        SDL_Window *window;
        SDL_Renderer *renderer;
        int width;
        int height;
        int LogicalHeight, LogicalWidth;
    };

    static bool InitializeWindow(SDL_State* state, const std::string& appname, const std::string& appidentifier);

    static void DrawPixels(const SDL_State* state, Pixel pixels[]);

    static void Cleanup(const SDL_State *state);
};


#endif //CHIP8_EMULATOR_WINDOW_H
