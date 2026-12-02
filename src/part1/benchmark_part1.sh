#!/bin/bash

# Se placer à la racine du projet quel que soit l'endroit où le script est exécuté
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT_DIR="$(cd "${SCRIPT_DIR}/../.." && pwd)"
cd "${ROOT_DIR}" || exit 1

# Compilation
make -s clean 2>>error.log
make -s philosophes producer_consumer reader_writer 2>>error.log

# Dossier temporaire
mkdir -p tmp
> error.log

THREADS="2 4 8 16 32"

# ==========================================
# 1. Benchmark Philosophes
# ==========================================
echo "=== Philosophes ==="
echo "2p,4p,8p,16p,32p"

for run in 1 2 3 4 5; do
    first=true
    for n in $THREADS; do
        if [ "$first" = true ]; then
            first=false
        else
            echo -n ","
        fi

        /usr/bin/time -f "%e" -o tmp/perf ./philosophes "$n" >/dev/null 2>>error.log
        tr -d '\n' < tmp/perf
    done
    echo ""
done

# ==========================================
# 2. Benchmark Producteurs / Consommateurs
# ==========================================
echo "=== Producteurs / Consommateurs ==="
echo "2t,4t,8t,16t,32t"

for run in 1 2 3 4 5; do
    first=true
    for total in $THREADS; do
        half=$((total / 2)) # Répartition égale selon la consigne
        if [ "$first" = true ]; then
            first=false
        else
            echo -n ","
        fi

        /usr/bin/time -f "%e" -o tmp/perf ./producer_consumer "$half" "$half" >/dev/null 2>>error.log
        tr -d '\n' < tmp/perf
    done
    echo ""
done

# ==========================================
# 3. Benchmark Lecteurs / Écrivains
# ==========================================
echo "=== Lecteurs / Écrivains ==="
echo "2t,4t,8t,16t,32t"

for run in 1 2 3 4 5; do
    first=true
    for total in $THREADS; do
        half=$((total / 2)) # Répartition égale selon la consigne
        if [ "$first" = true ]; then
            first=false
        else
            echo -n ","
        fi

        /usr/bin/time -f "%e" -o tmp/perf ./reader_writer "$half" "$half" >/dev/null 2>>error.log
        tr -d '\n' < tmp/perf
    done
    echo ""
done
