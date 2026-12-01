/**
 * tas.h — Verrou par attente active (Test-And-Set)
 *
 * Implémentation d'un spinlock basé sur l'instruction atomique x86 XCHG,
 * qui correspond à l'algorithme test-and-set vu en cours.
 *
 * Principe :
 *   - Le verrou est un entier : 0 = libre, 1 = pris.
 *   - lock()   : échange atomiquement 1 avec la valeur du verrou.
 *                Si la valeur retournée est 0, on a acquis le verrou.
 *                Sinon, on boucle (attente active = « spin »).
 *   - unlock() : remet le verrou à 0 de façon atomique.
 */

#ifndef TAS_H
#define TAS_H

/* Type du verrou : un simple entier (0 = libre, 1 = pris) */
typedef struct {
    volatile int locked;
} tas_lock_t;

/* Initialisation du verrou (libre) */
#define TAS_LOCK_INIT { .locked = 0 }

/**
 * tas_lock - Acquiert le verrou par attente active (spin).
 *
 * Utilise l'instruction x86 XCHG qui effectue un échange atomique
 * entre un registre et une case mémoire. L'atomicité est garantie
 * par le bus-lock implicite de XCHG sur x86.
 *
 * L'opérande "r" dans l'ASM représente le registre contenant la
 * valeur 1 à échanger. Si l'ancienne valeur était 0, le verrou
 * vient d'être acquis ; sinon on réessaie.
 */
static inline void tas_lock(tas_lock_t *lock) {
    int expected;
    do {
        expected = 1;
        /* xchg échange atomiquement `expected` avec `lock->locked`.
         * Après l'instruction, `expected` contient l'ancienne valeur. */
        __asm__ volatile (
            "xchg %0, %1"
            : "+r" (expected),      /* entrée/sortie : registre contenant 1, recevra l'ancienne valeur */
              "+m" (lock->locked)   /* entrée/sortie : case mémoire du verrou */
            :                       /* pas d'entrées supplémentaires */
            : "memory"              /* clobber : indique que la mémoire peut être modifiée */
        );
    } while (expected != 0);  /* boucle tant que l'ancienne valeur n'était pas 0 (= verrou libre) */
}

/**
 * tas_unlock - Libère le verrou en remettant locked à 0.
 *
 * On utilise xchg pour garantir l'atomicité et la visibilité
 * entre threads (barrière mémoire implicite de XCHG).
 */
static inline void tas_unlock(tas_lock_t *lock) {
    int zero = 0;
    __asm__ volatile (
        "xchg %0, %1"
        : "+r" (zero),
          "+m" (lock->locked)
        :
        : "memory"
    );
}

#endif /* TAS_H */
