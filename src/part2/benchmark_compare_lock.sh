#!/bin/bash

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT_DIR="$(cd "${SCRIPT_DIR}/../.." && pwd)"
cd "${ROOT_DIR}" || exit 1

make -s compare_lock 2>>error.log

mkdir -p tmp results

THREADS="1 2 4 8 16 32"

# ==========================================
# 1. Benchmark compare_lock (TAS)
# ==========================================
CSV_TAS="results/compare_lock_tas.csv"
echo "1t,2t,4t,8t,16t,32t" > "$CSV_TAS"

echo "[+] Benchmark compare_lock (TAS)..."
for run in 1 2 3 4 5; do
    first=true
    for n in $THREADS; do
        if [ "$first" = true ]; then first=false; else echo -n "," >> "$CSV_TAS"; fi
        /usr/bin/time -f "%e" -o tmp/perf ./compare_lock "$n" tas >/dev/null 2>>error.log
        tr -d '\n' < tmp/perf >> "$CSV_TAS"
    done
    echo "" >> "$CSV_TAS"
done
cat "$CSV_TAS"

# ==========================================
# 2. Benchmark compare_lock (TATAS)
# ==========================================
CSV_TATAS="results/compare_lock_tatas.csv"
echo "1t,2t,4t,8t,16t,32t" > "$CSV_TATAS"

echo "[+] Benchmark compare_lock (TATAS)..."
for run in 1 2 3 4 5; do
    first=true
    for n in $THREADS; do
        if [ "$first" = true ]; then first=false; else echo -n "," >> "$CSV_TATAS"; fi
        /usr/bin/time -f "%e" -o tmp/perf ./compare_lock "$n" tatas >/dev/null 2>>error.log
        tr -d '\n' < tmp/perf >> "$CSV_TATAS"
    done
    echo "" >> "$CSV_TATAS"
done
cat "$CSV_TATAS"
