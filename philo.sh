#!/bin/bash

mkdir -p tmp
> perf.csv          # Réinitialise le fichier CSV
> error.log         # Réinitialise le fichier de log

# Compilation unique avant les mesures
make -s clean 2>>error.log
make -s 2>>error.log

THREADS="2 4 8 16 32"

# Écriture propre de l'en-tête CSV
echo "2p,4p,8p,16p,32p" >> perf.csv

# Boucle externe : 5 répétitions (donnera 5 lignes dans le CSV)
for run in 1 2 3 4 5; do
    first=true
    # Boucle interne : nombre de philosophes (donnera les 5 colonnes)
    for n in $THREADS; do
        if [ "$first" = true ]; then
            first=false
        else
            echo -n "," >> perf.csv
        fi

        # Mesure du temps d'exécution réel (%e) de ton programme avec n philosophes
        /usr/bin/time -f "%e" -o tmp/perf ./philo "$n" >/dev/null 2>>error.log
        tr -d '\n' < tmp/perf >> perf.csv
    done
    echo "" >> perf.csv
done
