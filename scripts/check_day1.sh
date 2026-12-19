#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
mkdir -p build/day1
compile() {
    g++ -std=c++17 -Wall -Wextra -pedantic -O2 -DNDEBUG -fopenmp -Iinclude "$@"
}
for unit in parser stats; do
    compile src/"$unit".cpp tests/test_"$unit".cpp -o build/day1/"$unit"
    build/day1/"$unit"
    echo "PASS $unit"
done
compile src/parser.cpp src/stats.cpp tests/test_day1.cpp -o build/day1/demo
build/day1/demo data/sample/demo.log
echo "PASS day1_demo"
if [[ $# -gt 0 ]]; then
    compile src/parser.cpp src/stats.cpp tools/check_events.cpp -o build/day1/check_events
    build/day1/check_events "$1"
fi
