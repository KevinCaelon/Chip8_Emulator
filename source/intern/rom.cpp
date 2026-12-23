//
// Created by kevin on 12/23/26.
//

#include "../rom.h"

#include <iostream>

RomMetaData::RomMetaData()
{
    py::scoped_interpreter guard{};
    py::module_::import("sys").attr("path").attr("insert")(0, ROM_METADATA_DIR);

    this->primaryColor = 0x00000000;
    this->secondaryColor = 0xFFFFFFFF;
    this->tickrate = 1000;
}

void RomMetaData::Load(const std::string& rom_path)
{

    // Calling function
    try
    {
        // Import Python module
        const py::object RomMetaDataLookup = py::module_::import("rom_metadata").attr("RomMetadataLookup")(rom_path);

        const py::dict result = RomMetaDataLookup.attr("get_metadata")().cast<py::dict>();

        this->title = result["title"].cast<std::string>();
        this->description = result["description"].cast<std::string>();

        if (result.contains("roms"))
        {
            const py::dict roms = result["roms"].cast<py::dict>();
            this->tickrate = roms.contains("tickrate") ? roms["tickrate"].cast<int>() : 1000;

            if (roms.contains("colors"))
            {
                const py::dict colors = roms["colors"].cast<py::dict>();

                if (colors.contains("pixels"))
                {
                    const py::list pixels = colors["pixels"].cast<py::list>();

                    const auto hex_base = pixels[0].cast<std::string>();
                    const auto hex_secondary = pixels[1].cast<std::string>();
                    this->primaryColor = (std::stoul(hex_base.substr(1), nullptr, 16) << 8) | 0xFF;
                    this->secondaryColor = (std::stoul(hex_secondary.substr(1), nullptr, 16) << 8) | 0xFF;;
                }
            }
        }

    }
    catch (py::error_already_set &e)
    {
        if (e.matches(PyExc_FileNotFoundError)) {
            std::cout << "File not found: " << e.what() << "\n";
        } else if (e.matches(PyExc_PermissionError)) {
            std::cout << e.what() << "found but not accessible\n";
        } else {
            throw;
        }
    }
}
