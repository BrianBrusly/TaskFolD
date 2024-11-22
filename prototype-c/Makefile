CC = gcc
CFLAGS = -pthread -Wall -Wextra

all: main

main: main.c task.o scheduler.o
	$(CC) $(CFLAGS) -o main main.c task.o scheduler.o

task.o: task.c task.h
	$(CC) $(CFLAGS) -c task.c

scheduler.o: scheduler.c scheduler.h task.h
	$(CC) $(CFLAGS) -c scheduler.c

clean:
	rm -f *.o main
