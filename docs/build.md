# Build

## Requirements

- C++17 compatible compiler (GCC 9+, Clang 10+, MSVC 2019+);
- CMake 3.16 or newer (required by the `vhlib*` submodules);
- submodules in `src/extmods/`:

  - `vhlibplatform` — <https://github.com/vigatron/vhlibplatform>;
  - `vhlibargs` — <https://github.com/vigatron/vhlibargs>;
  - `vhlibfsys` — <https://github.com/vigatron/vhlibfsys>.

If submodules are not yet added:

```bash
cd src/extmods
git submodule add https://github.com/vigatron/vhlibplatform
git submodule add https://github.com/vigatron/vhlibargs
git submodule add https://github.com/vigatron/vhlibfsys
cd ../..
```

## Configure and build

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
```

Result — `build/pushk2pre6splmr`.

## Run tests

```bash
python3 tests/test_all.py
```