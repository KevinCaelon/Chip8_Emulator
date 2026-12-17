//
// Created by kevin on 12/10/26.

#include "../window.h"

#include <iostream>

#include "SDL3/SDL.h"
#include "SDL3/SDL_main.h"
#include "string"


Display::Display(const int width, const int height, const int logWidth, const int logHeight)
{
    WindowWidth = width;
    WindowHeight = height;
    LogicalWidth = logWidth;
    LogicalHeight = logHeight;
}


/**
 * Initialize the window.
 * @param appname The name of the application ("My Game 2: Bad Guy's Revenge!").
 * @param appidentifier A unique string in reverse-domain format that identifies this app ("com.example.mygame2").
 * @return
 */
bool Display::InitializeWindow(const std::string& appname, const std::string& appidentifier)
{
    int initSuccess = true;

    // Create a Window
    SDL_SetAppMetadata(appname.c_str(), "1.0", appidentifier.c_str());

    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO))
    {
        SDL_Log("Couldn't initialize SDL: %s", SDL_GetError());
        initSuccess = false;
    }

    if (!SDL_CreateWindowAndRenderer("Chip-8 Emulator", this->WindowWidth, this->WindowHeight,
        SDL_WINDOW_RESIZABLE, &this->Window, &this->Renderer))
    {
        SDL_Log("Couldn't create window and renderer: %s", SDL_GetError());
        initSuccess = false;
    }

    if (!SDL_SetRenderLogicalPresentation(this->Renderer, this->LogicalWidth,this->LogicalHeight, SDL_LOGICAL_PRESENTATION_LETTERBOX))
    {
        SDL_Log("Couldn't set logical presentation: %s", SDL_GetError());
        initSuccess = false;
    }

    this->Texture = SDL_CreateTexture(this->Renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_STREAMING, this->LogicalWidth, this->LogicalHeight);
    if (!this->Texture)
    {
        SDL_Log("Couldn't create texture: %s", SDL_GetError());
        initSuccess = false;
    }

    SDL_SetTextureScaleMode(this->Texture, SDL_SCALEMODE_NEAREST);

    return initSuccess;
}


/**
 * Draw array of pixels on the screen.
 * @param buffer array of pixel.
 * @param pitch
 */
void Display::Render(uint32_t buffer[], const int pitch) const
{
    // Perform drawing command
    SDL_SetRenderDrawColor(this->Renderer, 0, 0, 0, SDL_ALPHA_OPAQUE);  /* black, full alpha */
    SDL_RenderClear(this->Renderer);  /* start with a blank canvas. */

    SDL_SetRenderDrawColor(this->Renderer, 255, 255, 255, SDL_ALPHA_OPAQUE);
    SDL_UpdateTexture(this->Texture, nullptr, buffer, pitch);
    SDL_RenderTexture(this->Renderer, this->Texture, nullptr, nullptr);
    SDL_RenderPresent(this->Renderer);
}

/*
Keypad       Keyboard
+-+-+-+-+    +-+-+-+-+
|1|2|3|C|    |1|2|3|4|
+-+-+-+-+    +-+-+-+-+
|4|5|6|D|    |Q|W|E|R|
+-+-+-+-+ => +-+-+-+-+
|7|8|9|E|    |A|S|D|F|
+-+-+-+-+    +-+-+-+-+
|A|0|B|F|    |Z|X|C|V|
+-+-+-+-+    +-+-+-+-+
*/

bool Display::ProcessInput(uint8_t* keys)
{
    bool quit = false;
    SDL_Event event;
    while (SDL_PollEvent(&event))
    {
        switch (event.type)
        {
            case SDL_EVENT_QUIT:
            {
                quit = true;
                break;
            }
            case SDL_EVENT_KEY_DOWN:
            {
                switch (event.key.key)
                {
                    case SDLK_ESCAPE:
                        {
                            quit = true;
                        } break;
                    case SDLK_X:
                        {
                            keys[0x0u] = 1;
                        } break;
                    case SDLK_1:
                        {
                            keys[0x1u] = 1;
                        } break;
                    case SDLK_2:
                        {
                            keys[0x2u] = 1;
                        } break;
                    case SDLK_3:
                        {
                            keys[0x3u] = 1;
                        } break;
                    case SDLK_Q:
                        {
                            keys[0x4u] = 1;
                        } break;
                    case SDLK_W:
                        {
                            keys[0x5u] = 1;
                        } break;
                    case SDLK_E:
                        {
                            keys[0x6u] = 1;
                        } break;
                    case SDLK_A:
                        {
                            keys[0x7u] = 1;
                        } break;
                    case SDLK_S:
                        {
                            keys[0x8u] = 1;
                        } break;
                    case SDLK_D:
                        {
                            keys[0x9u] = 1;
                        } break;
                    case SDLK_Z:
                        {
                            keys[0xAu] = 1;
                        } break;
                    case SDLK_C:
                        {
                            keys[0xBu] = 1;
                        } break;
                    case SDLK_4:
                        {
                            keys[0xCu] = 1;
                        } break;
                    case SDLK_R:
                        {
                            keys[0xDu] = 1;
                        } break;
                    case SDLK_F:
                        {
                            keys[0xEu] = 1;
                        } break;
                    case SDLK_V:
                        {
                            keys[0xFu] = 1;
                        } break;
                    default: break;
                }
                break;
            }
            case SDL_EVENT_KEY_UP:
            {
                switch (event.key.key)
                {
                    case SDLK_X:
                        {
                            keys[0x0u] = 0;
                        } break;
                    case SDLK_1:
                        {
                            keys[0x1u] = 0;
                        } break;
                    case SDLK_2:
                        {
                            keys[0x2u] = 0;
                        } break;
                    case SDLK_3:
                        {
                            keys[0x3u] = 0;
                        } break;
                    case SDLK_Q:
                        {
                            keys[0x4u] = 0;
                        } break;
                    case SDLK_W:
                        {
                            keys[0x5u] = 0;
                        } break;
                    case SDLK_E:
                        {
                            keys[0x6u] = 0;
                        } break;
                    case SDLK_A:
                        {
                            keys[0x7u] = 0;
                        } break;
                    case SDLK_S:
                        {
                            keys[0x8u] = 0;
                        } break;
                    case SDLK_D:
                        {
                            keys[0x9u] = 0;
                        } break;
                    case SDLK_Z:
                        {
                            keys[0xAu] = 0;
                        } break;
                    case SDLK_C:
                        {
                            keys[0xBu] = 0;
                        } break;
                    case SDLK_4:
                        {
                            keys[0xCu] = 0;
                        } break;
                    case SDLK_R:
                        {
                            keys[0xDu] = 0;
                        } break;
                    case SDLK_F:
                        {
                            keys[0xEu] = 0;
                        } break;
                    case SDLK_V:
                        {
                            keys[0xFu] = 0;
                        } break;
                    default: break;
                }
                break;
            }
            default: break;
        }
    }

    return quit;
}


void Display::PixelToTexture(uint32_t *texture, bool pixels[32][64], const uint32_t primaryColor, const uint32_t secondaryColor) const
{
    int i = 0;

    for (int row = 0; row < this->LogicalHeight; row++)
    {
        for (int col = 0; col < this->LogicalWidth; col++)
        {
            if (pixels[row][col])
            {
                texture[i] = primaryColor;
            }
            else
            {
                texture[i] = secondaryColor;
            }
            ++i;
        }
    }
}
