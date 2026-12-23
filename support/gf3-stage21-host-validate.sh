#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")" && pwd)"
BUILD="$(mktemp -d)"
trap 'rm -rf "$BUILD"' EXIT
rm -f /tmp/gf3_stage21_plant_test.txt /tmp/gf3farm_preview.rgba
ASSETS="$ROOT/romfs/assets/800x480"
"${CXX:-g++}" -std=c++17 -O2 -Wall -Wextra -Werror -DGF3_HOST_TEST \
  -DGF3_ASSET_ROOT='"'$ASSETS'"' \
  -I"$ROOT/host_sdk" -I"$ROOT/source" \
  "$ROOT/source/main.cpp" "$ROOT/source/gf3_bsprite.cpp" "$ROOT/source/gf3_pack_reader.cpp" \
  -o "$BUILD/gf3_stage21_host_test"
"$BUILD/gf3_stage21_host_test"
test -s /tmp/gf3farm_preview.rgba || { echo "FAIL: no preview framebuffer"; exit 1; }
test "$(stat -c%s /tmp/gf3farm_preview.rgba)" -eq 3686400 || { echo "FAIL: wrong preview framebuffer size"; exit 1; }
test -s /tmp/gf3_stage21_plant_test.txt || { echo "FAIL: gameplay summary was not written"; exit 1; }
echo "Host gameplay regression:"
cat /tmp/gf3_stage21_plant_test.txt
grep -q 'plantings=1' /tmp/gf3_stage21_plant_test.txt || { echo "FAIL: planting/drag sequence"; exit 1; }
grep -q 'animalMask=1' /tmp/gf3_stage21_plant_test.txt || { echo "FAIL: market animal purchase"; exit 1; }
grep -q 'animalFedMask=1' /tmp/gf3_stage21_plant_test.txt || { echo "FAIL: animal feed touch"; exit 1; }
grep -q 'screen=0' /tmp/gf3_stage21_plant_test.txt || { echo "FAIL: market close/navigation"; exit 1; }
echo "PASS: touch planting, watering, market, animal purchase and animal care"
