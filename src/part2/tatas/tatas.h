/**
 * tatas.h — Verrou par attente active (Test-And-Test-And-Set)
 *
 * Amélioration du TAS : avant de tenter l'échange atomique coûteux
 * (XCHG qui génère un bus-lock), on lit d'abord le verrou avec un
 * accès ordinaire (non atomique). Si le verrou est déjà pris, on
 * continue à lire (spin sur lecture) sans polluer le bus. On ne
 * tente l'XCHG que lorsque le verrou semble libre.
 *
 * Avantage : réduit la contention sur le bus mémoire partagé,
 * ce qui améliore la scalabilité sur machines multiprocesseurs.
 */

#ifndef TATAS_H
#define TATAS_H

typedef struct {
    volatile int locked;
} tatas_lock_t;

#define TATAS_LOCK_INIT { .locked = 0 }

/**
 * tatas_lock - Acquiert le verrou avec l'algorithme TATAS.
 *
 * Étape 1 (test externe) : on lit lock->locked.
 *   - Si c'est 1 (pris), on reboucle sur la lecture → pas de XCHG.
 *   - Si c'est 0 (libre), on passe à l'étape 2.
 * Étape 2 (test-and-set) : on fait XCHG(1, lock->locked).
 *   - Si l'ancienne valeur était 0, on a acquis le verrou.
 *   - Sinon, un autre thread a pris le verrou entre les deux
 *     lectures → on repasse à l'étape 1.
 */
static inline void tatas_lock(tatas_lock_t *lock) {
    while (1) {
        /* Étape 1 : lecture ordinaire (pas d'atomicité requise ici) */
        while (lock->locked != 0) {
            /* Le verrou est pris : spin en lecture seule,
             * sans générer de bus-lock. */
        }

        /* Étape 2 : tentative d'acquisition atomique */
        int expected = 1;
        __asm__ volatile (
            "xchg %0, %1"
            : "+r" (expected),
              "+m" (lock->locked)
            :
            : "memory"
        );

        if (expected == 0) {
            /* L'ancienne valeur était 0 : on a réussi à acquérir */
            return;
        }
        /* Sinon, on recommence depuis l'étape 1 */
    }
}

/**
 * tatas_unlock - Libère le verrou (identique à TAS).
 */
static inline void tatas_unlock(tatas_lock_t *lock) {
    int zero = 0;
    __asm__ volatile (
        "xchg %0, %1"
        : "+r" (zero),
          "+m" (lock->locked)
        :
        : "memory"
    );
}

#endif /* TATAS_H */
