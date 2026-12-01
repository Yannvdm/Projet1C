#!/bin/bash
# benchmark_tas.sh
# Tâche 2.5 : Benchmark des 3 programmes avec spinlock TAS
#
# Mesure le temps d'exécution des 3 programmes _tas pour les mêmes
# configurations qu'en partie 1, afin de comparer POSIX vs TAS.
# Résultats : results/philosophes_tas.csv, results/producer_consumer_tas.csv,
#             results/reader_writer_tas.csv

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT_DIR="$(cd "${SCRIPT_DIR}/../../.." && pwd)"
cd "${ROOT_DIR}" || exit 1

make -s philosophes_tas producer_consumer_tas reader_writer_tas 2>>error.log

mkdir -p tmp results

THREADS="2 4 8 16 32"

# ==========================================
# Philosophes TAS
# ==========================================
CSV="results/philosophes_tas.csv"
echo "2p,4p,8p,16p,32p" > "$CSV"

echo "[+] Benchmark Philosophes (TAS)..."
for run in 1 2 3 4 5; do
    first=true
    for n in $THREADS; do
        if [ "$first" = true ]; then first=false; else echo -n "," >> "$CSV"; fi
        /usr/bin/time -f "%e" -o tmp/perf ./philosophes_tas "$n" >/dev/null 2>>error.log
        tr -d '\n' < tmp/perf >> "$CSV"
    done
    echo "" >> "$CSV"
done

# ==========================================
# Producteurs/Consommateurs TAS
# ==========================================
CSV="results/producer_consumer_tas.csv"
echo "2t,4t,8t,16t,32t" > "$CSV"

echo "[+] Benchmark Producteurs/Consommateurs (TAS)..."
for run in 1 2 3 4 5; do
    first=true
    for total in $THREADS; do
        half=$((total / 2))
        if [ "$first" = true ]; then first=false; else echo -n "," >> "$CSV"; fi
        /usr/bin/time -f "%e" -o tmp/perf ./producer_consumer_tas "$half" "$half" >/dev/null 2>>error.log
        tr -d '\n' < tmp/perf >> "$CSV"
    done
    echo "" >> "$CSV"
done

# ==========================================
# Lecteurs/Écrivains TAS
# ==========================================
CSV="results/reader_writer_tas.csv"
echo "2t,4t,8t,16t,32t" > "$CSV"

echo "[+] Benchmark Lecteurs/Écrivains (TAS)..."
for run in 1 2 3 4 5; do
    first=true
    for total in $THREADS; do
        half=$((total / 2))
        if [ "$first" = true ]; then first=false; else echo -n "," >> "$CSV"; fi
        /usr/bin/time -f "%e" -o tmp/perf ./reader_writer_tas "$half" "$half" >/dev/null 2>>error.log
        tr -d '\n' < tmp/perf >> "$CSV"
    done
    echo "" >> "$CSV"
done

echo "[+] Terminé. Résultats dans results/"
