.PHONY: all test clean

CC ?= cc
CFLAGS ?= -std=c89 -pedantic -Wall -Wextra -Werror -O2

all: test

build/test_credit_crawl: tests/test_credit_crawl.c src/credit_crawl.c include/dosgame/credit_crawl.h
	mkdir -p build
	$(CC) $(CFLAGS) -Iinclude tests/test_credit_crawl.c src/credit_crawl.c -o $@

test: build/test_credit_crawl
	./build/test_credit_crawl

clean:
	rm -rf build
