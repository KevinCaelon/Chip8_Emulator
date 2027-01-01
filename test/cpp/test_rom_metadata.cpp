#include <filesystem>
#include <gtest/gtest.h>

#include "rom.h"

namespace fs = std::filesystem;

namespace
{
    struct RomMetaDataTest: testing::Test
    {
        RomMetaData* rom_meta_data{};
        RomMetaData::QUIRK quirks[6]{};

        RomMetaDataTest()
        {
            rom_meta_data = new RomMetaData();
        }

        ~RomMetaDataTest() override
        {
            delete rom_meta_data;
        }

        fs::path resolve_path(const std::string& path)
        {
            const fs::path current_path = TEST_SOURCE_DIR;

            return current_path / path;
        }
    };
}


TEST_F(RomMetaDataTest, SetCurrentPlatform_Test)
{
    rom_meta_data->setCurrentPlatform("ModernChip8");

    EXPECT_STREQ((rom_meta_data->currentPlatform).c_str(), "ModernChip8") << "Did not set current platform correctly\n";
}


TEST_F(RomMetaDataTest, LoadPlatformQuirk_Test)
{
    rom_meta_data->platforms.emplace_back("originalChip8");

    auto [code, message] = rom_meta_data->LoadPlatformQuirk();
    rom_meta_data->CopyQuirk(quirks);

    EXPECT_TRUE(quirks[4].default_behaviour);
    EXPECT_TRUE(quirks[5].default_behaviour);

    EXPECT_EQ(code, Error::SUCCESS) << "Did not set the supported platform\n";
}


TEST_F(RomMetaDataTest, LoadPlatformQuirk_PlatfromNotSupported_Test)
{
    rom_meta_data->platforms.emplace_back("Chip8");

    auto [code, message] = rom_meta_data->LoadPlatformQuirk();
    rom_meta_data->CopyQuirk(quirks);

    EXPECT_FALSE(quirks[6].default_behaviour);
    EXPECT_FALSE(quirks[5].default_behaviour);

    EXPECT_EQ(code, Error::FAILURE) << "Set a non supported platform\n";
}


TEST_F(RomMetaDataTest, LoadingRomData_Test)
{
    fs::path rom_path = resolve_path("assets/Tetris.ch8");

    auto [code, message] = rom_meta_data->LoadRomData(rom_path);

    EXPECT_EQ(code, Error::SUCCESS) << "Did not load rom data and got this error: " << message.str() << std::endl << std::flush;
    EXPECT_STREQ(rom_meta_data->title.c_str(), "Tetris") << "Did not set title correctly\n";
    EXPECT_STREQ(rom_meta_data->currentPlatform.c_str(), "originalChip8") << "Did not set current platform correctly\n";
    EXPECT_EQ(rom_meta_data->tickrate, 500) << "Did not set tickrate correctly\n";
}


TEST_F(RomMetaDataTest, LoadingRomData_TryinToOpenDir_Test)
{
    fs::path rom_path = resolve_path("assets");

    auto [code, message] = rom_meta_data->LoadRomData(rom_path);

    EXPECT_EQ(code, Error::Is_A_DIRECTORY) << message.str() << std::endl << std::flush;
}


TEST_F(RomMetaDataTest, LoadingRomData_TryinToOpenNonExistingFile_Test)
{
    fs::path rom_path = resolve_path("assets/Bruh");

    auto [code, message] = rom_meta_data->LoadRomData(rom_path);

    EXPECT_EQ(code, Error::FILE_NOT_FOUND) << message.str() << std::endl << std::flush;
}
