#include "../rom.h"

#include <iostream>

RomMetaData::RomMetaData()
{
    this->primaryColor = 0x000000'00;
    this->secondaryColor = 0xFFFFFF'FF;
    this->tickrate = 1000;
}

Error::Emulator_Error RomMetaData::LoadRomData(const std::string& rom_path)
{
    Error::Emulator_Error error{};

    py::scoped_interpreter guard{};

    try
    {
        py::module_::import("sys").attr("path").attr("insert")(0, ROM_METADATA_DIR);

        const py::object RomMetaDataLookup = py::module_::import("rom_metadata").attr("RomMetaDataLookup")(rom_path);

        const auto result = RomMetaDataLookup.attr("get_rom_metadata")().cast<py::dict>();

        this->title = result["title"].cast<std::string>();
        this->description = result["description"].cast<std::string>();
        this->tickrate = result["tickrate"].cast<uint32_t>();

        if (result.contains("colors"))
        {
            const auto colors = result["colors"].cast<py::list>();

            const auto hex_base = colors[0].cast<std::string>();
            const auto hex_secondary = colors[1].cast<std::string>();
            this->primaryColor = (std::stoul(hex_base.substr(1), nullptr, 16) << 8) | 0xFF;
            this->secondaryColor = (std::stoul(hex_secondary.substr(1), nullptr, 16) << 8) | 0xFF;;
        }

        auto supported_platforms = result["platforms"].cast<py::list>();

        // Get all the supported platform for the rom
        for (py::handle supported_platform : supported_platforms)
        {
            this->platforms.push_back(supported_platform.cast<std::string>());
        }

        if (auto [code, message] = LoadPlatformQuirk(); (code & Error::FAILURE) != 0)
        {
            error.message << message.str();
            error.code = code;
            return error;
        }


        if (result.contains("quirkyPlatforms"))
        {
            if (result["quirkyPlatforms"].contains(this->currentPlatform))
            {
                auto rom_quirks = result["quirkyPlatforms"][this->currentPlatform.c_str()].cast<py::dict>();
                int i = 0;
                for (const auto& [id, default_behaviour]: this->quirks)
                {
                    if (rom_quirks.contains(id))
                    {
                        this->quirks[i].default_behaviour = rom_quirks[id.c_str()].cast<py::bool_>() ;
                    }
                    ++i;
                }
            }
        }

    }
    catch (py::error_already_set &e)
    {
        if (e.matches(PyExc_FileNotFoundError)) {
            error.message << "File not found: " << rom_path;
            error.code = Error::FILE_NOT_FOUND;
        } else if (e.matches(PyExc_PermissionError)) {
            error.message << "Permission denied cannot open file: " << rom_path;
            error.code = Error::PERMISSION_DENIED;
        } else if (e.matches(PyExc_IsADirectoryError))
        {
            error.message << "Trying to open a directory: " << rom_path.c_str();
            error.code = Error::Is_A_DIRECTORY;
        }
        else {
            error.message << "Error inside python module: " << e.what();
            error.code = Error::PYTHON_ERROR;
        }

        return error;
    }
    catch (const std::exception &e)
    {
        // Handling Other c++ errors
        error.message << "Caught exception: " << e.what();
        error.code = Error::FAILURE;
        return error;
    }

    error.message << "Loaded rom's metadata successfully";
    error.code = Error::SUCCESS;
    return error;
}


/**
 * Load rom specific platform quirks and set current platform
 */
Error::Emulator_Error RomMetaData::LoadPlatformQuirk()
{
    Error::Emulator_Error error{};
    error.message << "Successfully loaded quirks for the current platform.";
    error.code = Error::SUCCESS;

    for ( const std::string& platform : this->platforms)
    {

        if (platform == "originalChip8")
        {
            this->quirks[0].default_behaviour = false;
            this->quirks[1].default_behaviour = false;
            this->quirks[2].default_behaviour = false;
            this->quirks[3].default_behaviour = false;
            this->quirks[4].default_behaviour = false;
            this->quirks[5].default_behaviour = true;
            this->quirks[6].default_behaviour = true;

            setCurrentPlatform(platform);
            return error;
        }

        if (platform == "modernChip8")
        {
            setCurrentPlatform(platform);
            return error;
        }
    }

    error.message.str("");
    error.message.clear();
    error.message << "Platform is not supported by this emulator";
    error.code = Error::FAILURE;
    return error;
}


/**
 * Sets the current platform
 * @param platform string representation of emulator platform
 */
void RomMetaData::setCurrentPlatform(const std::string& platform)
{
    this->currentPlatform = platform;
}


/**
 * Copy loaded quirks to the destination
 * @param dest_quirks Destination to where copy
 */
void RomMetaData::CopyQuirk(QUIRK dest_quirks[])
{
    const u_long size = std::size(this->quirks);
    std::copy_n(this->quirks, size, dest_quirks);
}