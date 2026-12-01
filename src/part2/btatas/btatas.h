/**
 * btatas.h — Verrou TATAS avec Backoff exponentiel (optionnel)
 *
 * Extension de TATAS : quand le verrou est contesé, au lieu de
 * spinner immédiatement, le thread attend un délai croissant
 * (backoff exponentiel) avant de réessayer.
 *
 * Avantage : réduit encore la contention sur le bus mémoire en
 * espaçant les tentatives des threads qui échouent à acquérir.
 *
 * Paramètres :
 *   BTATAS_MIN_DELAY : délai initial (en itérations de boucle)
 *   BTATAS_MAX_DELAY : délai maximum (plafond du backoff)
 */

#ifndef BTATAS_H
#define BTATAS_H

#define BTATAS_MIN_DELAY 1
#define BTATAS_MAX_DELAY 1024

typedef struct {
    volatile int locked;
} btatas_lock_t;

#define BTATAS_LOCK_INIT { .locked = 0 }

/**
 * btatas_delay - Boucle d'attente pour simuler un délai.
 * @delay : nombre d'itérations à attendre.
 */
static inline void btatas_delay(int delay) {
    for (volatile int i = 0; i < delay; i++);
}

/**
 * btatas_lock - Acquiert le verrou avec TATAS + backoff exponentiel.
 *
 * À chaque échec d'acquisition, le délai double (jusqu'à MAX_DELAY),
 * réduisant la fréquence des tentatives en cas de forte contention.
 */
static inline void btatas_lock(btatas_lock_t *lock) {
    int delay = BTATAS_MIN_DELAY;

    while (1) {
        /* Étape 1 : lecture ordinaire */
        while (lock->locked != 0) {
            /* spin en lecture */
        }

        /* Étape 2 : tentative atomique */
        int expected = 1;
        __asm__ volatile (
            "xchg %0, %1"
            : "+r" (expected),
              "+m" (lock->locked)
            :
            : "memory"
        );

        if (expected == 0) {
            return; /* Verrou acquis */
        }

        /* Échec : attendre avant de réessayer */
        btatas_delay(delay);

        /* Doublement du délai (backoff exponentiel), plafonné */
        if (delay < BTATAS_MAX_DELAY) {
            delay *= 2;
        }
    }
}

/**
 * btatas_unlock - Libère le verrou.
 */
static inline void btatas_unlock(btatas_lock_t *lock) {
    int zero = 0;
    __asm__ volatile (
        "xchg %0, %1"
        : "+r" (zero),
          "+m" (lock->locked)
        :
        : "memory"
    );
}

#endif /* BTATAS_H */
