/**
 * reader_writer_tatas.c — Lecteurs/Écrivains avec spinlock TATAS
 *
 * Identique à reader_writer_tas.c mais utilise le verrou TATAS
 * et les sémaphores TATAS (sem_tatas.h).
 *
 * Priorité aux écrivains. Traitement DANS la section critique.
 */

#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include "tatas.h"      /* Verrou TATAS */
#include "sem_tatas.h"  /* Sémaphore TATAS */

tatas_lock_t mutex;
tatas_lock_t wmutex;
sem_tatas_t  db;
sem_tatas_t  readTry;

int readcount  = 0;
int writecount = 0;

int nbLectures;
int nbWrites;
int nbWriters;
int nbReaders;

void *writer(void *arg) {
    int id   = *(int *)arg;
    int iter = nbWrites / nbWriters + (id < nbWrites % nbWriters);

    for (int i = 0; i < iter; i++) {

        tatas_lock(&wmutex);
        writecount++;
        if (writecount == 1) {
            sem_tatas_wait(&readTry);
        }
        tatas_unlock(&wmutex);

        sem_tatas_wait(&db);
        for (int j = 0; j < 10000; j++);
        sem_tatas_post(&db);

        tatas_lock(&wmutex);
        writecount--;
        if (writecount == 0) {
            sem_tatas_post(&readTry);
        }
        tatas_unlock(&wmutex);
    }
    return NULL;
}

void *reader(void *arg) {
    int id   = *(int *)arg;
    int iter = nbLectures / nbReaders + (id < nbLectures % nbReaders);

    for (int i = 0; i < iter; i++) {

        sem_tatas_wait(&readTry);

        tatas_lock(&mutex);
        readcount++;
        if (readcount == 1) {
            sem_tatas_wait(&db);
        }
        tatas_unlock(&mutex);

        sem_tatas_post(&readTry);

        for (int j = 0; j < 10000; j++);

        tatas_lock(&mutex);
        readcount--;
        if (readcount == 0) {
            sem_tatas_post(&db);
        }
        tatas_unlock(&mutex);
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

    mutex  = (tatas_lock_t) TATAS_LOCK_INIT;
    wmutex = (tatas_lock_t) TATAS_LOCK_INIT;
    sem_tatas_init(&db,      1);
    sem_tatas_init(&readTry, 1);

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
