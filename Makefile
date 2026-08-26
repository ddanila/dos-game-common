.PHONY: all test toolchain credits-starwars-crawl run-credits-starwars-crawl clean

CC ?= cc
CFLAGS ?= -std=c89 -pedantic -Wall -Wextra -Werror -O2

all: test

build/test_credit_crawl: tests/test_credit_crawl.c src/credit_crawl.c include/dosgame/credit_crawl.h
	mkdir -p build
	$(CC) $(CFLAGS) -Iinclude tests/test_credit_crawl.c src/credit_crawl.c -o $@

test: build/test_credit_crawl
	./build/test_credit_crawl

toolchain:
	bash tools/bootstrap-watcom.sh

credits-starwars-crawl: toolchain
	bash tools/build-credits-starwars-crawl.sh

run-credits-starwars-crawl: credits-starwars-crawl
	bash tools/run-credits-starwars-crawl.sh

clean:
	rm -rf build
