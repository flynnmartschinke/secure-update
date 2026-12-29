CC = clang
CFLAGS = -Wall -Wextra -Werror -g -fsanitize=address,undefined

all: device-sim pack

device-sim: src/device.c src/package.c src/package.h
	$(CC) $(CFLAGS) src/device.c src/package.c -o $@

pack: src/pack.c src/package.h
	$(CC) $(CFLAGS) src/pack.c -o $@

test: all
	sh tests/run_tests.sh
	python3 tests/test_inspect_package.py

clean:
	rm -f device-sim pack

.PHONY: all test clean
