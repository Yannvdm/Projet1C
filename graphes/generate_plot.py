#!/usr/bin/env python3
"""
generate_plot.py — Génération de tous les graphiques de performance

Partie 1 (3 graphiques) : POSIX pthread_mutex + sémaphores POSIX
Partie 2 (4 graphiques) :
  - Philosophes      : POSIX vs TAS vs TATAS
  - Prod/Conso       : POSIX vs TAS vs TATAS
  - Lecteurs/Écrivains : POSIX vs TAS vs TATAS
  - compare_lock     : TAS vs TATAS (tâche 2.2 & 2.3)
"""

import os
import numpy as np
import matplotlib.pyplot as plt

os.makedirs("results", exist_ok=True)

# Axes x
threads_32  = [2, 4, 8, 16, 32]   # configs Partie 1 & 2.5
threads_cl  = [1, 2, 4, 8, 16, 32] # configs compare_lock (Tâche 2.2)


# ------------------------------------------------------------------ #
# Utilitaire : charge un CSV et retourne (mean, std) par colonne      #
# ------------------------------------------------------------------ #
def load_csv(path):
    """Charge un fichier CSV (avec en-tête) et retourne (mean, std)."""
    data = np.loadtxt(path, delimiter=",", skiprows=1)
    if data.ndim == 1:
        data = data.reshape(1, -1)
    return np.mean(data, axis=0), np.std(data, axis=0)


# ------------------------------------------------------------------ #
# Partie 1 — Graphiques POSIX uniquement                             #
# ------------------------------------------------------------------ #

# 1. Philosophes POSIX
mean, std = load_csv("results/philosophes.csv")
fig, ax = plt.subplots()
ax.errorbar(threads_32, mean, yerr=std, color="blue",
            linewidth=1.5, linestyle="-", marker="o", capsize=4,
            label="POSIX (pthread_mutex)")
ax.set_xticks(threads_32)
ax.set_xlabel("Nombre total de threads")
ax.set_ylabel("Temps d'exécution moyen [s]")
ax.set_ylim(bottom=0)
ax.set_title("Performances — Problème des Philosophes (Partie 1)")
ax.grid(True)
ax.legend(loc="upper left")
fig.savefig("results/philosophes.png")
fig.savefig("results/philosophes.pdf")
plt.close(fig)

# 2. Producteurs/Consommateurs POSIX
mean, std = load_csv("results/producer_consumer.csv")
fig, ax = plt.subplots()
ax.errorbar(threads_32, mean, yerr=std, color="red",
            linewidth=1.5, linestyle="-", marker="s", capsize=4,
            label="POSIX (mutex + sémaphores)")
ax.set_xticks(threads_32)
ax.set_xlabel("Nombre total de threads")
ax.set_ylabel("Temps d'exécution moyen [s]")
ax.set_ylim(bottom=0)
ax.set_title("Performances — Producteurs/Consommateurs (Partie 1)")
ax.grid(True)
ax.legend(loc="upper left")
fig.savefig("results/producer_consumer.png")
fig.savefig("results/producer_consumer.pdf")
plt.close(fig)

# 3. Lecteurs/Écrivains POSIX
mean, std = load_csv("results/reader_writer.csv")
fig, ax = plt.subplots()
ax.errorbar(threads_32, mean, yerr=std, color="green",
            linewidth=1.5, linestyle="-", marker="^", capsize=4,
            label="POSIX (mutex + sémaphores)")
ax.set_xticks(threads_32)
ax.set_xlabel("Nombre total de threads")
ax.set_ylabel("Temps d'exécution moyen [s]")
ax.set_ylim(bottom=0)
ax.set_title("Performances — Lecteurs/Écrivains (Partie 1)")
ax.grid(True)
ax.legend(loc="upper left")
fig.savefig("results/reader_writer.png")
fig.savefig("results/reader_writer.pdf")
plt.close(fig)


# ------------------------------------------------------------------ #
# Partie 2 — Graphiques comparatifs (POSIX vs TAS vs TATAS)          #
# ------------------------------------------------------------------ #

