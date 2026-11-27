#!/usr/bin/env bash
#
# Format (or check) all C sources of vampirec with clang-format.
#
# Usage:
#   scripts/format.sh            # format in place
#   scripts/format.sh --check    # fail if any file would change (CI-friendly)
#
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$ROOT_DIR"

if ! command -v clang-format >/dev/null 2>&1; then
    echo "error: clang-format not found. Install it first:" >&2
    echo "  brew install clang-format   # macOS" >&2
    echo "  sudo apt install clang-format  # Debian/Ubuntu" >&2
    exit 127
fi

# Collect source files (keep in sync with CMakeLists.txt).
FILES=()
while IFS= read -r f; do
    FILES+=("$f")
done < <(find src include -type f \( -name '*.c' -o -name '*.h' \) | sort)

if [ "${1:-}" = "--check" ]; then
    echo "Checking formatting of ${#FILES[@]} files..."
    clang-format --dry-run --Werror "${FILES[@]}"
    echo "All files are correctly formatted."
else
    echo "Formatting ${#FILES[@]} files..."
    clang-format -i "${FILES[@]}"
    echo "Done."
fi
