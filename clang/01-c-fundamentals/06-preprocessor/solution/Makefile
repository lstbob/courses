CC = gcc
CFLAGS = -Wall -Wextra -std=c17
LDFLAGS =

SRCS = main.c logger.c
OBJS = $(SRCS:.c=.o)

.PHONY: all debug release clean

all: release

debug: CFLAGS += -g -DLOG_LEVEL=3
debug: program

release: CFLAGS += -O2 -DLOG_LEVEL=1
release: program

program: $(OBJS)
	$(CC) $(LDFLAGS) -o $@ $^

%.o: %.c logger.h
	$(CC) $(CFLAGS) -c -o $@ $<

clean:
	rm -f *.o program
