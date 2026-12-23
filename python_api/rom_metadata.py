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
        return PurePath(self.__rootDir, path)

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

        return programs[rom_index]

