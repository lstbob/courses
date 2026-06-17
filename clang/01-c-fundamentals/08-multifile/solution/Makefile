CC = gcc
CFLAGS = -Wall -Wextra -std=c17
AR = ar

SRCS = main.c hexdump.c
OBJS = $(SRCS:.c=.o)
LIB = libhexdump.a

.PHONY: all debug release clean

all: release

debug: CFLAGS += -g -DDEBUG
debug: program

release: CFLAGS += -O2
release: program

program: main.o $(LIB)
	$(CC) -o $@ main.o -L. -lhexdump

$(LIB): hexdump.o
	$(AR) rcs $@ $^

hexdump.o: hexdump.c hexdump.h
	$(CC) $(CFLAGS) -c -o $@ $<

main.o: main.c hexdump.h
	$(CC) $(CFLAGS) -c -o $@ $<

clean:
	rm -f *.o *.a program
