#!/bin/bash
# experiments.sh — Script principal INGInious
# Lance toutes les expériences de la partie 1 et de la partie 2.

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "${SCRIPT_DIR}" || exit 1

echo "===== Compilation ====="
make -s all 2>error.log

echo "===== Partie 1 : Primitives POSIX ====="
bash src/part1/benchmark_part1.sh

echo "===== Partie 2 : Verrous TAS ====="
bash src/part2/tas/benchmark_tas.sh

echo "===== Partie 2 : Verrous TATAS ====="
bash src/part2/tatas/benchmark_tatas.sh

echo "===== Partie 2 : Comparaison TAS vs TATAS ====="
bash src/part2/benchmark_compare_lock.sh

echo "===== Génération des graphiques ====="
python3 graphes/generate_plot.py

echo "===== Terminé ====="
