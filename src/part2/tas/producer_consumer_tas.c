/**
 * producer_consumer_tas.c — Producteurs/Consommateurs avec spinlock TAS
 *
 * Adaptation de producer_consumer.c (partie 1) :
 *   - pthread_mutex → tas_lock_t  (verrou TAS)
 *   - sem_t         → sem_tas_t   (sémaphore par attente active, sem_tas.h)
 *
 * La logique du buffer circulaire est identique à la partie 1.
 */

#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include "tas.h"      /* Verrou TAS */
#include "sem_tas.h"  /* Sémaphore TAS */

#define N 8  /* Taille du buffer */

/* Synchronisation par attente active */
tas_lock_t mutex;    /* Protection de la section critique (accès au buffer) */
sem_tas_t  empty;    /* Nombre de places libres dans le buffer */
sem_tas_t  full;     /* Nombre de places occupées dans le buffer */

int buffer[N];
int in  = 0;  /* Prochain emplacement de production */
int out = 0;  /* Prochain emplacement de consommation */

int nbConso;
int nbProdu;

/* Producteur */
void *producer(void *arg) {
    int id   = *(int *)arg;
    int iter = 131072 / nbProdu + (id < 131072 % nbProdu);

    for (int i = 0; i < iter; i++) {

        sem_tas_wait(&empty);    /* Attendre une place libre */
        tas_lock(&mutex);

        /* Section critique : insertion dans le buffer */
        buffer[in] = id;
        in = (in + 1) % N;

        tas_unlock(&mutex);
        sem_tas_post(&full);     /* Signaler une case remplie de plus */

        for (int j = 0; j < 10000; j++); /* Simulation traitement CPU */
    }
    return NULL;
}

/* Consommateur */
void *consumer(void *arg) {
    int id   = *(int *)arg;
    int iter = 131072 / nbConso + (id < 131072 % nbConso);

    for (int i = 0; i < iter; i++) {

        sem_tas_wait(&full);     /* Attendre une case remplie */
        tas_lock(&mutex);

        /* Section critique : extraction du buffer */
        int item = buffer[out];
        (void)item;              /* Supprimer l'avertissement unused */
        out = (out + 1) % N;

        tas_unlock(&mutex);
        sem_tas_post(&empty);    /* Signaler une place libre de plus */

        for (int j = 0; j < 10000; j++); /* Simulation traitement CPU */
    }
    return NULL;
}

int main(int argc, char** argv) {

    if (argc != 3) { return -1; }

    nbConso = atoi(argv[1]);
    nbProdu = atoi(argv[2]);
    if (nbConso <= 0 || nbProdu <= 0) { return -1; }

    /* Initialisation des primitives */
    mutex = (tas_lock_t) TAS_LOCK_INIT;
    sem_tas_init(&empty, N); /* N places libres au départ */
    sem_tas_init(&full,  0); /* 0 cases remplies au départ */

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
