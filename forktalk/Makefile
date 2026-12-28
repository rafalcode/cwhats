CC=gcc
CFLAGS=-g -Wall
SPECLIBS=
EXECUTABLES=p1rfa p2rfa

p1rfa: p1rfa.c
	${CC} ${CFLAGS} -o $@ $^

p2rfa: p2rfa.c
	${CC} ${CFLAGS} -o $@ $^

.PHONY: clean

clean:
	rm -f ${EXECUTABLES}
