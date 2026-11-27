# vampirec

Clone de Vampire Survivors en C puro con raylib.

## Build

```sh
cmake -S . -B build
cmake --build build
./build/vampirec
```

## Format

Requires [clang-format](https://clang.llvm.org/docs/ClangFormat.html) (`brew install clang-format`).

```sh
# Format in place
cmake --build build --target format
# or, without CMake:
scripts/format.sh

# Check only (fails if anything would change)
cmake --build build --target format-check
scripts/format.sh --check
