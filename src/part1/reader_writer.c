#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <semaphore.h>
#include <stdbool.h>

pthread_mutex_t mutex;
sem_t db;          // Accès à la base de données
int readcount = 0; // Nombre de lecteurs actifs

int nbLectures;
int nbWrites;

int nbWriters;
int nbReaders;



void *writer(void *arg) {

    int id = *(int *)arg;

    int iter = nbWrites / nbWriters + (id < nbWrites % nbWriters); // nombre d'itérations pour chaque writer

    for (int i = 0; i < iter; i++) {

        sem_wait(&db);
        // Section critique : un seul writer à la fois
        for (int i=0; i<10000; i++); // simulation cpu

        sem_post(&db);

        rerturn NULL;
    }
}

void *reader(void *arg) {

    int id = *(int *)arg;

    int iter = nbLectures / nbReaders + (id < nbLectures % nbReaders); // nombre d'itérations pour chaque reader

    for (int i = 0; i < iter; i++) {
        // Début de lecture : mise à jour protégée de readcount
        pthread_mutex_lock(&mutex);
        readcount++;
        if (readcount == 1) { // Le premier lecteur réserve l'accès exclusif à la db
            sem_wait(&db);
        }
        pthread_mutex_unlock(&mutex);

        // Lecture de la base de données (plusieurs lecteurs en parallèle autorisés)
        for (int i=0; i<10000; i++); // simulation cpu

        // Fin de lecture : mise à jour protégée de readcount
        pthread_mutex_lock(&mutex);
        readcount--;
        if (readcount == 0) { // Le dernier lecteur libère l'accès à la db
            sem_post(&db);
        }
        pthread_mutex_unlock(&mutex);

        rerturn NULL;
    }
}

int main(int argc, char** argv) {

    if (argc != 3) {
        return -1;
    }

    nbWriters = atoi(argv[1]);
    nbReaders = atoi(argv[2]);

    if (nbWriters <= 0 || nbReaders <= 0) {
        return -1;
    }

    nbWrites = 6400;
    nbLectures = 25400;

    //init des sems et mutex
    pthread_mutex_init(&mutex, NULL);
    sem_init(&db, 0, 1);

    //allocation mémoire
    pthread_t *writers = malloc(sizeof(pthread_t) * nbWriters);
    pthread_t *readers = malloc(sizeof(pthread_t) * nbReaders);

    //ids writers readers
    int *idWriters = malloc(sizeof(int) * nbWriters);
    int *idReaders = malloc(sizeof(int) * nbReaders);

    //initialisation des writers
    for (int i = 0; i < nbWriters; i++) {
        idWriters[i] = i;
        pthread_create(&writers[i], NULL, writer, &idWriters[i]);
    }

    //initialisation des readers
    for (int i = 0; i < nbReaders; i++) {
        idReaders[i] = i;
        pthread_create(&readers[i], NULL, reader, &idReaders[i]);
    }

    //recup des writers
    for (int i = 0; i < nbWriters; i++) {
        pthread_join(writers[i], NULL);
    }

    //recup des readers
    for (int i = 0; i < nbReaders; i++) {
        pthread_join(readers[i], NULL);
    }

    //nettoyage
    pthread_mutex_destroy(&mutex);
    sem_destroy(&db);

    free(writers);
    free(readers);

    free(idWriters);
    free(idReaders);

    return 0;
}