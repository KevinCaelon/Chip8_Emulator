from pathlib import Path, PurePath

from python_api.rom_metadata import RomMetaDataLookup
import pytest

class TestClass:

    @pytest.fixture
    def rom_meta_data_lookup(self):
        rmdl = RomMetaDataLookup("test/python/assets/tick.ch8")
        return rmdl

    @pytest.fixture
    def result(self):
        result: dict = {
          "title": "Tick",
          "description": "Rhythm one button game for Chip-8",
          "release": "2026-08-11",
          "platforms": ["modernChip8"],
          "tickrate": 12,
          "colors": ["#1e1e1e", "#7bff00"]
        }

        return result

    def test_compute_file_hash(self, rom_meta_data_lookup):

        rom_path = Path(__file__).parent / "assets" / "tick.ch8"
        assert rom_meta_data_lookup.computeFileHash(rom_path) == "3d81c0462c722c2d8a79f6e1b571e9aa21d36b1f"

        with pytest.raises(FileNotFoundError):
            rom_path = Path(__file__).parent / "assets" / "Tetri"
            rom_meta_data_lookup.computeFileHash(rom_path)

        with pytest.raises(IsADirectoryError):
            rom_path = Path(__file__).parent / "assets"
            rom_meta_data_lookup.computeFileHash(rom_path)


    def test_resolve_path(self, rom_meta_data_lookup):

        rom_path = "test/python/assets/tick.ch8"
        assert rom_meta_data_lookup._RomMetaDataLookup__resolvePath(rom_path) == PurePath( Path(__file__).parent, "assets", "tick.ch8")


    def test_get_rom_metadata(self, rom_meta_data_lookup, result):

        assert rom_meta_data_lookup.get_rom_metadata() == result


    def test_get_json_data(self, rom_meta_data_lookup, result):

        file_path: PurePath = Path(__file__).parent / "assets" / "dummy.json"
        assert rom_meta_data_lookup._RomMetaDataLookup__get_json_data(file_path) == result

        with pytest.raises(FileNotFoundError):
            file_path = Path(__file__).parent / "assets" / "file.json"
            rom_meta_data_lookup._RomMetaDataLookup__get_json_data(file_path)

        with pytest.raises(IsADirectoryError):
            file_path = Path(__file__).parent / "assets"
            rom_meta_data_lookup._RomMetaDataLookup__get_json_data(file_path)



    def test_clean_program_data(self, rom_meta_data_lookup, result):

        rom_data:dict = {
            "title": "Tick",
            "description": "Rhythm one button game for Chip-8",
            "release": "2026-08-11",
            "authors": ["StanislavDidus"],
            "images": ["recording.gif"],
            "roms": {
              "3d81c0462c722c2d8a79f6e1b571e9aa21d36b1f": {
                "file": "tick.ch8",
                "platforms": ["modernChip8"],
                "tickrate": 12,
                "touchInputMode": "none",
                "fontStyle": "octo",
                "colors": {
                  "pixels": ["#1e1e1e", "#7bff00"],
                  "buzzer": "#000000",
                  "silence": "#000000"
                },
                "keys": {
                  "a": 10
                }
              }
            }
          }

        calculated_hash = "3d81c0462c722c2d8a79f6e1b571e9aa21d36b1f"
        assert rom_meta_data_lookup._RomMetaDataLookup__clean_program_data(rom_data, calculated_hash) == result