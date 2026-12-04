#!/usr/bin/env python3

import os
import matplotlib.pyplot as plt
import numpy as np

# S'assurer que le dossier results/ existe
os.makedirs("results", exist_ok=True)

# Nombre de threads testés (axe X)
threads = [2, 4, 8, 16, 32]
threads_lock = [1, 2, 4, 8, 16, 32]


# ==========================================
# 1. Graphique : Philosophes (POSIX vs TAS vs TATAS)
# ==========================================
data_philo = np.loadtxt("results/philosophes.csv", delimiter=",", skiprows=1)
mean_philo = np.mean(data_philo, axis=0)
std_philo = np.std(data_philo, axis=0)

data_philo_tas = np.loadtxt("results/philosophes_tas.csv", delimiter=",", skiprows=1)
mean_philo_tas = np.mean(data_philo_tas, axis=0)
std_philo_tas = np.std(data_philo_tas, axis=0)

data_philo_tatas = np.loadtxt("results/philosophes_tatas.csv", delimiter=",", skiprows=1)
mean_philo_tatas = np.mean(data_philo_tatas, axis=0)
std_philo_tatas = np.std(data_philo_tatas, axis=0)

fig1 = plt.figure()

plt.errorbar(threads, mean_philo, yerr=std_philo, color="blue", linewidth=1.5, linestyle="-", marker="o", capsize=4)
plt.errorbar(threads, mean_philo_tas, yerr=std_philo_tas, color="red", linewidth=1.5, linestyle="--", marker="s", capsize=4)
plt.errorbar(threads, mean_philo_tatas, yerr=std_philo_tatas, color="green", linewidth=1.5, linestyle="-.", marker="^", capsize=4)

plt.xticks(threads)
plt.xlabel("Nombre total de threads")
plt.ylim(bottom=0)
plt.ylabel("Temps d'exécution moyen [s]")
plt.title("Performances — Problème des Philosophes")
plt.grid(True)
plt.legend(["POSIX (pthread_mutex)", "TAS", "TATAS"], loc="upper left")

plt.savefig("results/philosophes.png")
plt.savefig("results/philosophes.pdf")
plt.close()


# ==========================================
# 2. Graphique : Producteurs / Consommateurs (POSIX vs TAS vs TATAS)
# ==========================================
data_pc = np.loadtxt("results/producer_consumer.csv", delimiter=",", skiprows=1)
mean_pc = np.mean(data_pc, axis=0)
std_pc = np.std(data_pc, axis=0)

data_pc_tas = np.loadtxt("results/producer_consumer_tas.csv", delimiter=",", skiprows=1)
mean_pc_tas = np.mean(data_pc_tas, axis=0)
std_pc_tas = np.std(data_pc_tas, axis=0)

data_pc_tatas = np.loadtxt("results/producer_consumer_tatas.csv", delimiter=",", skiprows=1)
mean_pc_tatas = np.mean(data_pc_tatas, axis=0)
std_pc_tatas = np.std(data_pc_tatas, axis=0)

fig2 = plt.figure()

plt.errorbar(threads, mean_pc, yerr=std_pc, color="blue", linewidth=1.5, linestyle="-", marker="o", capsize=4)
plt.errorbar(threads, mean_pc_tas, yerr=std_pc_tas, color="red", linewidth=1.5, linestyle="--", marker="s", capsize=4)
plt.errorbar(threads, mean_pc_tatas, yerr=std_pc_tatas, color="green", linewidth=1.5, linestyle="-.", marker="^", capsize=4)

plt.xticks(threads)
plt.xlabel("Nombre total de threads")
plt.ylim(bottom=0)
plt.ylabel("Temps d'exécution moyen [s]")
plt.title("Performances — Producteurs / Consommateurs")
plt.grid(True)
plt.legend(["POSIX (mutex + sémaphores)", "TAS", "TATAS"], loc="upper right")

plt.savefig("results/producer_consumer.png")
plt.savefig("results/producer_consumer.pdf")
plt.close()


# ==========================================
# 3. Graphique : Lecteurs / Écrivains (POSIX vs TAS vs TATAS)
# ==========================================
data_rw = np.loadtxt("results/reader_writer.csv", delimiter=",", skiprows=1)
mean_rw = np.mean(data_rw, axis=0)
std_rw = np.std(data_rw, axis=0)

data_rw_tas = np.loadtxt("results/reader_writer_tas.csv", delimiter=",", skiprows=1)
mean_rw_tas = np.mean(data_rw_tas, axis=0)
std_rw_tas = np.std(data_rw_tas, axis=0)

data_rw_tatas = np.loadtxt("results/reader_writer_tatas.csv", delimiter=",", skiprows=1)
mean_rw_tatas = np.mean(data_rw_tatas, axis=0)
std_rw_tatas = np.std(data_rw_tatas, axis=0)

fig3 = plt.figure()

plt.errorbar(threads, mean_rw, yerr=std_rw, color="blue", linewidth=1.5, linestyle="-", marker="o", capsize=4)
plt.errorbar(threads, mean_rw_tas, yerr=std_rw_tas, color="red", linewidth=1.5, linestyle="--", marker="s", capsize=4)
plt.errorbar(threads, mean_rw_tatas, yerr=std_rw_tatas, color="green", linewidth=1.5, linestyle="-.", marker="^", capsize=4)

plt.xticks(threads)
plt.xlabel("Nombre total de threads")
plt.ylim(bottom=0)
plt.ylabel("Temps d'exécution moyen [s]")
plt.title("Performances — Lecteurs / Écrivains")
plt.grid(True)
plt.legend(["POSIX (mutex + sémaphores)", "TAS", "TATAS"], loc="upper left")

plt.savefig("results/reader_writer.png")
plt.savefig("results/reader_writer.pdf")
plt.close()


# ==========================================
# 4. Graphique : Comparaison des verrous (TAS vs TATAS)
# ==========================================
data_lock_tas = np.loadtxt("results/compare_lock_tas.csv", delimiter=",", skiprows=1)
mean_lock_tas = np.mean(data_lock_tas, axis=0)
std_lock_tas = np.std(data_lock_tas, axis=0)

data_lock_tatas = np.loadtxt("results/compare_lock_tatas.csv", delimiter=",", skiprows=1)
mean_lock_tatas = np.mean(data_lock_tatas, axis=0)
std_lock_tatas = np.std(data_lock_tatas, axis=0)

fig4 = plt.figure()

plt.errorbar(threads_lock, mean_lock_tas, yerr=std_lock_tas, color="red", linewidth=1.5, linestyle="--", marker="s", capsize=4)
plt.errorbar(threads_lock, mean_lock_tatas, yerr=std_lock_tatas, color="green", linewidth=1.5, linestyle="-.", marker="^", capsize=4)

plt.xticks(threads_lock)
plt.xlabel("Nombre total de threads")
plt.ylim(bottom=0)
plt.ylabel("Temps d'exécution moyen [s]")
plt.title("Comparaison des verrous — TAS vs TATAS")
plt.grid(True)
plt.legend(["TAS", "TATAS"], loc="upper left")

plt.savefig("results/compare_lock.png")
plt.savefig("results/compare_lock.pdf")
plt.close()
