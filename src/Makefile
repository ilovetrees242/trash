CC = gcc
LDFLAGS = -lreadline
PREFIX = /usr/local
CFLAGS = -g

all: trash

trash: main.o builtins.o utils.o parser.o variables.o
	$(CC) $(CFLAGS) $(LDFLAGS) -o trash main.o builtins.o utils.o parser.o variables.o execute.o
main.o: main.c utils.h execute.o
	$(CC) $(CFLAGS) -c main.c -o main.o
builtins.o: builtins.c
	$(CC) $(CFLAGS) -c builtins.c -o builtins.o
utils.o: utils.h utils.c
	$(CC) $(CFLAGS) -c utils.c -o utils.o
parser.o: parser.c variables.o utils.h
	$(CC) $(CFLAGS) -c parser.c -o parser.o
variables.o: variables.c utils.h types.h
	$(CC) $(CFLAGS) -c variables.c -o variables.o
execute.o: execute.c types.h utils.h
	$(CC) $(CFLAGS) -c execute.c -o execute.o
	
clean:
	rm -f *.o 
	rm -f trash
install: trash
	install -v -m755 trash $(PREFIX)/bin
