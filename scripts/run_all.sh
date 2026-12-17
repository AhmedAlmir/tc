#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
make clean all test
rm -rf data/synthetic
python3 scripts/generate_synthetic.py --out data/synthetic --seed 42
mkdir -p results
rm -f results/*.csv results/analysis/*.png results/analysis/*.csv
for f in data/synthetic/*.edges; do
  b="$(basename "$f" .edges)"
  ./benchmark "$f" > "results/${b}.csv"
done
python3 scripts/analyze_results.py
printf 'Completed. CSV files are in tc/results/.\n'
