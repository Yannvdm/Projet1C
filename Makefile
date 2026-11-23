CC ?= gcc
CFLAGS ?= -Wall -Wextra -O0 -pthread

# Cible par défaut (compile uniquement ce qui est prêt)
all: philosophes

# Partie 1
philosophes: src/part1/philosophes.c
	$(CC) $(CFLAGS) -o $@ $<

producer_consumer: src/part1/producer_consumer.c
	$(CC) $(CFLAGS) -o $@ $<

reader_writer: src/part1/reader_writer.c
	$(CC) $(CFLAGS) -o $@ $<

# Partie 2 - TAS
philosophes_tas: src/part2/tas/philosophes_tas.c
	$(CC) $(CFLAGS) -Isrc/part2/tas -o $@ $<

producer_consumer_tas: src/part2/tas/producer_consumer_tas.c
	$(CC) $(CFLAGS) -Isrc/part2/tas -o $@ $<

reader_writer_tas: src/part2/tas/reader_writer_tas.c
	$(CC) $(CFLAGS) -Isrc/part2/tas -o $@ $<

# Partie 2 - TATAS
philosophes_tatas: src/part2/tatas/philosophes_tatas.c
	$(CC) $(CFLAGS) -Isrc/part2/tatas -o $@ $<

producer_consumer_tatas: src/part2/tatas/producer_consumer_tatas.c
	$(CC) $(CFLAGS) -Isrc/part2/tatas -o $@ $<

reader_writer_tatas: src/part2/tatas/reader_writer_tatas.c
	$(CC) $(CFLAGS) -Isrc/part2/tatas -o $@ $<

# Partie 2 - Comparaison des verrous
compare_lock: src/part2/compare_lock.c
	$(CC) $(CFLAGS) -Isrc/part2 -o $@ $<

clean:
	rm -f philosophes producer_consumer reader_writer
	rm -f philosophes_tas producer_consumer_tas reader_writer_tas
	rm -f philosophes_tatas producer_consumer_tatas reader_writer_tatas
	rm -f compare_lock
	rm -f philo prodcons lectecr
	rm -rf tmp *.log
