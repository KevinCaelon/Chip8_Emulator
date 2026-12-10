#include <iostream>
#include <ostream>
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#define WINDOW_WIDTH 64
#define WINDOW_HEIGHT 32

namespace
{
  struct Pixel
  {
    float x, y;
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
}

static bool initialize_window(SDL_State *state);

static void draw_pixels(const SDL_State *state, Pixel pixels[]);

static void cleanup(const SDL_State *state);

int main(int argc, char *argv[]) {

  SDL_State state{};
  state.width = 1600;
  state.height = 900;
  state.LogicalWidth = WINDOW_WIDTH;
  state.LogicalHeight = WINDOW_HEIGHT;

  if (!initialize_window(&state))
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

    Pixel points[WINDOW_WIDTH * WINDOW_HEIGHT];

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

    draw_pixels(&state, points);
  }

  cleanup(&state);
  return 0;
}


bool initialize_window(SDL_State *state)
{
  int initSuccess = true;

  // Create a Window
  SDL_SetAppMetadata("Chip-8 Emulator", "1.0", "com.emulator.chip-8");

  if (!SDL_Init(SDL_INIT_VIDEO))
  {
    SDL_Log("Couldn't initialize SDL: %s", SDL_GetError());
    initSuccess = false;
  }

  if (!SDL_CreateWindowAndRenderer("Chip-8 Emulator", state->width, state->height, SDL_WINDOW_RESIZABLE,
                                        &state->window, &state->renderer))
  {
    SDL_Log("Couldn't create window and renderer: %s", SDL_GetError());
    cleanup(state);
    initSuccess = false;
  }

  if (!SDL_SetRenderLogicalPresentation(state->renderer, state->LogicalWidth,state->LogicalHeight, SDL_LOGICAL_PRESENTATION_LETTERBOX))
  {
    SDL_Log("Couldn't set logical presentation: %s", SDL_GetError());
    cleanup(state);
    initSuccess = false;
  }

  return initSuccess;
}


void draw_pixels(const SDL_State *state, Pixel pixels[])
{
  // Perform drawing command
  SDL_SetRenderDrawColor(state->renderer, 0, 0, 0, SDL_ALPHA_OPAQUE);  /* black, full alpha */
  SDL_RenderClear(state->renderer);  /* start with a blank canvas. */

  SDL_SetRenderDrawColor(state->renderer, 255, 255, 255, SDL_ALPHA_OPAQUE);

  for (int i = 0; i < WINDOW_WIDTH * WINDOW_HEIGHT; i++)
  {
    if (pixels[i].active)
    {
      SDL_RenderPoint(state->renderer, pixels[i].x, pixels[i].y);
    }
  }

  // swap buffer and present
  SDL_RenderPresent(state->renderer);
}


void cleanup(const SDL_State *state) {
  SDL_DestroyRenderer(state->renderer);
  SDL_DestroyWindow(state->window);
  SDL_Quit();
}