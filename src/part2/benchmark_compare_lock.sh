#!/bin/bash

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT_DIR="$(cd "${SCRIPT_DIR}/../.." && pwd)"
cd "${ROOT_DIR}" || exit 1

make -s compare_lock 2>>error.log

mkdir -p tmp

THREADS="1 2 4 8 16 32"

echo "=== Comparaison des verrous ==="
echo "1t,2t,4t,8t,16t,32t"

for run in 1 2 3 4 5; do
    first=true
    for n in $THREADS; do
        if [ "$first" = true ]; then first=false; else echo -n ","; fi
        /usr/bin/time -f "%e" -o tmp/perf ./compare_lock "$n" >/dev/null 2>>error.log
        tr -d '\n' < tmp/perf
    done
    echo ""
done
