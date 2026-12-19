#!/bin/bash
# Level-match only the presets listed in <names file> (one per line), leaving every released preset's volume as it was.
# Usage: tools/run_levels_new.sh <scratch dir> <names file>      (needs build-test configured with -DMA_TESTS=ON)
set -e
cd "$(dirname "$0")/.."
S=${1:?scratch dir}; N=${2:?names file}; mkdir -p "$S"
G=build-test/MAGolden_artefacts/Release/MAGolden
for pass in 1 2 3; do
  python3 -I tools/build_presets.py
  cmake --build build-test --config Release --target MAGolden -j8 > /dev/null
  $G "$S/m_off_$pass.csv" > /dev/null
  python3 -I tools/level_match.py bake "$S/m_off_$pass.csv" "$N"
done
python3 -I tools/build_presets.py
cmake --build build-test --config Release --target MAGolden -j8 > /dev/null
$G "$S/m_pro.csv" --pro > /dev/null
python3 -I tools/level_match.py table "$S/m_pro.csv"
cmake --build build-test --config Release --target MAGolden -j8 > /dev/null
$G "$S/m_off_final.csv" > /dev/null
$G "$S/m_pro_final.csv" --pro > /dev/null
echo levels done
