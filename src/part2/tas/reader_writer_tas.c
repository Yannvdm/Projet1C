/**
 * reader_writer_tas.c — Lecteurs/Écrivains avec spinlock TAS
 *
 * Adaptation de reader_writer.c (partie 1) :
 *   - pthread_mutex → tas_lock_t  (verrou TAS)
 *   - sem_t         → sem_tas_t   (sémaphore TAS)
 *
 * L'algorithme avec priorité aux écrivains est identique à la partie 1.
 * Le traitement reste DANS la section critique (comme demandé).
 */

#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include "tas.h"      /* Verrou TAS */
#include "sem_tas.h"  /* Sémaphore TAS */

/* Primitives de synchronisation par attente active */
tas_lock_t mutex;    /* Protège readcount  */
tas_lock_t wmutex;   /* Protège writecount */
sem_tas_t  db;       /* Accès exclusif à la base (1 = libre) */
sem_tas_t  readTry;  /* Porte d'entrée aux lecteurs (bloquée si écrivain attend) */

int readcount  = 0;  /* Nombre de lecteurs actifs */
int writecount = 0;  /* Nombre d'écrivains en attente ou actifs */

int nbLectures;
int nbWrites;
int nbWriters;
int nbReaders;

void *writer(void *arg) {
    int id   = *(int *)arg;
    int iter = nbWrites / nbWriters + (id < nbWrites % nbWriters);

    for (int i = 0; i < iter; i++) {

        /* Entrée : le premier écrivain bloque la porte aux lecteurs */
        tas_lock(&wmutex);
        writecount++;
        if (writecount == 1) {
            sem_tas_wait(&readTry); /* Fermer la porte aux lecteurs */
        }
        tas_unlock(&wmutex);

        /* Accès exclusif à la base */
        sem_tas_wait(&db);
        for (int j = 0; j < 10000; j++); /* Simulation écriture (dans la SC) */
        sem_tas_post(&db);

        /* Sortie */
        tas_lock(&wmutex);
        writecount--;
        if (writecount == 0) {
            sem_tas_post(&readTry); /* Rouvrir la porte aux lecteurs */
        }
        tas_unlock(&wmutex);
    }
    return NULL;
}

void *reader(void *arg) {
    int id   = *(int *)arg;
    int iter = nbLectures / nbReaders + (id < nbLectures % nbReaders);

    for (int i = 0; i < iter; i++) {

        /* Entrée : passer la porte (bloquée si un écrivain est présent) */
        sem_tas_wait(&readTry);

        tas_lock(&mutex);
        readcount++;
        if (readcount == 1) {
            sem_tas_wait(&db); /* Le premier lecteur réserve la base */
        }
        tas_unlock(&mutex);

        sem_tas_post(&readTry); /* Rouvrir la porte pour les autres lecteurs */

        /* Lecture (dans la zone critique) */
        for (int j = 0; j < 10000; j++);

        /* Sortie */
        tas_lock(&mutex);
        readcount--;
        if (readcount == 0) {
            sem_tas_post(&db); /* Le dernier lecteur libère la base */
        }
        tas_unlock(&mutex);
    }
    return NULL;
}

int main(int argc, char** argv) {

    if (argc != 3) { return -1; }

    nbWriters = atoi(argv[1]);
    nbReaders = atoi(argv[2]);
    if (nbWriters <= 0 || nbReaders <= 0) { return -1; }

    nbWrites   = 6400;
    nbLectures = 25400;

    /* Initialisation des primitives */
    mutex  = (tas_lock_t) TAS_LOCK_INIT;
    wmutex = (tas_lock_t) TAS_LOCK_INIT;
    sem_tas_init(&db,      1);
    sem_tas_init(&readTry, 1);

    pthread_t *writers  = malloc(sizeof(pthread_t) * nbWriters);
    pthread_t *readers  = malloc(sizeof(pthread_t) * nbReaders);
    int       *idW      = malloc(sizeof(int) * nbWriters);
    int       *idR      = malloc(sizeof(int) * nbReaders);

    for (int i = 0; i < nbWriters; i++) {
        idW[i] = i;
        pthread_create(&writers[i], NULL, writer, &idW[i]);
    }
    for (int i = 0; i < nbReaders; i++) {
        idR[i] = i;
        pthread_create(&readers[i], NULL, reader, &idR[i]);
    }

    for (int i = 0; i < nbWriters; i++) { pthread_join(writers[i], NULL); }
    for (int i = 0; i < nbReaders; i++) { pthread_join(readers[i], NULL); }

    free(writers); free(readers); free(idW); free(idR);
    return 0;
}
