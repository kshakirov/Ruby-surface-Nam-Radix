CC = gcc-15
CFLAGS = -std=c23

all:
	$(CC) $(CFLAGS) arena.c machine.c main.c -o spatial-vm
test_assignment: 
	$(CC) $(CFLAGS) arena.c machine.c test/etude_02_assignment.c  -o test/test_assignment
test_method: 
	$(CC) $(CFLAGS) arena.c machine.c test/etude_03_method.c  -o test/test_method
