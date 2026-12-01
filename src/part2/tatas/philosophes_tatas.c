/**
 * philosophes_tatas.c — Problème des philosophes avec spinlock TATAS
 *
 * Identique à philosophes_tas.c mais utilise le verrou TATAS
 * (Test-And-Test-And-Set) pour réduire la contention sur le bus mémoire.
 */

#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include "tatas.h"  /* Verrou TATAS */

int nb_philosophes;
tatas_lock_t *baguette;

void* philosophes(void* arg) {
    int *id    = (int*)arg;
    int  left  = *id;
    int  right = (left + 1) % nb_philosophes;

    for (int i = 0; i < 1000000; i++) {

        /* Ordre global sur les baguettes pour éviter les interblocages */
        if (left < right) {
            tatas_lock(&baguette[left]);
            tatas_lock(&baguette[right]);
        } else {
            tatas_lock(&baguette[right]);
            tatas_lock(&baguette[left]);
        }

        /* Manger (instantané) */

        tatas_unlock(&baguette[left]);
        tatas_unlock(&baguette[right]);
    }
    return NULL;
}

int main(int argc, char** argv) {

    if (argc != 2) { return -1; }

    nb_philosophes = atoi(argv[1]);
    if (nb_philosophes <= 0) { return -1; }

    pthread_t    *phil = malloc(nb_philosophes * sizeof(pthread_t));
    baguette           = malloc(nb_philosophes * sizeof(tatas_lock_t));
    int          *ids  = malloc(nb_philosophes * sizeof(int));

    for (int i = 0; i < nb_philosophes; i++) {
        baguette[i] = (tatas_lock_t) TATAS_LOCK_INIT;
    }

    for (int i = 0; i < nb_philosophes; i++) {
        ids[i] = i;
        pthread_create(&phil[i], NULL, philosophes, &ids[i]);
    }

    for (int i = 0; i < nb_philosophes; i++) {
        pthread_join(phil[i], NULL);
    }

    free(ids); free(phil); free(baguette);
    return 0;
}
