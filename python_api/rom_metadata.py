import json
import hashlib
from pathlib import Path, PurePath
# import typing

class RomMetadataLookup:
    __currentDir = Path(__file__).parent.absolute()
    __rootDir = PurePath(__currentDir).parent

    def __init__(self, rom_file: str):
        self.romFile = rom_file

    def __resolvePath(self, path: str) -> PurePath:

        rom_path = Path(path)
        if rom_path.is_absolute():
            return PurePath(rom_path)
        else:
            return PurePath(self.__rootDir, rom_path)

    def computeFileHash(self, file_path: PurePath, algorithm='sha1') -> str:
        """Compute the hash of a file using the specified algorithm."""
        hash_func = hashlib.new(algorithm)

        with open(file_path, 'rb') as file:
            # Read the file in chunks of 16 bytes
            while chunk := file.read(16):
                hash_func.update(chunk)

        return hash_func.hexdigest()

    def get_metadata(self):
        # Opening hash file
        hash_path: PurePath = self.__resolvePath("database/sha1-hashes.json")

        with open(hash_path, 'r') as file:
            hashes: dict = json.load(file)

        # Calculating hash
        rom_path: PurePath = self.__resolvePath(self.romFile)

        calculated_hash = self.computeFileHash(rom_path)

        rom_index = hashes.get(calculated_hash)

        program_file: PurePath = self.__resolvePath("database/programs.json")
        with open(program_file, 'r') as file:
            programs = json.load(file)

        return self.__clean_data(programs[rom_index], calculated_hash)

    def __clean_data(self, data: dict, calculated_hash: str) -> dict:

        cleaned_data: dict = {"title": data["title"], "description": data["description"], "release": data["release"]}

        rom: dict = data.get("roms").get(calculated_hash)
        if rom:
            tickrate: int = int(rom.get("tickrate"))
            if tickrate > 0:
                cleaned_data["tickrate"] = tickrate

            colors: list[str] = rom.get("colors").get("pixels")
            if len(colors) > 0:
                cleaned_data["colors"] = colors

        return cleaned_data


tmp = RomMetadataLookup("Roms/dinorun.ch8")
print(tmp.get_metadata())