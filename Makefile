flags=-O2 -Wall -std=c23
ldflags=-lbu

.PHONY: all clean

all: clean oops_in_c

oops_in_c: oops_in_c.o
	cc $(flags) $^ -o $@ $(ldflags)

oops_in_c.o: oops_in_c.c oops_in_c.h
	cc $(flags) -c $<

clean:
	rm -f *.o oops_in_c