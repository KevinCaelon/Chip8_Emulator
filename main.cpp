#include <chrono>
#include <iostream>
#include <ostream>

#include "source/audio.h"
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

  // Emulator
  Chip8 chip8;

  std::string filepath = argv[1];
  if (!chip8.LoadRom(filepath))
  {
    return SDL_APP_FAILURE;
  }

  // Display
  auto platformDisplay = Display(1600, 900, WINDOW_WIDTH, WINDOW_HEIGHT);

  if (!platformDisplay.InitializeWindow("Chip-8 Emulator", "com.emulator.chip-8"))
  {
   return SDL_APP_FAILURE;
  }

  constexpr int pixelPitch = WINDOW_WIDTH * sizeof(uint32_t);
  uint32_t buffer[WINDOW_WIDTH * WINDOW_HEIGHT];

  // Audio
  auto audio = Audio(0);

  if (!audio.Initialize())
  {
    return SDL_APP_FAILURE;
  }

  // start game loop
  auto startingTime = Clock::now();
  auto previousTime = startingTime;

  bool running = true;
  while (running)
  {
    auto currentTime = Clock::now();
    auto cpuDeltaTime = std::chrono::duration<float, std::chrono::milliseconds::period>(currentTime - previousTime);
    auto timerDeltaTime = std::chrono::duration<float, std::chrono::milliseconds::period>(currentTime - startingTime);

    running = !platformDisplay.ProcessInput(&chip8.key);

    // Managing cpu cycles
    if (cpuDeltaTime > std::chrono::milliseconds{1})
    {
      previousTime = currentTime;

      chip8.Cycle();

    }

    // Managing emulator timer and rendering
    if (timerDeltaTime > std::chrono::milliseconds{16})
    {
      startingTime = currentTime;

      chip8.TimeCycle();
      platformDisplay.PixelToTexture(buffer, chip8.video, 0xFFFFFFFF, 0x00555555);
      platformDisplay.Render(buffer, pixelPitch);

      if (chip8.soundTimer > 0)
      {
        audio.PlayAudio();
      }
    }

  }

  return 0;
}
