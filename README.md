# vampirec

Clone de Vampire Survivors en C puro con raylib.

## Build

```sh
cmake -S . -B build
cmake --build build
./build/vampirec
```

CMake copies `assets/` next to the executable on every build, and the game loads them from there, so it runs from any directory.

## Controls

WASD / arrows to move, P or ESC to pause, ENTER to confirm.

## Assets

- Sprites: *Survivors Starter Kit* by Sneznyj 3D (`assets/license.txt`). Only the files the game uses are kept.
- Font: Departure Mono by Helena Zhang (SIL Open Font License). Load it at 14px and draw at multiples of 14 to keep it crisp.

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
