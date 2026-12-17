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

  Display platformDisplay = Display(1600, 900, WINDOW_WIDTH, WINDOW_HEIGHT);

  if (!platformDisplay.InitializeWindow("Chip-8 Emulator", "com.emulator.chip-8"))
  {
   return SDL_APP_FAILURE;
  }


  constexpr int pixelPitch = WINDOW_WIDTH * sizeof(uint32_t);
  uint32_t buffer[WINDOW_WIDTH * WINDOW_HEIGHT];

  // start game loop
  auto previousTime = Clock::now();
  // double elapsedTime = 0;

  bool running = true;
  while (running)
  {
    auto currentTime = Clock::now();
    // double deltaTime = std::chrono::duration<float, std::chrono::milliseconds::period>(currentTime - previousTime).count();
    // elapsedTime += deltaTime;
    auto elapsedTime = std::chrono::duration_cast<std::chrono::milliseconds>(currentTime - previousTime);
    running = !platformDisplay.ProcessInput(&(chip8.key));

    // run cpu instruction every 2 milliseconds
    if (elapsedTime.count() % 2 == 0)
    {
      chip8.Cycle();
    }

    // reduce delay timer and sound timer every second
    if (elapsedTime.count() % 1000 == 0)
    {
      chip8.TimeCycle();
    }


    // draw frames approx 60 fps
    if (elapsedTime.count() % 16 == 0)
    {
      platformDisplay.PixelToTexture(buffer, chip8.video, 0xFFFFFFFF, 0x00555555);
      platformDisplay.Render(buffer, pixelPitch);
    }

    // previousTime = currentTime;
  }

  return 0;
}

// TODO input not working