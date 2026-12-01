/**
 * sem_tatas.h — Sémaphore par attente active construite sur le verrou TATAS
 *
 * Identique à sem_tas.h mais utilise le verrou TATAS (Test-And-Test-And-Set)
 * à la place du TAS simple, pour une meilleure scalabilité.
 */

#ifndef SEM_TATAS_H
#define SEM_TATAS_H

#include "tatas.h"

typedef struct {
    volatile int  value;  /* Valeur courante du sémaphore (>= 0) */
    tatas_lock_t  lock;   /* Verrou protégeant l'accès à value   */
} sem_tatas_t;

/**
 * sem_tatas_init - Initialise le sémaphore avec une valeur initiale.
 */
static inline void sem_tatas_init(sem_tatas_t *s, int value) {
    s->value = value;
    s->lock  = (tatas_lock_t) TATAS_LOCK_INIT;
}

/**
 * sem_tatas_wait - Décrémente le sémaphore (équivalent de sem_wait / P).
 *
 * Spin actif : boucle jusqu'à ce que le compteur soit > 0, puis
 * décrémente sous protection du verrou TATAS.
 */
static inline void sem_tatas_wait(sem_tatas_t *s) {
    while (1) {
        tatas_lock(&s->lock);
        if (s->value > 0) {
            s->value--;
            tatas_unlock(&s->lock);
            return;
        }
        tatas_unlock(&s->lock);
    }
}

/**
 * sem_tatas_post - Incrémente le sémaphore (équivalent de sem_post / V).
 */
static inline void sem_tatas_post(sem_tatas_t *s) {
    tatas_lock(&s->lock);
    s->value++;
    tatas_unlock(&s->lock);
}

#endif /* SEM_TATAS_H */
