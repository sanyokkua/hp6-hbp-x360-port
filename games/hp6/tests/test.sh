#!/bin/bash
# SPDX-License-Identifier: MIT
# Copyright (c) 2026 sanyokkua and contributors
# This game's own unit tests.   games/hp6/tests/test.sh [folder for the programs]
set -euo pipefail
here="$(cd "$(dirname "$0")" && pwd)"; out="${1:-$(mktemp -d)}"; mkdir -p "$out"
clang++ -std=c++20 -O1 -Wall -Wextra -Werror "$here/picture_step_test.cpp" -o "$out/picture_step_test"
"$out/picture_step_test"
clang++ -std=c++20 -O1 -g -fsanitize=address,undefined -Wall -Wextra -Werror "$here/shaders_test.cpp" "$here/../package.cpp" -o "$out/shaders_test"
"$out/shaders_test" "$out/test.big"
