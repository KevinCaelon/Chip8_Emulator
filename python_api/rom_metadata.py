import json
import hashlib
from pathlib import Path, PurePath

class RomMetaDataLookup:
    __currentDir = Path(__file__).parent.absolute()
    __rootDir = PurePath(__currentDir).parent


    def __init__(self, rom_file: str, tickrate: int = 1000):
        self.romFile: str = rom_file
        self.hash_path: PurePath = self.__resolvePath("database/sha1-hashes.json")
        self.program_file: PurePath = self.__resolvePath("database/programs.json")
        self.default_tickrate: int = tickrate


    def __resolvePath(self, path: str) -> PurePath:
        """Resolve the provided path"""

        rom_path = Path(path)
        if rom_path.is_absolute():
            return PurePath(rom_path)
        else:
            return PurePath(self.__rootDir, rom_path)


    def computeFileHash(self, file_path: PurePath, algorithm='sha1') -> str:
        """Compute the hash of a file using the specified algorithm."""

        hash_func = hashlib.new(algorithm)

        try:
            with open(file_path, 'rb') as file:
                # Read the file in chunks of 16 bytes
                while chunk := file.read(16):
                    hash_func.update(chunk)
        except FileNotFoundError:
            raise FileNotFoundError(f"File not found: {str(file_path)}")
        except IsADirectoryError:
            raise IsADirectoryError(f"Try to read a directory: {str(file_path)}")
        except PermissionError:
            raise PermissionError(f"Permission denied for file: {str(file_path)}")


        return hash_func.hexdigest()


    def __get_json_data(self, file_path: PurePath) -> dict:
        """Get JSON data from a file"""

        try:
            with open(file_path, 'r') as file:
                data: dict = json.load(file)
        except FileNotFoundError:
            raise FileNotFoundError(f"File not found: {str(file_path)}")
        except IsADirectoryError:
            raise IsADirectoryError(f"Try to read a directory: {str(file_path)}")
        except PermissionError:
            raise PermissionError(f"Permission denied for file: {str(file_path)}")

        return data


    def get_rom_metadata(self):
        """Get all the required rom's metadata"""

        # Opening hash file
        hashes_data = self.__get_json_data(self.hash_path)
        # Calculating hash
        rom_path: PurePath = self.__resolvePath(self.romFile)
        computed_hash = self.computeFileHash(rom_path)
        # Getting rom data
        rom_index = hashes_data.get(computed_hash)
        programs = self.__get_json_data(self.program_file)

        return self.__clean_program_data(programs[rom_index], computed_hash)


    def __clean_program_data(self, data: dict, calculated_hash: str) -> dict:
        """Clean the rom data in appropriate format"""

        cleaned_data: dict = {"title": data["title"], "description": data["description"], "release": data["release"]}

        rom: dict = data.get("roms").get(calculated_hash)
        if rom:
            cleaned_data["platforms"]: list[str] = rom.get("platforms")

            if rom.get("tickrate"):
                cleaned_data["tickrate"]: int = int(rom["tickrate"])
            else:
                cleaned_data["tickrate"]: int = self.default_tickrate

            if rom.get("colors"):
                if rom["colors"].get("pixels"):
                    cleaned_data["colors"]: list[str] = rom["colors"]["pixels"]

            if rom.get("quirkyPlatforms"):
                cleaned_data["quirkyPlatforms"] = rom["quirkyPlatforms"]
                pass

        return cleaned_data


if __name__ == "__main__":
    rmd = RomMetaDataLookup("Roms/tick.ch8")
    print(rmd.get_rom_metadata())