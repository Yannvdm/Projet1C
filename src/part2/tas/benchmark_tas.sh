#!/bin/bash

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT_DIR="$(cd "${SCRIPT_DIR}/../../.." && pwd)"
cd "${ROOT_DIR}" || exit 1

make -s philosophes_tas producer_consumer_tas reader_writer_tas 2>>error.log

mkdir -p tmp results

THREADS="2 4 8 16 32"

# ==========================================
# 1. Benchmark Philosophes (TAS)
# ==========================================
CSV_PHILO="results/philosophes_tas.csv"
echo "2p,4p,8p,16p,32p" > "$CSV_PHILO"

echo "[+] Benchmark Philosophes (TAS)..."
for run in 1 2 3 4 5; do
    first=true
    for n in $THREADS; do
        if [ "$first" = true ]; then first=false; else echo -n "," >> "$CSV_PHILO"; fi
        /usr/bin/time -f "%e" -o tmp/perf ./philosophes_tas "$n" >/dev/null 2>>error.log
        tr -d '\n' < tmp/perf >> "$CSV_PHILO"
    done
    echo "" >> "$CSV_PHILO"
done
cat "$CSV_PHILO"

# ==========================================
# 2. Benchmark Producteurs / Consommateurs (TAS)
# ==========================================
CSV_PC="results/producer_consumer_tas.csv"
echo "2t,4t,8t,16t,32t" > "$CSV_PC"

echo "[+] Benchmark Producteurs/Consommateurs (TAS)..."
for run in 1 2 3 4 5; do
    first=true
    for total in $THREADS; do
        half=$((total / 2))
        if [ "$first" = true ]; then first=false; else echo -n "," >> "$CSV_PC"; fi
        /usr/bin/time -f "%e" -o tmp/perf ./producer_consumer_tas "$half" "$half" >/dev/null 2>>error.log
        tr -d '\n' < tmp/perf >> "$CSV_PC"
    done
    echo "" >> "$CSV_PC"
done
cat "$CSV_PC"

# ==========================================
# 3. Benchmark Lecteurs / Écrivains (TAS)
# ==========================================
CSV_RW="results/reader_writer_tas.csv"
echo "2t,4t,8t,16t,32t" > "$CSV_RW"

echo "[+] Benchmark Lecteurs/Écrivains (TAS)..."
for run in 1 2 3 4 5; do
    first=true
    for total in $THREADS; do
        half=$((total / 2))
        if [ "$first" = true ]; then first=false; else echo -n "," >> "$CSV_RW"; fi
        /usr/bin/time -f "%e" -o tmp/perf ./reader_writer_tas "$half" "$half" >/dev/null 2>>error.log
        tr -d '\n' < tmp/perf >> "$CSV_RW"
    done
    echo "" >> "$CSV_RW"
done
cat "$CSV_RW"
