#include <chrono>
#include <iostream>
#include <ostream>
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include "source/emulator.h"
#include "source/window.h"

#define WINDOW_WIDTH 64
#define WINDOW_HEIGHT 32

using Clock = std::chrono::steady_clock;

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

  auto platformDisplay = Display(1600, 900, WINDOW_WIDTH, WINDOW_HEIGHT);

  if (!platformDisplay.InitializeWindow("Chip-8 Emulator", "com.emulator.chip-8"))
  {
   return SDL_APP_FAILURE;
  }

  constexpr int pixelPitch = WINDOW_WIDTH * sizeof(uint32_t);
  uint32_t buffer[WINDOW_WIDTH * WINDOW_HEIGHT];

  // start game loop
  auto startingTime = Clock::now();
  auto previousTime = startingTime;

  bool running = true;
  while (running)
  {
    auto currentTime = Clock::now();
    auto cpuDeltaTime = std::chrono::duration<float, std::chrono::milliseconds::period>(currentTime - previousTime);
    auto timerDeltaTime = std::chrono::duration<float, std::chrono::milliseconds::period>(currentTime - startingTime);

    running = !platformDisplay.ProcessInput(chip8.keypad);

    // Managing cpu cycles and rendering
    if (cpuDeltaTime > std::chrono::milliseconds{3})
    {
      previousTime = currentTime;

      chip8.Cycle();
      platformDisplay.PixelToTexture(buffer, chip8.video, 0xFFFFFFFF, 0x00555555);

      platformDisplay.Render(buffer, pixelPitch);
    }

    // Managing emulator timer
    // if (timerDeltaTime > std::chrono::milliseconds{1000})
    // {
      startingTime = currentTime;
      chip8.TimeCycle();
    // }
  }

  return 0;
}
