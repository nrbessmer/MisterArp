#!/bin/bash
# Re-measure and re-match the preset levels (needs build-test configured with -DMA_TESTS=ON).  Usage: tools/run_levels.sh <scratch dir>
set -e
cd "$(dirname "$0")/.."
S=${1:?scratch dir}; mkdir -p "$S"
G=build-test/MAGolden_artefacts/Release/MAGolden
rm -f tools/preset_volumes.json
printf '#pragma once\nnamespace MALevels { inline float trimDb (int) { return 0.0f; } }\n' > Source/PresetLevels.h
for pass in 1 2 3; do
  python3 -I tools/build_presets.py
  cmake --build build-test --config Release --target MAGolden -j8 > /dev/null
  $G "$S/m_off_$pass.csv" > /dev/null
  python3 -I tools/level_match.py bake "$S/m_off_$pass.csv"
done
python3 -I tools/build_presets.py
cmake --build build-test --config Release --target MAGolden -j8 > /dev/null
$G "$S/m_pro.csv" --pro > /dev/null
python3 -I tools/level_match.py table "$S/m_pro.csv"
cmake --build build-test --config Release --target MAGolden -j8 > /dev/null
$G "$S/m_off_final.csv" > /dev/null
$G "$S/m_pro_final.csv" --pro > /dev/null
echo levels done
