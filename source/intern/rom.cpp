//
// Created by kevin on 12/23/26.
//

#include "../rom.h"

#include <iostream>

RomMetaData::RomMetaData()
{
    this->primaryColor = 0x00000000;
    this->secondaryColor = 0xFFFFFFFF;
    this->tickrate = 1000;
}

void RomMetaData::Load(const std::string rom_path)
{
    py::scoped_interpreter guard{};
    py::module_::import("sys").attr("path").attr("insert")(0, ROM_METADATA_DIR);

    // Calling function
    try
    {
        const py::object RomMetaDataLookup = py::module_::import("rom_metadata").attr("RomMetaDataLookup")(rom_path);

        const auto result = RomMetaDataLookup.attr("get_metadata")().cast<py::dict>();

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
