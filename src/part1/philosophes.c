#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int nb_philosophes;
pthread_mutex_t *baguette;


void* philosophes(void* arg) {
    int *id = (int*)arg; // cast de la valeut du pointeur dans id, le numéro d'id du philosophe
    int left = *id;
    int right = (left + 1) % nb_philosophes;

    //1 000 000 cylces
    for (int i = 0; i < 1000000; i++) {

        //si je suis le dernier philosophe, lock la baguette right et puis la left
        //pour ne pas avoir de boucle d'attente fermée
        if (left < right) {
            pthread_mutex_lock(&baguette[left]);
            pthread_mutex_lock(&baguette[right]);
        } else {
            pthread_mutex_lock(&baguette[right]);
            pthread_mutex_lock(&baguette[left]);
        }

        //manger instantanément

        pthread_mutex_unlock(&baguette[left]);
        pthread_mutex_unlock(&baguette[right]);
    }
    return NULL;

}


int main(int argc, char** argv) {

    //si pas bon nombre d'arg, erreur
    if (argc != 2) {return -1;}

    //récupérer depuis la ligne de commande le nb de philosophes voulus, convertir en int
    nb_philosophes = atoi(argv[1]);

    if (nb_philosophes <= 0) {return -1;}

    //allocation mémoire d'espace pthread pour notre nombre de philosophes
    pthread_t *phil= malloc(nb_philosophes * sizeof(pthread_t));

    //meme chose pour les mutex
    baguette = malloc(nb_philosophes * sizeof(pthread_mutex_t));

    //tableau contenant les ids des philosophes qu'on va itérer
    int *ids = malloc(nb_philosophes * sizeof(int));

    //initialiser autant de mutex qu'il y a de philosophes
    for (int i = 0; i < nb_philosophes; i++) {
        pthread_mutex_init(&baguette[i], NULL);
    }

    //créer les threads
    for (int i = 0; i < nb_philosophes; i++) {
        ids[i] = i; //ranger dans l'ordre les ids des philosophes dans le tableau
        //adresse où l'identifiant du thread sera stocké; attributs du thread par défaut (NULL);
        //addresse de la fonction "philosophes à appeler; argument de la fonction "philosophes", adresse de la case avec l'id du philosophe qu'on créer, phtread_create demande un pointeur
        pthread_create(&phil[i], NULL, philosophes, &ids[i]);
    }

    //récupérer les infos des threads via pthread_join, fait attendre que les threads se terminent
    for (int i = 0; i < nb_philosophes; i++) {
        pthread_join(phil[i], NULL);
    }

    //netoyage des mutex
    for (int i = 0; i < nb_philosophes; i++) {
        pthread_mutex_destroy(&baguette[i]);
    }

    //libérer les trois espaces alloués
    free(ids);
    free(phil);
    free(baguette);

    return 0;


}