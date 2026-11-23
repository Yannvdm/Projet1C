# Projet 1 - Synchronisation et Programmation Concurrente (C)

Ce projet implémente et compare différents problèmes classiques de synchronisation en C (POSIX threads et verrous personnalisés TAS / TATAS / Backoff TATAS).

## Structure du projet

```text
.
├── graphes/
│   └── generate_plot.py
├── src/
│   ├── part1/
│   │   ├── benchmark_part1.sh
│   │   ├── philosophes.c
│   │   ├── producer_consumer.c
│   │   └── reader_writer.c
│   └── part2/
│       ├── btatas/
│       │   └── btatas.h
│       ├── tatas/
│       │   ├── benchmark_tatas.sh
│       │   ├── philosophes_tatas.c
│       │   ├── producer_consumer_tatas.c
│       │   ├── reader_writer_tatas.c
│       │   ├── sem_tatas.h
│       │   └── tatas.h
│       ├── tas/
│       │   ├── benchmark_tas.sh
│       │   ├── philosophes_tas.c
│       │   ├── producer_consumer_tas.c
│       │   ├── reader_writer_tas.c
│       │   ├── sem_tas.h
│       │   └── tas.h
│       ├── benchmark_compare_lock.sh
│       └── compare_lock.c
├── experiments.sh
├── Makefile
├── Rapport.pdf
└── README.md
```

## Compilation

Pour compiler les programmes :
```bash
make
```

Pour compiler un programme spécifique :
```bash
make philosophes
make reader_writer
make philosophes_tas
make philosophes_tatas
make compare_lock
```

Pour nettoyer les exécutables :
```bash
make clean
```

## Exécution des benchmarks

Lancer la suite complète d'expérimentations :
```bash
./experiments.sh
```

Ou un benchmark individuel :
```bash
./src/part1/benchmark_part1.sh
```
