#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
build=$(mktemp -d)
trap 'rm -f "$build/bench"; rmdir "$build"' EXIT
"${CXX:-c++}" -std=c++17 -Wall -Wextra -Werror -Itests tests/bench.cpp -o "$build/bench"
for scenario in idle right-edge left-edge regrip left-drop timeout stop; do
    "$build/bench" "$scenario"
    printf 'ok  %s\n' "$scenario"
done
