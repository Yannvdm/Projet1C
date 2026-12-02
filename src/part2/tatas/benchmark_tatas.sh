#!/bin/bash

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT_DIR="$(cd "${SCRIPT_DIR}/../../.." && pwd)"
cd "${ROOT_DIR}" || exit 1

make -s philosophes_tatas producer_consumer_tatas reader_writer_tatas 2>>error.log

mkdir -p tmp

THREADS="2 4 8 16 32"

# ==========================================
# 1. Benchmark Philosophes (TATAS)
# ==========================================
echo "=== Philosophes (TATAS) ==="
echo "2p,4p,8p,16p,32p"

for run in 1 2 3 4 5; do
    first=true
    for n in $THREADS; do
        if [ "$first" = true ]; then first=false; else echo -n ","; fi
        /usr/bin/time -f "%e" -o tmp/perf ./philosophes_tatas "$n" >/dev/null 2>>error.log
        tr -d '\n' < tmp/perf
    done
    echo ""
done

# ==========================================
# 2. Benchmark Producteurs / Consommateurs (TATAS)
# ==========================================
echo "=== Producteurs / Consommateurs (TATAS) ==="
echo "2t,4t,8t,16t,32t"

for run in 1 2 3 4 5; do
    first=true
    for total in $THREADS; do
        half=$((total / 2))
        if [ "$first" = true ]; then first=false; else echo -n ","; fi
        /usr/bin/time -f "%e" -o tmp/perf ./producer_consumer_tatas "$half" "$half" >/dev/null 2>>error.log
        tr -d '\n' < tmp/perf
    done
    echo ""
done

# ==========================================
# 3. Benchmark Lecteurs / Écrivains (TATAS)
# ==========================================
echo "=== Lecteurs / Écrivains (TATAS) ==="
echo "2t,4t,8t,16t,32t"

for run in 1 2 3 4 5; do
    first=true
    for total in $THREADS; do
        half=$((total / 2))
        if [ "$first" = true ]; then first=false; else echo -n ","; fi
        /usr/bin/time -f "%e" -o tmp/perf ./reader_writer_tatas "$half" "$half" >/dev/null 2>>error.log
        tr -d '\n' < tmp/perf
    done
    echo ""
done
