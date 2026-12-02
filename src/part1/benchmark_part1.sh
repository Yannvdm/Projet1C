#!/bin/bash

# Se placer à la racine du projet quel que soit l'endroit où le script est exécuté
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT_DIR="$(cd "${SCRIPT_DIR}/../.." && pwd)"
cd "${ROOT_DIR}" || exit 1

# Compilation
make -s clean 2>>error.log
make -s philosophes producer_consumer reader_writer 2>>error.log

# Dossiers temporaires et de résultats selon les consignes
mkdir -p tmp results
> error.log

THREADS="2 4 8 16 32"

# ==========================================
# 1. Benchmark Philosophes
# ==========================================
CSV_PHILO="results/philosophes.csv"
echo "2p,4p,8p,16p,32p" > "$CSV_PHILO"

echo "[+] Lancement du benchmark Philosophes..."
for run in 1 2 3 4 5; do
    first=true
    for n in $THREADS; do
        if [ "$first" = true ]; then
            first=false
        else
            echo -n "," >> "$CSV_PHILO"
        fi

        /usr/bin/time -f "%e" -o tmp/perf ./philosophes "$n" >/dev/null 2>>error.log
        tr -d '\n' < tmp/perf >> "$CSV_PHILO"
    done
    echo "" >> "$CSV_PHILO"
done
cat "$CSV_PHILO"

# ==========================================
# 2. Benchmark Producteurs / Consommateurs
# ==========================================
CSV_PRODCONS="results/producer_consumer.csv"
echo "2t,4t,8t,16t,32t" > "$CSV_PRODCONS"

echo "[+] Lancement du benchmark Producteurs/Consommateurs..."
for run in 1 2 3 4 5; do
    first=true
    for total in $THREADS; do
        half=$((total / 2)) # Répartition égale selon la consigne
        if [ "$first" = true ]; then
            first=false
        else
            echo -n "," >> "$CSV_PRODCONS"
        fi

        # Appel avec nb_consommateurs puis nb_producteurs (ou l'inverse si nbConso=nbProdu)
        /usr/bin/time -f "%e" -o tmp/perf ./producer_consumer "$half" "$half" >/dev/null 2>>error.log
        tr -d '\n' < tmp/perf >> "$CSV_PRODCONS"
    done
    echo "" >> "$CSV_PRODCONS"
done
cat "$CSV_PRODCONS"

# ==========================================
# 3. Benchmark Lecteurs / Écrivains
# ==========================================
CSV_RW="results/reader_writer.csv"
echo "2t,4t,8t,16t,32t" > "$CSV_RW"

echo "[+] Lancement du benchmark Lecteurs/Écrivains..."
for run in 1 2 3 4 5; do
    first=true
    for total in $THREADS; do
        half=$((total / 2)) # Répartition égale selon la consigne
        if [ "$first" = true ]; then
            first=false
        else
            echo -n "," >> "$CSV_RW"
        fi

        /usr/bin/time -f "%e" -o tmp/perf ./reader_writer "$half" "$half" >/dev/null 2>>error.log
        tr -d '\n' < tmp/perf >> "$CSV_RW"
    done
    echo "" >> "$CSV_RW"
done
cat "$CSV_RW"

echo "[+] Terminé. Résultats enregistrés dans results/"
