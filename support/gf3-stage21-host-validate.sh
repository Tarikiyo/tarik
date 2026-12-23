#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")" && pwd)"
BUILD="$(mktemp -d)"
trap 'rm -rf "$BUILD"' EXIT
rm -f /tmp/gf3_stage21_plant_test.txt /tmp/gf3_stage21_market_test.txt /tmp/gf3farm_preview.rgba
ASSETS="$ROOT/romfs/assets/800x480"
"${CXX:-g++}" -std=c++17 -O2 -Wall -Wextra -Werror -DGF3_HOST_TEST \
  -DGF3_ASSET_ROOT='"'$ASSETS'"' \
  -I"$ROOT/host_sdk" -I"$ROOT/source" \
  "$ROOT/source/main.cpp" "$ROOT/source/gf3_bsprite.cpp" "$ROOT/source/gf3_pack_reader.cpp" \
  -o "$BUILD/gf3_stage21_host_test"
"$BUILD/gf3_stage21_host_test"
test -s /tmp/gf3farm_preview.rgba
test "$(stat -c%s /tmp/gf3farm_preview.rgba)" -eq 3686400
test -s /tmp/gf3_stage21_plant_test.txt
grep -q 'plantings=1' /tmp/gf3_stage21_plant_test.txt
grep -q 'animalMask=1' /tmp/gf3_stage21_plant_test.txt
grep -q 'animalFedMask=1' /tmp/gf3_stage21_plant_test.txt
grep -q 'screen=0' /tmp/gf3_stage21_plant_test.txt
