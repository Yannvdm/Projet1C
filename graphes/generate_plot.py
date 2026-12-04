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
fig1 = plt.figure()
legend_philo = []

if os.path.exists("results/philosophes.csv"):
    data_philo = np.loadtxt("results/philosophes.csv", delimiter=",", skiprows=1)
    plt.errorbar(threads, np.mean(data_philo, axis=0), yerr=np.std(data_philo, axis=0), color="blue", linewidth=1.5, linestyle="-", marker="o", capsize=4)
    legend_philo.append("POSIX (pthread_mutex)")

if os.path.exists("results/philosophes_tas.csv"):
    data_philo_tas = np.loadtxt("results/philosophes_tas.csv", delimiter=",", skiprows=1)
    plt.errorbar(threads, np.mean(data_philo_tas, axis=0), yerr=np.std(data_philo_tas, axis=0), color="red", linewidth=1.5, linestyle="--", marker="s", capsize=4)
    legend_philo.append("TAS")

if os.path.exists("results/philosophes_tatas.csv"):
    data_philo_tatas = np.loadtxt("results/philosophes_tatas.csv", delimiter=",", skiprows=1)
    plt.errorbar(threads, np.mean(data_philo_tatas, axis=0), yerr=np.std(data_philo_tatas, axis=0), color="green", linewidth=1.5, linestyle="-.", marker="^", capsize=4)
    legend_philo.append("TATAS")

if legend_philo:
    plt.xticks(threads)
    plt.xlabel("Nombre total de threads")
    plt.ylim(bottom=0)
    plt.ylabel("Temps d'exécution moyen [s]")
    plt.title("Performances — Problème des Philosophes")
    plt.grid(True)
    plt.legend(legend_philo, loc="upper left")
    plt.savefig("results/philosophes.png")
    plt.savefig("results/philosophes.pdf")
plt.close()


# ==========================================
# 2. Graphique : Producteurs / Consommateurs (POSIX vs TAS vs TATAS)
# ==========================================
fig2 = plt.figure()
legend_pc = []

if os.path.exists("results/producer_consumer.csv"):
    data_pc = np.loadtxt("results/producer_consumer.csv", delimiter=",", skiprows=1)
    plt.errorbar(threads, np.mean(data_pc, axis=0), yerr=np.std(data_pc, axis=0), color="blue", linewidth=1.5, linestyle="-", marker="o", capsize=4)
    legend_pc.append("POSIX (mutex + sémaphores)")

if os.path.exists("results/producer_consumer_tas.csv"):
    data_pc_tas = np.loadtxt("results/producer_consumer_tas.csv", delimiter=",", skiprows=1)
    plt.errorbar(threads, np.mean(data_pc_tas, axis=0), yerr=np.std(data_pc_tas, axis=0), color="red", linewidth=1.5, linestyle="--", marker="s", capsize=4)
    legend_pc.append("TAS")

if os.path.exists("results/producer_consumer_tatas.csv"):
    data_pc_tatas = np.loadtxt("results/producer_consumer_tatas.csv", delimiter=",", skiprows=1)
    plt.errorbar(threads, np.mean(data_pc_tatas, axis=0), yerr=np.std(data_pc_tatas, axis=0), color="green", linewidth=1.5, linestyle="-.", marker="^", capsize=4)
    legend_pc.append("TATAS")

if legend_pc:
    plt.xticks(threads)
    plt.xlabel("Nombre total de threads")
    plt.ylim(bottom=0)
    plt.ylabel("Temps d'exécution moyen [s]")
    plt.title("Performances — Producteurs / Consommateurs")
    plt.grid(True)
    plt.legend(legend_pc, loc="upper right")
    plt.savefig("results/producer_consumer.png")
    plt.savefig("results/producer_consumer.pdf")
plt.close()


# ==========================================
# 3. Graphique : Lecteurs / Écrivains (POSIX vs TAS vs TATAS)
# ==========================================
fig3 = plt.figure()
legend_rw = []

if os.path.exists("results/reader_writer.csv"):
    data_rw = np.loadtxt("results/reader_writer.csv", delimiter=",", skiprows=1)
    plt.errorbar(threads, np.mean(data_rw, axis=0), yerr=np.std(data_rw, axis=0), color="blue", linewidth=1.5, linestyle="-", marker="o", capsize=4)
    legend_rw.append("POSIX (mutex + sémaphores)")

if os.path.exists("results/reader_writer_tas.csv"):
    data_rw_tas = np.loadtxt("results/reader_writer_tas.csv", delimiter=",", skiprows=1)
    plt.errorbar(threads, np.mean(data_rw_tas, axis=0), yerr=np.std(data_rw_tas, axis=0), color="red", linewidth=1.5, linestyle="--", marker="s", capsize=4)
    legend_rw.append("TAS")

if os.path.exists("results/reader_writer_tatas.csv"):
    data_rw_tatas = np.loadtxt("results/reader_writer_tatas.csv", delimiter=",", skiprows=1)
    plt.errorbar(threads, np.mean(data_rw_tatas, axis=0), yerr=np.std(data_rw_tatas, axis=0), color="green", linewidth=1.5, linestyle="-.", marker="^", capsize=4)
    legend_rw.append("TATAS")

if legend_rw:
    plt.xticks(threads)
    plt.xlabel("Nombre total de threads")
    plt.ylim(bottom=0)
    plt.ylabel("Temps d'exécution moyen [s]")
    plt.title("Performances — Lecteurs / Écrivains")
    plt.grid(True)
    plt.legend(legend_rw, loc="upper left")
    plt.savefig("results/reader_writer.png")
    plt.savefig("results/reader_writer.pdf")
plt.close()


# ==========================================
# 4. Graphique : Comparaison des verrous (TAS vs TATAS)
# ==========================================
fig4 = plt.figure()
legend_lock = []

if os.path.exists("results/compare_lock_tas.csv"):
    data_lock_tas = np.loadtxt("results/compare_lock_tas.csv", delimiter=",", skiprows=1)
    plt.errorbar(threads_lock, np.mean(data_lock_tas, axis=0), yerr=np.std(data_lock_tas, axis=0), color="red", linewidth=1.5, linestyle="--", marker="s", capsize=4)
    legend_lock.append("TAS")

if os.path.exists("results/compare_lock_tatas.csv"):
    data_lock_tatas = np.loadtxt("results/compare_lock_tatas.csv", delimiter=",", skiprows=1)
    plt.errorbar(threads_lock, np.mean(data_lock_tatas, axis=0), yerr=np.std(data_lock_tatas, axis=0), color="green", linewidth=1.5, linestyle="-.", marker="^", capsize=4)
    legend_lock.append("TATAS")

if legend_lock:
    plt.xticks(threads_lock)
    plt.xlabel("Nombre total de threads")
    plt.ylim(bottom=0)
    plt.ylabel("Temps d'exécution moyen [s]")
    plt.title("Comparaison des verrous — TAS vs TATAS")
    plt.grid(True)
    plt.legend(legend_lock, loc="upper left")
    plt.savefig("results/compare_lock.png")
    plt.savefig("results/compare_lock.pdf")
plt.close()
