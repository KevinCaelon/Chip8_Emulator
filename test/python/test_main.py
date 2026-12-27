from pathlib import Path, PurePath

from python_api.rom_metadata import RomMetaDataLookup
import pytest

class TestClass:

    @pytest.fixture
    def rom_meta_data_lookup(self):
        rmdl = RomMetaDataLookup("test/python/assets/Tetris.ch8")
        return rmdl

    def test_computeHashFileHash(self, rom_meta_data_lookup):
        rom_path = Path(__file__).parent / "assets" / "Tetris.ch8"
        assert rom_meta_data_lookup.computeFileHash(rom_path) == "5f518084744bf3cb8733f6e5454dfd1634320563"

        with pytest.raises(FileNotFoundError):
            rom_path = Path(__file__).parent / "assets" / "Tetri"
            rom_meta_data_lookup.computeFileHash(rom_path)

        with pytest.raises(IsADirectoryError):
            rom_path = Path(__file__).parent / "assets"
            rom_meta_data_lookup.computeFileHash(rom_path)


    def test_resolvePath(self, rom_meta_data_lookup):
        rom_path = "test/python/assets/Tetris.ch8"

        assert rom_meta_data_lookup._RomMetaDataLookup__resolvePath(rom_path) == PurePath( Path(__file__).parent, "assets", "Tetris.ch8")

    def test_get_rom_metadata(self, rom_meta_data_lookup):
        result:dict = {'title': 'Tetris', 'description': '                               TETRIS\n                          by Fran Dachille\n\nThis is my first release of the famous Tetris game on the HP48S. I was\ninspired by the lack enjoyable games for our favorite handheld.  [Not since the\nGoodies Disks have been available!  -jkh-]  This game, though it lacks some of\nthe whistles and bangs of fancy versions, performs on par with quality arcade\nversions (nota bene -> SPEED).  At my college, every person who picks up my\ncalculator is immediately hooked for hours.\n\nThis version is written for the CHIP48 game interpreter (c)\ncopyright 1990 Andreas Gustafsson.  \n\nThe 4 key is left rotate, 5 - left move, 6 - right move, 1\n- drop, ENTER - restart, DROP - end.  After every 5 lines, the speed\nincreases slightly and peaks at 45 lines.\n\nThere is room for improvement in this version.  Notably, background\npictures, a pause key (for now, hold ON), two rotate keys, various\nstarting skill levels, a B version which starts with randomn blocks,\nfinishing graphics, and high scores, just to name a few.\n\nIn order for improvements, I need to know if there is reasonable\ndemand.  If this game is worth playing for hours upon hours, please let\nme know.  If you wish to support the improvements, want future versions,\nand want to see other games ported to the HP48S, send $5.00 to:\n\n          FRAN DACHILLE\n          WEBB INSTITUTE\n          GLEN COVE, NY 11542\n\n', 'release': '1991', 'platforms': ['chip48', 'originalChip8', 'modernChip8'], 'tickrate': 1000}
        assert rom_meta_data_lookup.get_rom_metadata() <= result