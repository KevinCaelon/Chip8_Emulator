//
// Created by kevin on 12/10/26.

#include "../window.h"
#include "SDL3/SDL.h"
#include "SDL3/SDL_main.h"
#include "string"

/**
 * Initialize the window.
 * @param state current state of the window.
 * @param appname The name of the application ("My Game 2: Bad Guy's Revenge!").
 * @param appidentifier A unique string in reverse-domain format that identifies this app ("com.example.mygame2").
 * @return
 */
bool Window::InitializeWindow(SDL_State *state, const std::string& appname, const std::string& appidentifier)
{
    int initSuccess = true;

    // Create a Window
    SDL_SetAppMetadata(appname.c_str(), "1.0", appidentifier.c_str());

    if (!SDL_Init(SDL_INIT_VIDEO))
    {
        SDL_Log("Couldn't initialize SDL: %s", SDL_GetError());
        initSuccess = false;
    }

    if (!SDL_CreateWindowAndRenderer("Chip-8 Emulator", state->width, state->height, SDL_WINDOW_RESIZABLE,
                                          &state->window, &state->renderer))
    {
        SDL_Log("Couldn't create window and renderer: %s", SDL_GetError());
        Window::Cleanup(state);
        initSuccess = false;
    }

    if (!SDL_SetRenderLogicalPresentation(state->renderer, state->LogicalWidth,state->LogicalHeight, SDL_LOGICAL_PRESENTATION_LETTERBOX))
    {
        SDL_Log("Couldn't set logical presentation: %s", SDL_GetError());
        Window::Cleanup(state);
        initSuccess = false;
    }

    return initSuccess;
}


/**
 * Draw array of pixels on the screen.
 * @param state current window state pointer.
 * @param pixels array of pixel.
 */
void Window::DrawPixels(const SDL_State *state, Pixel pixels[])
{
    // Perform drawing command
    SDL_SetRenderDrawColor(state->renderer, 0, 0, 0, SDL_ALPHA_OPAQUE);  /* black, full alpha */
    SDL_RenderClear(state->renderer);  /* start with a blank canvas. */

    SDL_SetRenderDrawColor(state->renderer, 255, 255, 255, SDL_ALPHA_OPAQUE);

    const int total_pixels = state->LogicalWidth * state->LogicalHeight;
    for (int i = 0; i < total_pixels; i++)
    {
        if (pixels[i].active)
        {
            SDL_RenderPoint(state->renderer, pixels[i].x, pixels[i].y);
        }
    }

    // swap buffer and present
    SDL_RenderPresent(state->renderer);
}



/**
 * Clean up resource after use.
 * @param state current state of the window.
 */
void Window::Cleanup(const SDL_State *state) {
    SDL_DestroyRenderer(state->renderer);
    SDL_DestroyWindow(state->window);
    SDL_Quit();
}
