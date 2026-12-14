#include <chrono>
#include <iostream>
#include <ostream>
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include "source/emulator.h"
#include "source/window.h"

#define WINDOW_WIDTH 64
#define WINDOW_HEIGHT 32

// static auto targetFrameTime = std::chrono::microseconds(16'666);
using Clock = std::chrono::steady_clock;

static void pixelToTexture(uint32_t *texture, uint8_t pixels[32][64]);

int main(const int argc, char *argv[]) {

  if (argc != 2)
  {
    std::cerr << "Usage: " << argv[0] << " <file>" << std::endl;
    std::exit(SDL_APP_FAILURE);
  }

  Chip8 chip8;

  std::string filepath = argv[1];
  if (!chip8.LoadRom(filepath))
  {
    return SDL_APP_FAILURE;
  }

  Display platformDisplay = Display(1600, 900, WINDOW_WIDTH, WINDOW_HEIGHT);

  if (!platformDisplay.InitializeWindow("Chip-8 Emulator", "com.emulator.chip-8"))
  {
   return SDL_APP_FAILURE;
  }

  const auto previousTime = Clock::now();

  constexpr int pixelPitch = WINDOW_WIDTH * sizeof(chip8.video[0][0]);
  uint32_t buffer[WINDOW_WIDTH * WINDOW_HEIGHT];

  // start game loop
  bool running = true;
  while (running)
  {
    auto currentTime = Clock::now();
    auto elapsedTime = std::chrono::duration_cast<std::chrono::milliseconds>(currentTime - previousTime);

    running = !platformDisplay.ProcessInput(&(chip8.key));

    // run cpu instruction every 2 milliseconds
    if (elapsedTime.count() % 2)
    {
      chip8.Cycle();
    }

    // reduce delay timer and sound timer every second
    if (elapsedTime.count() % 1000)
    {
      chip8.TimeCycle();
    }

    pixelToTexture(buffer, chip8.video);

    // draw frames approx 60 fps
    if (elapsedTime.count() % 16)
    {
      platformDisplay.Render(buffer, pixelPitch);
    }

  }

  return 0;
}

void pixelToTexture(uint32_t *texture, uint8_t pixels[32][64])
{
  int i = 0;

  for (int row = 0; row < WINDOW_HEIGHT; row++)
  {
    for (int col = 0; col < WINDOW_WIDTH; col++)
    {
      if (pixels[row][col])
      {
        texture[i] = 0xFFFFFFFFu;
      }
      else
      {
        texture[i] = 0x00000000u;
      }
      ++i;
    }
    // ++i;
  }
}