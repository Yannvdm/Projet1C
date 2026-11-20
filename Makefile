CFLAGS = -Wall -Wextra -O0 -pthread

all: philo # ajouter prodcons et lectecr ici plus tard

philo: philo.c
	gcc $(CFLAGS) -o philo philo.c

clean:
	rm -f philo prodcons lectecr