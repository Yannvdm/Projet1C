/**
 * sem_tas.h — Sémaphore par attente active construite sur le verrou TAS
 *
 * Interface sémaphore (sem_wait / sem_post) sans utiliser les appels
 * POSIX sem_wait() et sem_post(). La synchronisation repose uniquement
 * sur notre spinlock TAS (tas.h).
 *
 * Principe :
 *   - Un sémaphore = un compteur entier + un verrou TAS.
 *   - sem_tas_wait() : décrémente le compteur si > 0, sinon spin.
 *   - sem_tas_post() : incrémente le compteur.
 *
 * Note : il s'agit d'un sémaphore par attente active (busy-wait).
 * Le thread qui attend ne se met PAS en sommeil : il boucle.
 * Cela consomme du CPU mais évite le coût des appels système.
 */

#ifndef SEM_TAS_H
#define SEM_TAS_H

#include "tas.h"

typedef struct {
    volatile int value;   /* Valeur courante du sémaphore (>= 0) */
    tas_lock_t   lock;    /* Verrou protégeant l'accès à value    */
} sem_tas_t;

/**
 * sem_tas_init - Initialise le sémaphore avec une valeur initiale.
 * @s     : pointeur vers le sémaphore
 * @value : valeur initiale (>= 0)
 */
static inline void sem_tas_init(sem_tas_t *s, int value) {
    s->value = value;
    s->lock  = (tas_lock_t) TAS_LOCK_INIT;
}

/**
 * sem_tas_wait - Décrémente le sémaphore (équivalent de sem_wait / P).
 *
 * Si la valeur est > 0, on la décrémente et on continue.
 * Sinon, on boucle (attente active) jusqu'à ce qu'une place soit dispo.
 *
 * L'accès à `value` est protégé par le verrou TAS pour éviter les
 * conditions de course entre threads.
 */
static inline void sem_tas_wait(sem_tas_t *s) {
    while (1) {
        tas_lock(&s->lock);
        if (s->value > 0) {
            s->value--;
            tas_unlock(&s->lock);
            return;
        }
        tas_unlock(&s->lock);
        /* Le sémaphore est à 0 : on relâche le verrou et on retourne
         * vérifier. Cette relâche est essentielle pour permettre à un
         * thread appelant sem_tas_post() de prendre le verrou. */
    }
}

/**
 * sem_tas_post - Incrémente le sémaphore (équivalent de sem_post / V).
 *
 * Réveille (conceptuellement) un thread en attente en incrémentant
 * le compteur. La prochaine itération de sem_tas_wait() réussira.
 */
static inline void sem_tas_post(sem_tas_t *s) {
    tas_lock(&s->lock);
    s->value++;
    tas_unlock(&s->lock);
}

#endif /* SEM_TAS_H */
