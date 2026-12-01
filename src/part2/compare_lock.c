/**
 * compare_lock.c — Benchmark comparatif des verrous TAS et TATAS
 *
 * Tâche 2.2 & 2.3 : mesure le temps d'exécution total pour N threads
 * effectuant chacun 32768/N sections critiques.
 *
 * Usage : ./compare_lock <N> <type>
 *   N    : nombre de threads
 *   type : "tas" ou "tatas"
 *
 * Chaque section critique est émulée avec une boucle for (10 000 itérations),
 * sans attente entre deux tentatives d'accès.
 *
 * L'algorithme sélectionné (TAS ou TATAS) est compilé via des macros :
 *   -DUSE_TAS   → utilise tas.h
 *   -DUSE_TATAS → utilise tatas.h
 *
 * Par défaut, les deux sont inclus et le choix se fait à l'exécution
 * via le deuxième argument.
 */

#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Inclusion des deux verrous (les deux sont header-only et indépendants) */
#include "tas/tas.h"
#include "tatas/tatas.h"

#define TOTAL_OPS 32768  /* Nombre total de sections critiques */

/* ------------------------------------------------------------------ */
/* Variables globales partagées                                         */
/* ------------------------------------------------------------------ */

static int        nb_threads;  /* Nombre de threads (lu depuis argv) */
static int        lock_type;   /* 0 = TAS, 1 = TATAS                  */

static tas_lock_t   tas_lk   = TAS_LOCK_INIT;
static tatas_lock_t tatas_lk = TATAS_LOCK_INIT;

/* ------------------------------------------------------------------ */
/* Fonction thread                                                      */
/* ------------------------------------------------------------------ */

void *thread_work(void *arg) {
    int id   = *(int *)arg;
    /*
     * Répartition équitable : chaque thread fait (TOTAL_OPS / N) sections
     * critiques, plus une supplémentaire si id < TOTAL_OPS % N.
     */
    int iter = TOTAL_OPS / nb_threads + (id < TOTAL_OPS % nb_threads);

    for (int i = 0; i < iter; i++) {

        /* Acquisition du verrou selon le type choisi */
        if (lock_type == 0) {
            tas_lock(&tas_lk);
        } else {
            tatas_lock(&tatas_lk);
        }

        /* Section critique émulée (durée simulée par boucle CPU) */
        for (int j = 0; j < 10000; j++);

        /* Libération du verrou */
        if (lock_type == 0) {
            tas_unlock(&tas_lk);
        } else {
            tatas_unlock(&tatas_lk);
        }

        /* Pas d'attente entre deux sections critiques (comme demandé) */
    }
    return NULL;
}

/* ------------------------------------------------------------------ */
/* Main                                                                 */
/* ------------------------------------------------------------------ */

int main(int argc, char **argv) {

    if (argc != 3) {
        fprintf(stderr, "Usage: %s <nb_threads> <tas|tatas>\n", argv[0]);
        return 1;
    }

    nb_threads = atoi(argv[1]);
    if (nb_threads <= 0) {
        fprintf(stderr, "Erreur: nb_threads doit être > 0\n");
        return 1;
    }

    if (strcmp(argv[2], "tas") == 0) {
        lock_type = 0;
    } else if (strcmp(argv[2], "tatas") == 0) {
        lock_type = 1;
    } else {
        fprintf(stderr, "Erreur: type de verrou inconnu '%s' (attendu: tas|tatas)\n", argv[2]);
        return 1;
    }

    pthread_t *threads = malloc(nb_threads * sizeof(pthread_t));
    int       *ids     = malloc(nb_threads * sizeof(int));

    /* Création des threads */
    for (int i = 0; i < nb_threads; i++) {
        ids[i] = i;
        pthread_create(&threads[i], NULL, thread_work, &ids[i]);
    }

    /* Attente de la fin de tous les threads */
    for (int i = 0; i < nb_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    free(threads);
    free(ids);

    return 0;
}
