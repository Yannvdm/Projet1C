#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <semaphore.h>
#include <stdbool.h>

// Initialisation
#define N 8 // places dans le buffer
pthread_mutex_t mutex;
sem_t empty;
sem_t full;

int buffer[N];
int in = 0;
int out = 0;

int nbConso;
int nbProdu;

// Producteur
void *producer(void *arg) {

    int id = *(int *)arg;
    int iter = 131072 / nbProdu + (id < 131072 % nbProdu); //répartir les itérations entre les producteurs

    for (int i = 0; i < iter; i++) {
        
        sem_wait(&empty); // attente d'une place libre
        pthread_mutex_lock(&mutex);
        // section critique

        buffer[in] = id;
        in = (in + 1) % N;

        pthread_mutex_unlock(&mutex);
        sem_post(&full); // il y a une place remplie en plus

        for (int i=0; i<10000; i++); // simulation cpu
    }
    return NULL;
}

// Consommateur
void *consumer(void *arg) {

    int id = *(int *)arg;

    int iter = 131072 / nbConso + (id < 131072 % nbConso); // nombre d'itérations pour chaque consommateur

    for (int i = 0; i < iter; i++) {

        sem_wait(&full); // attente d'une place remplie
        pthread_mutex_lock(&mutex);
        // section critique

        int item = buffer[out];
        out = (out + 1) % N;

        pthread_mutex_unlock(&mutex);
        sem_post(&empty); // il y a une place libre en plus

        for (int i=0; i<10000; i++); // simulation cpu
    }
    return NULL;
}

int main(int argc, char** argv) {

    if (argc != 3) {return -1;}

    nbConso = atoi(argv[1]);
    nbProdu = atoi(argv[2]);

    if (nbConso <= 0 || nbProdu <= 0) {return -1;}

    pthread_mutex_init(&mutex, NULL);
    sem_init(&empty, 0 , N);  // buffer vide
    sem_init(&full, 0 , 0);   // buffer vide

    //allocation producteurs et consommateurs
    pthread_t *produ = malloc(nbProdu * sizeof(pthread_t));
    pthread_t *conso = malloc(nbConso * sizeof(pthread_t));

    int *prodIds = malloc(nbProdu * sizeof(int));
    int *consoIds = malloc(nbConso * sizeof(int));

    //initialisation prod
    for (int i = 0; i < nbProdu; i++) {
        prodIds[i] = i;
        pthread_create(&produ[i], NULL, producer, &prodIds[i]);
    }

    //initialisation conso
    for (int i = 0; i < nbConso; i++) {
        consoIds[i] = i;
        pthread_create(&conso[i], NULL, consumer, &consoIds[i]);
    }

    //récupérer les threads prod
    for (int i = 0; i < nbProdu; i++) {
        pthread_join(produ[i], NULL);
    }

    //récupérer les threads conso
    for (int i = 0; i < nbConso; i++) {
        pthread_join(conso[i], NULL);   
    }

    //nettoyage
    pthread_mutex_destroy(&mutex);
    sem_destroy(&empty);
    sem_destroy(&full);

    free(produ);
    free(conso);
    free(prodIds);
    free(consoIds);

    return 0;



}