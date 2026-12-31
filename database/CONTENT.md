
# Content

The database consists of these JSON files, each with their own structure:
<!-- prettier-ignore -->
| JSON file |    Definition     | Description |
| --------- | ----------------- | ----------- |
| [`programs.json`](./programs.json) | [JSON schema](./schemas/programs.json) | Contains information about CHIP-8 programs and ROMs, like name, author, date of release, which different ROMs exist for the same program, what platforms those ROMs were written for, which keys are used and much more. |
| [`sha1-hashes.json`](./sha1-hashes.json) | [JSON schema](./schemas/sha1-hashes.json) | Contains a mapping of SHA1 hashes to indices in the `programs.json` file, for looking up a binary. |
| [`quirks.json`](./quirks.json) | [JSON schema](./schemas/quirks.json) | Contains a list of "quirks", which are differences in behaviour between different platforms. Platforms not only differ in features and instruction set, but also in the way the interpret the instructions. These differences are described in this file, and referenced in `platforms.json` (and sometimes in `programs.json`). |

[//]: # (| `platforms.json` | [JSON schema]&#40;./platforms.json&#41; | Contains a list of platforms that the programs in `programs.json` were written for. Each program lists which platforms it supports, which you can then look up in this file. |)

See the JSON schema definition files for detailed information on each field in
each file.