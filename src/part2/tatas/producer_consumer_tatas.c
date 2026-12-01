/**
 * producer_consumer_tatas.c — Producteurs/Consommateurs avec spinlock TATAS
 *
 * Identique à producer_consumer_tas.c mais utilise le verrou TATAS
 * et les sémaphores TATAS (sem_tatas.h).
 */

#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include "tatas.h"      /* Verrou TATAS */
#include "sem_tatas.h"  /* Sémaphore TATAS */

#define N 8

tatas_lock_t mutex;
sem_tatas_t  empty;
sem_tatas_t  full;

int buffer[N];
int in  = 0;
int out = 0;

int nbConso;
int nbProdu;

void *producer(void *arg) {
    int id   = *(int *)arg;
    int iter = 131072 / nbProdu + (id < 131072 % nbProdu);

    for (int i = 0; i < iter; i++) {

        sem_tatas_wait(&empty);
        tatas_lock(&mutex);

        buffer[in] = id;
        in = (in + 1) % N;

        tatas_unlock(&mutex);
        sem_tatas_post(&full);

        for (int j = 0; j < 10000; j++);
    }
    return NULL;
}

void *consumer(void *arg) {
    int id   = *(int *)arg;
    int iter = 131072 / nbConso + (id < 131072 % nbConso);

    for (int i = 0; i < iter; i++) {

        sem_tatas_wait(&full);
        tatas_lock(&mutex);

        int item = buffer[out];
        (void)item;
        out = (out + 1) % N;

        tatas_unlock(&mutex);
        sem_tatas_post(&empty);

        for (int j = 0; j < 10000; j++);
    }
    return NULL;
}

int main(int argc, char** argv) {

    if (argc != 3) { return -1; }

    nbConso = atoi(argv[1]);
    nbProdu = atoi(argv[2]);
    if (nbConso <= 0 || nbProdu <= 0) { return -1; }

    mutex = (tatas_lock_t) TATAS_LOCK_INIT;
    sem_tatas_init(&empty, N);
    sem_tatas_init(&full,  0);

    pthread_t *produ    = malloc(nbProdu * sizeof(pthread_t));
    pthread_t *conso    = malloc(nbConso * sizeof(pthread_t));
    int       *prodIds  = malloc(nbProdu * sizeof(int));
    int       *consoIds = malloc(nbConso * sizeof(int));

    for (int i = 0; i < nbProdu; i++) {
        prodIds[i] = i;
        pthread_create(&produ[i], NULL, producer, &prodIds[i]);
    }
    for (int i = 0; i < nbConso; i++) {
        consoIds[i] = i;
        pthread_create(&conso[i], NULL, consumer, &consoIds[i]);
    }

    for (int i = 0; i < nbProdu; i++) { pthread_join(produ[i], NULL); }
    for (int i = 0; i < nbConso; i++) { pthread_join(conso[i], NULL); }

    free(produ); free(conso); free(prodIds); free(consoIds);
    return 0;
}
