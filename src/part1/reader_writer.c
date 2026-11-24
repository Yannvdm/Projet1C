pthread_mutex_t mutex;
sem_t db;          // Accès à la base de données
int readcount = 0; // Nombre de lecteurs actifs

void writer(void) {
    while (true) {
        prepare_data();

        sem_wait(&db);
        // Section critique : un seul writer à la fois
        write_database();
        sem_post(&db);
    }
}

void reader(void) {
    while (true) {
        // Début de lecture : mise à jour protégée de readcount
        pthread_mutex_lock(&mutex);
        readcount++;
        if (readcount == 1) { // Le premier lecteur réserve l'accès exclusif à la db
            sem_wait(&db);
        }
        pthread_mutex_unlock(&mutex);

        // Lecture de la base de données (plusieurs lecteurs en parallèle autorisés)
        read_database();

        // Fin de lecture : mise à jour protégée de readcount
        pthread_mutex_lock(&mutex);
        readcount--;
        if (readcount == 0) { // Le dernier lecteur libère l'accès à la db
            sem_post(&db);
        }
        pthread_mutex_unlock(&mutex);

        process_data();
    }
}