#include <iostream>
#include <ostream>
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include "source/emulator.h"
#include "source/window.h"

#define WINDOW_WIDTH 64
#define WINDOW_HEIGHT 32

int main(int argc, char *argv[]) {

  Window::SDL_State state{};
  state.width = 1600;
  state.height = 900;
  state.LogicalWidth = WINDOW_WIDTH;
  state.LogicalHeight = WINDOW_HEIGHT;

  if (!Window::InitializeWindow(&state, "Chip-8 Emulator", "com.emulator.chip-8"))
  {
   return SDL_APP_FAILURE;
  }

  Chip8 chip8;

  if (!chip8.LoadRom("/home/kevin/CLionProjects/Chip8_Emulator/glitchGhost.ch8"))
  {
    return SDL_APP_FAILURE;
  }

  // start game loop
  bool running = true;
  while (running)
  {
    SDL_Event event {0};

    while (SDL_PollEvent(&event))
    {
      switch (event.type)
      {
        case SDL_EVENT_QUIT:
        {
          running = false;
          break;
        }
        case SDL_EVENT_WINDOW_RESIZED:
          {
            int width = event.window.data1;
            int height = event.window.data2;
          }
      default: break;
      }
    }

    Window::Pixel points[WINDOW_WIDTH * WINDOW_HEIGHT];

    int index = 0;
    for (int i = 0; i < WINDOW_HEIGHT; i++)
    {
      for (int j = 0; j < WINDOW_WIDTH; j++)
      {
        points[index].x = static_cast<float>(j);
        points[index].y = static_cast<float>(i);

        if (i % 2 == 0) // for even height follow odd even patter
        {
          points[index].active = index % 2 == 0;
        }
        else
        {
          points[index].active = index % 2 != 0;
        }
        index++;
      }
    }

    Window::DrawPixels(&state, points);
  }

  Window::Cleanup(&state);
  return 0;
}


