/**
 * philosophes_tas.c — Problème des philosophes avec spinlock TAS
 *
 * Adaptation de philosophes.c (partie 1) : les pthread_mutex sont
 * remplacés par des verrous TAS (test-and-set en assembleur x86).
 *
 * La logique de prévention de deadlock (ordre global sur les baguettes)
 * est identique à la partie 1.
 */

#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "tas.h"   /* Verrou TAS (spinlock) */

int nb_philosophes;
tas_lock_t *baguette; /* Tableau de verrous TAS (un par baguette) */

void* philosophes(void* arg) {
    int *id    = (int*)arg;
    int  left  = *id;
    int  right = (left + 1) % nb_philosophes;

    for (int i = 0; i < 1000000; i++) {

        /* Ordre global sur les baguettes pour éviter les interblocages :
         * le philosophe de plus petit indice prend toujours sa gauche en premier */
        if (left < right) {
            tas_lock(&baguette[left]);
            tas_lock(&baguette[right]);
        } else {
            tas_lock(&baguette[right]);
            tas_lock(&baguette[left]);
        }

        /* Manger (instantané : pas de simulation CPU ici) */

        tas_unlock(&baguette[left]);
        tas_unlock(&baguette[right]);
    }
    return NULL;
}

int main(int argc, char** argv) {

    if (argc != 2) { return -1; }

    nb_philosophes = atoi(argv[1]);
    if (nb_philosophes <= 0) { return -1; }

    pthread_t  *phil = malloc(nb_philosophes * sizeof(pthread_t));
    baguette         = malloc(nb_philosophes * sizeof(tas_lock_t));
    int        *ids  = malloc(nb_philosophes * sizeof(int));

    /* Initialisation de tous les verrous TAS à l'état libre */
    for (int i = 0; i < nb_philosophes; i++) {
        baguette[i] = (tas_lock_t) TAS_LOCK_INIT;
    }

    /* Création des threads */
    for (int i = 0; i < nb_philosophes; i++) {
        ids[i] = i;
        pthread_create(&phil[i], NULL, philosophes, &ids[i]);
    }

    /* Attente de fin de tous les threads */
    for (int i = 0; i < nb_philosophes; i++) {
        pthread_join(phil[i], NULL);
    }

    free(ids);
    free(phil);
    free(baguette);

    return 0;
}