# Couleurs et marqueurs par implémentation
STYLES = {
    "POSIX":  {"color": "blue",   "marker": "o", "linestyle": "-"},
    "TAS":    {"color": "orange", "marker": "s", "linestyle": "--"},
    "TATAS":  {"color": "red",    "marker": "^", "linestyle": "-."},
}


def plot_comparison(title, filename, posix_csv, tas_csv, tatas_csv, threads):
    """Trace un graphique comparant POSIX, TAS et TATAS."""
    fig, ax = plt.subplots()
    for label, csv_path in [("POSIX", posix_csv), ("TAS", tas_csv), ("TATAS", tatas_csv)]:
        try:
            m, s = load_csv(csv_path)
            ax.errorbar(threads, m, yerr=s, capsize=4, linewidth=1.5,
                        label=label, **STYLES[label])
        except FileNotFoundError:
            print(f"[WARN] Fichier manquant : {csv_path} — courbe ignorée")
    ax.set_xticks(threads)
    ax.set_xlabel("Nombre total de threads")
    ax.set_ylabel("Temps d'exécution moyen [s]")
    ax.set_ylim(bottom=0)
    ax.set_title(title)
    ax.grid(True)
    ax.legend(loc="upper left")
    fig.savefig(f"results/{filename}.png")
    fig.savefig(f"results/{filename}.pdf")
    plt.close(fig)
    print(f"[OK] {filename}.png sauvegardé")


# Philosophes — POSIX vs TAS vs TATAS
plot_comparison(
    title    = "Performances — Philosophes (POSIX vs TAS vs TATAS)",
    filename = "philosophes_compare",
    posix_csv= "results/philosophes.csv",
    tas_csv  = "results/philosophes_tas.csv",
    tatas_csv= "results/philosophes_tatas.csv",
    threads  = threads_32,
)

# Producteurs/Consommateurs — POSIX vs TAS vs TATAS
plot_comparison(
    title    = "Performances — Producteurs/Consommateurs (POSIX vs TAS vs TATAS)",
    filename = "producer_consumer_compare",
    posix_csv= "results/producer_consumer.csv",
    tas_csv  = "results/producer_consumer_tas.csv",
    tatas_csv= "results/producer_consumer_tatas.csv",
    threads  = threads_32,
)

# Lecteurs/Écrivains — POSIX vs TAS vs TATAS
plot_comparison(
    title    = "Performances — Lecteurs/Écrivains (POSIX vs TAS vs TATAS)",
    filename = "reader_writer_compare",
    posix_csv= "results/reader_writer.csv",
    tas_csv  = "results/reader_writer_tas.csv",
    tatas_csv= "results/reader_writer_tatas.csv",
    threads  = threads_32,
)


# ------------------------------------------------------------------ #
# Partie 2 — Tâches 2.2 & 2.3 : compare_lock (TAS vs TATAS)         #
# ------------------------------------------------------------------ #

fig, ax = plt.subplots()
for label, csv_path, style in [
    ("TAS",   "results/compare_lock_tas.csv",   STYLES["TAS"]),
    ("TATAS", "results/compare_lock_tatas.csv",  STYLES["TATAS"]),
]:
    try:
        m, s = load_csv(csv_path)
        ax.errorbar(threads_cl, m, yerr=s, capsize=4, linewidth=1.5,
                    label=label, **style)
    except FileNotFoundError:
        print(f"[WARN] Fichier manquant : {csv_path} — courbe ignorée")

ax.set_xticks(threads_cl)
ax.set_xlabel("Nombre de threads")
ax.set_ylabel("Temps d'exécution total [s]")
ax.set_ylim(bottom=0)
ax.set_title("Comparaison TAS vs TATAS — Sections critiques (32 768 au total)")
ax.grid(True)
ax.legend(loc="upper left")
fig.savefig("results/compare_lock.png")
fig.savefig("results/compare_lock.pdf")
plt.close(fig)
print("[OK] compare_lock.png sauvegardé")
