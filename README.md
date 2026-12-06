# pushk2pre6splmr — Split and Merge Binary File

[![C++](https://img.shields.io/badge/C%2B%2B-17-blue.svg)](https://isocpp.org/)
[![CMake](https://img.shields.io/badge/CMake-3.16-green.svg)](https://cmake.org/)
[![License](https://img.shields.io/badge/License-MIT-yellowgreen.svg)](https://opensource.org/licenses/MIT)
[![Version](https://img.shields.io/badge/Version-0.1.0-blue.svg)](https://github.com/vigatron/pushk2pre6splmr/releases)
[![Author](https://img.shields.io/badge/Author-Viktor%20Glebov-blue.svg)](https://github.com/vigatron)
[![Date](https://img.shields.io/badge/Date-2026-blue.svg)](https://github.com/vigatron/pushk2pre6splmr)

**Filter name** `pushk2pre6splmr`

**Author** Viktor Glebov / V01G04A81

**Version** 0.1.0

---

## Description

`pushk2pre6splmr` — a C++17 utility that splits a binary file into consecutive
parts and reassembles them back into the original file without data loss.

The utility has two modes of operation:

- **split** — splits a single input file into parts of given sizes. Parts are
  written as `<file name>.vhpart0`, `.vhpart1`, … into the target folder;

- **merge** — reconstructs the original file from the parts (reverse operation).

Main invariant:

```
sum(part sizes) == input file size
```

The original file is restored byte-for-byte from the parts.

## Command line parameters

| Parameter | Mode | Description |
| --- | --- | --- |
| `-split` | split | split mode (required) |
| `-merge` | merge | merge mode (required) |
| `-splitfile <file>` | split | input file (required in split) |
| `-splitfolder <dir>` | split | output folder for parts (required in split) |
| `-splitarr <sizes>` | split | dot-separated part sizes in bytes (required in split) |
| `-mergefile <file>` | merge | output file (required in merge) |
| `-mergefolder <dir>` | merge | folder with parts (required in merge) |
| `-mergecount <n>` | merge | number of parts to merge (required in merge) |
| `-v`, `--version` | both | print version and exit |
| `-h`, `--help` | both | print help and exit |

Behavior:

- no arguments — prints usage (including the version) and returns 0;
- `-v`/`--version` prints the version and returns 0;
- `-h`/`--help` prints usage and returns 0;
- without `-split`/`-merge` — error `mode not specified, use -split or -merge`, returns 1;
- in split mode a size sum that differs from the input size is an error, returns 1;
- in merge mode a missing part or a wrong `-mergecount` is an error, returns 1.

### Examples

Split a file into parts (split):

```bash
./build/pushk2pre6splmr -split -splitfile data/example.bin -splitfolder results/parts -splitarr 500.300.224
```

For a 1024-byte `example.bin` this produces in `results/parts`:

- `example.bin.vhpart0` — 500 bytes;
- `example.bin.vhpart1` — 300 bytes;
- `example.bin.vhpart2` — 224 bytes.

Reconstruct the file from parts (merge):

```bash
./build/pushk2pre6splmr -merge -mergefile results/example.bin -mergefolder results/parts -mergecount 3
```

## Part naming

Parts are named `<file name>.vhpart<n>`, with `n` starting at `0`:

- 3 parts → indices `0, 1, 2`;
- 4 parts → indices `0, 1, 2, 3`.

In split mode the base name is the `splitfile` name; in merge mode it is the
`mergefile` name (if no such part exists, the base is taken from the single
`*.vhpart0` set found in the folder).

## External Dependencies

External libraries are provided as `submodules` in `src/extmods`:

| Library | Version | Link |
| --- | --- | --- |
| vhlibplatform | 0.5.0 | <https://github.com/vigatron/vhlibplatform> |
| vhlibargs | 0.2.1 | <https://github.com/vigatron/vhlibargs> |
| vhlibfsys | 0.1.4 | <https://github.com/vigatron/vhlibfsys> |

## Build

See [docs/build.md](docs/build.md).

## Testing

Tests are written in Python 3 and live in `tests`:

```bash
# Split tests: split data/exolon_zone_004.scr into results/parts and verify
python3 tests/test_split.py

# Merge tests: glue results/parts into results/restored.scr
python3 tests/test_merge.py

# Run split first, then merge
python3 tests/test_all.py
```

The split test uses `data/exolon_zone_004.scr` with parts `2048.2048.2048.768`
in `results/parts`. The merge test restores `results/restored.scr` from those
parts and checks it byte-for-byte against the original.

## License

Project code is distributed under the **MIT License**. See [LICENSE](LICENSE).

---

(C) 2026 Viktor Glebov / V01G04A81