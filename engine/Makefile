CC ?= cc
CFLAGS = -std=c11 -Wall -Wextra -Werror -O2
.PHONY: all test clean
all: bms
bms: main.c bms.c simulator.c bms.h simulator.h
	$(CC) $(CFLAGS) main.c bms.c simulator.c -o bms
bms_tests: tests.c bms.c simulator.c bms.h simulator.h
	$(CC) $(CFLAGS) tests.c bms.c simulator.c -lm -o bms_tests
test: bms_tests
	./bms_tests
clean:
	rm -f bms bms_tests
