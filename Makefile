CC     ?= gcc
CFLAGS ?= -Wall -Wextra -O0 -pthread

# ============================================================
# Cible par défaut : compile tout
# ============================================================
all: philosophes producer_consumer reader_writer \
     philosophes_tas producer_consumer_tas reader_writer_tas \
     philosophes_tatas producer_consumer_tatas reader_writer_tatas \
     compare_lock

# ============================================================
# Partie 1 — Primitives POSIX
# ============================================================
philosophes: src/part1/philosophes.c
	$(CC) $(CFLAGS) -o $@ $<

producer_consumer: src/part1/producer_consumer.c
	$(CC) $(CFLAGS) -o $@ $<

reader_writer: src/part1/reader_writer.c
	$(CC) $(CFLAGS) -o $@ $<

# ============================================================
# Partie 2 — TAS (Test-And-Set)
# ============================================================
philosophes_tas: src/part2/tas/philosophes_tas.c
	$(CC) $(CFLAGS) -Isrc/part2/tas -o $@ $<

producer_consumer_tas: src/part2/tas/producer_consumer_tas.c
	$(CC) $(CFLAGS) -Isrc/part2/tas -o $@ $<

reader_writer_tas: src/part2/tas/reader_writer_tas.c
	$(CC) $(CFLAGS) -Isrc/part2/tas -o $@ $<

# ============================================================
# Partie 2 — TATAS (Test-And-Test-And-Set)
# ============================================================
philosophes_tatas: src/part2/tatas/philosophes_tatas.c
	$(CC) $(CFLAGS) -Isrc/part2/tatas -o $@ $<

producer_consumer_tatas: src/part2/tatas/producer_consumer_tatas.c
	$(CC) $(CFLAGS) -Isrc/part2/tatas -o $@ $<

reader_writer_tatas: src/part2/tatas/reader_writer_tatas.c
	$(CC) $(CFLAGS) -Isrc/part2/tatas -o $@ $<

# ============================================================
# Partie 2 — Benchmark comparatif TAS vs TATAS
# compare_lock inclut les deux headers, d'où -I sur les deux dossiers
# ============================================================
compare_lock: src/part2/compare_lock.c
	$(CC) $(CFLAGS) -Isrc/part2/tas -Isrc/part2/tatas -o $@ $<

# ============================================================
# test : lance toutes les expériences
# ============================================================
test:
	bash src/part1/benchmark_part1.sh
	bash src/part2/tas/benchmark_tas.sh
	bash src/part2/tatas/benchmark_tatas.sh
	bash src/part2/benchmark_compare_lock.sh
	python3 graphes/generate_plot.py

# ============================================================
# clean : supprime tous les exécutables et fichiers générés
# ============================================================
clean:
	rm -f philosophes producer_consumer reader_writer
	rm -f philosophes_tas producer_consumer_tas reader_writer_tas
	rm -f philosophes_tatas producer_consumer_tatas reader_writer_tatas
	rm -f compare_lock
	rm -rf tmp *.log
