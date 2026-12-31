#include <chrono>
#include <filesystem>
#include <iostream>
#include <ostream>

#include "source/audio.h"
#include "source/emulator.h"
#include "source/rom.h"
#include "source/display.h"
#include "source/error.h"

#define WINDOW_WIDTH 64
#define WINDOW_HEIGHT 32

using Clock = std::chrono::steady_clock;

int main(const int argc, char *argv[]) {

  if (argc != 2)
  {
    std::cerr << "Usage: " << argv[0] << " <file>" << std::endl;
    return 1;
  }

  std::string rom_path;
  try
  {
    rom_path = std::filesystem::canonical(argv[1]);
    std::cout << rom_path << std::endl;
  }
  catch (const std::exception& e)
  {
    std::cerr << "Caught exception: " << e.what() << std::endl;
    return 1;
  }

  // Rom meta data
  auto rom_meta_data = RomMetaData();
  if (auto [code, message] = rom_meta_data.LoadRomData(rom_path); (code & Error::FAILURE) != 0 )
  {
    std::cerr << message.str() << std::endl << std::flush;
    return Error::FILE_ERROR;
  }

  // Emulator
  Chip8 chip8;
  if (auto [code, message] = chip8.LoadRom(rom_path); (code & Error::FAILURE) != 0)
  {
    std::cerr << message.str() << std::endl << std::flush;
    return code;
  }

  rom_meta_data.CopyQuirk(chip8.quirks);

  // Display
  auto platformDisplay = Display(1600, 900, WINDOW_WIDTH, WINDOW_HEIGHT);

  if (auto[code, message] = platformDisplay.InitializeWindow("Chip-8 Emulator", "com.emulator.chip-8"); (code & Error::FAILURE) != 0)
  {
    std::cerr << message.str() << std::endl << std::flush;
    return code;
  }

  constexpr int pixelPitch = WINDOW_WIDTH * sizeof(uint32_t);
  uint32_t video_buffer[WINDOW_WIDTH * WINDOW_HEIGHT];

  // Audio
  auto platform_audio = Audio(0);

  if (auto [code, message] = platform_audio.Initialize(); (code & Error::FAILURE) != 0)
  {
    std::cerr << message.str() << std::endl << std::flush;
    return code;
  }

  // Start game loop
  auto cpuCyclePreviousTime = Clock::now();
  auto previousTime = cpuCyclePreviousTime;

  bool running = true;
  while (running)
  {
    auto currentTime = Clock::now();
    auto cpuDeltaTime = std::chrono::duration<float, std::chrono::milliseconds::period>(currentTime - cpuCyclePreviousTime);
    auto timerDeltaTime = std::chrono::duration<float, std::chrono::milliseconds::period>(currentTime - previousTime);

    // Handling Inputs
    running = !platformDisplay.ProcessInput(chip8.keypad);

    // Managing CPU cycles
    if (cpuDeltaTime > std::chrono::milliseconds{1})
    {
      cpuCyclePreviousTime = currentTime;
      chip8.Cycle();
    }

    if (!chip8.vblankAvailable)
    {
      chip8.vblankSleepfor = std::chrono::microseconds(17) - timerDeltaTime;
    }

    // Managing emulator timer and rendering
    if (timerDeltaTime > std::chrono::milliseconds{17})
    {
      previousTime = currentTime;

      chip8.TimeCycle();
      platformDisplay.PixelToTexture(video_buffer, chip8.video, rom_meta_data.primaryColor, rom_meta_data.secondaryColor);
      platformDisplay.Render(video_buffer, pixelPitch);

      if (chip8.soundTimer > 0)
      {
        platform_audio.PlayAudio();
      }
    }

  }

  return 0;
}
