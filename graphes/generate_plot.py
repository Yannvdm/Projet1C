#!/usr/bin/env python3

import os
import matplotlib.pyplot as plt
import numpy as np

# est ce que le dossier existe
os.makedirs("results", exist_ok=True)

# Nombre de threads testés axe x
threads = [2, 4, 8, 16, 32]


# 1. Graphique : Philosophes

data_philo = np.loadtxt("results/philosophes.csv", delimiter=",", skiprows=1) #on skip l'entete du fichier csv
mean_philo = np.mean(data_philo, axis=0)
std_philo = np.std(data_philo, axis=0)

fig1 = plt.figure()

plt.errorbar(threads, mean_philo, yerr=std_philo, color="blue", linewidth=1.5, linestyle="-", marker="o", capsize=4)

plt.xticks(threads)
plt.xlabel("Nombre total de threads")
plt.ylim(bottom=0)
plt.ylabel("Temps d'exécution moyen [s]")
plt.title("Performances — Problème des Philosophes")
plt.grid(True)
plt.legend(["POSIX (pthread_mutex)"], loc="upper left")

plt.savefig("results/philosophes.png")
plt.savefig("results/philosophes.pdf")
plt.close()


# 2. Graphique : Producteurs / Consommateurs

data_pc = np.loadtxt("results/producer_consumer.csv", delimiter=",", skiprows=1)
mean_pc = np.mean(data_pc, axis=0)
std_pc = np.std(data_pc, axis=0)

fig2 = plt.figure()

plt.errorbar(threads, mean_pc, yerr=std_pc, color="red", linewidth=1.5, linestyle="-", marker="s", capsize=4)

plt.xticks(threads)
plt.xlabel("Nombre total de threads")
plt.ylim(bottom=0)
plt.ylabel("Temps d'exécution moyen [s]")
plt.title("Performances — Producteurs / Consommateurs")
plt.grid(True)
plt.legend(["POSIX (mutex + sémaphores)"], loc="upper left")

plt.savefig("results/producer_consumer.png")
plt.savefig("results/producer_consumer.pdf")
plt.close()


# 3. Graphique : Lecteurs / Écrivains

data_rw = np.loadtxt("results/reader_writer.csv", delimiter=",", skiprows=1)
mean_rw = np.mean(data_rw, axis=0)
std_rw = np.std(data_rw, axis=0)

fig3 = plt.figure()

plt.errorbar(threads, mean_rw, yerr=std_rw, color="green", linewidth=1.5, linestyle="-", marker="^", capsize=4)

plt.xticks(threads)
plt.xlabel("Nombre total de threads")
plt.ylim(bottom=0)
plt.ylabel("Temps d'exécution moyen [s]")
plt.title("Performances — Lecteurs / Écrivains")
plt.grid(True)
plt.legend(["POSIX (mutex + sémaphores)"], loc="upper left")

plt.savefig("results/reader_writer.png")
plt.savefig("results/reader_writer.pdf")
plt.close()
