from pathlib import Path, PurePath

from python_api.rom_metadata import RomMetaDataLookup
import pytest

class TestClass:

    @pytest.fixture
    def rom_meta_data_lookup(self):
        rmdl = RomMetaDataLookup("test/python/assets/tick.ch8")
        return rmdl

    def test_computeHashFileHash(self, rom_meta_data_lookup):
        rom_path = Path(__file__).parent / "assets" / "tick.ch8"
        assert rom_meta_data_lookup.computeFileHash(rom_path) == "3d81c0462c722c2d8a79f6e1b571e9aa21d36b1f"

        with pytest.raises(FileNotFoundError):
            rom_path = Path(__file__).parent / "assets" / "Tetri"
            rom_meta_data_lookup.computeFileHash(rom_path)

        with pytest.raises(IsADirectoryError):
            rom_path = Path(__file__).parent / "assets"
            rom_meta_data_lookup.computeFileHash(rom_path)


    def test_resolvePath(self, rom_meta_data_lookup):
        rom_path = "test/python/assets/tick.ch8"

        assert rom_meta_data_lookup._RomMetaDataLookup__resolvePath(rom_path) == PurePath( Path(__file__).parent, "assets", "tick.ch8")


    def test_get_rom_metadata(self, rom_meta_data_lookup):
        result: dict = {
          "title": "Tick",
          "description": "Rhythm one button game for Chip-8",
          "release": "2026-08-11",
          "platforms": ["modernChip8"],
          "tickrate": 12,
          "colors": ["#1e1e1e", "#7bff00"]
        }
        assert rom_meta_data_lookup.get_rom_metadata() == result


    def test_get_json_data(self, rom_meta_data_lookup):
        result: dict = {
          "title": "Tick",
          "description": "Rhythm one button game for Chip-8",
          "release": "2026-08-11",
          "platforms": ["modernChip8"],
          "tickrate": 12,
          "colors": ["#1e1e1e", "#7bff00"]
        }
        file_path: PurePath = Path(__file__).parent / "assets" / "dummy.json"
        assert rom_meta_data_lookup._RomMetaDataLookup__get_json_data(file_path) == result