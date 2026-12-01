#!/bin/bash
# benchmark_tatas.sh
# Tâche 2.5 : Benchmark des 3 programmes avec spinlock TATAS
#
# Mêmes configurations qu'en partie 1, pour comparer POSIX vs TAS vs TATAS.
# Résultats : results/philosophes_tatas.csv, results/producer_consumer_tatas.csv,
#             results/reader_writer_tatas.csv

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT_DIR="$(cd "${SCRIPT_DIR}/../../.." && pwd)"
cd "${ROOT_DIR}" || exit 1

make -s philosophes_tatas producer_consumer_tatas reader_writer_tatas 2>>error.log

mkdir -p tmp results

THREADS="2 4 8 16 32"

# ==========================================
# Philosophes TATAS
# ==========================================
CSV="results/philosophes_tatas.csv"
echo "2p,4p,8p,16p,32p" > "$CSV"

echo "[+] Benchmark Philosophes (TATAS)..."
for run in 1 2 3 4 5; do
    first=true
    for n in $THREADS; do
        if [ "$first" = true ]; then first=false; else echo -n "," >> "$CSV"; fi
        /usr/bin/time -f "%e" -o tmp/perf ./philosophes_tatas "$n" >/dev/null 2>>error.log
        tr -d '\n' < tmp/perf >> "$CSV"
    done
    echo "" >> "$CSV"
done

# ==========================================
# Producteurs/Consommateurs TATAS
# ==========================================
CSV="results/producer_consumer_tatas.csv"
echo "2t,4t,8t,16t,32t" > "$CSV"

echo "[+] Benchmark Producteurs/Consommateurs (TATAS)..."
for run in 1 2 3 4 5; do
    first=true
    for total in $THREADS; do
        half=$((total / 2))
        if [ "$first" = true ]; then first=false; else echo -n "," >> "$CSV"; fi
        /usr/bin/time -f "%e" -o tmp/perf ./producer_consumer_tatas "$half" "$half" >/dev/null 2>>error.log
        tr -d '\n' < tmp/perf >> "$CSV"
    done
    echo "" >> "$CSV"
done

# ==========================================
# Lecteurs/Écrivains TATAS
# ==========================================
CSV="results/reader_writer_tatas.csv"
echo "2t,4t,8t,16t,32t" > "$CSV"

echo "[+] Benchmark Lecteurs/Écrivains (TATAS)..."
for run in 1 2 3 4 5; do
    first=true
    for total in $THREADS; do
        half=$((total / 2))
        if [ "$first" = true ]; then first=false; else echo -n "," >> "$CSV"; fi
        /usr/bin/time -f "%e" -o tmp/perf ./reader_writer_tatas "$half" "$half" >/dev/null 2>>error.log
        tr -d '\n' < tmp/perf >> "$CSV"
    done
    echo "" >> "$CSV"
done

echo "[+] Terminé. Résultats dans results/"
