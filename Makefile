CC = clang
CFLAGS = -Wall -Wextra -Werror -g -fsanitize=address,undefined

all: device-sim pack keygen

DEVICE = src/device.c src/install.c src/package.c src/sign.c src/state.c

device-sim: $(DEVICE) src/install.h src/package.h src/sign.h src/state.h
	$(CC) $(CFLAGS) $(DEVICE) -o $@ -lsodium

pack: src/pack.c src/sign.c src/package.h src/sign.h
	$(CC) $(CFLAGS) src/pack.c src/sign.c -o $@ -lsodium

keygen: src/keygen.c src/sign.h
	$(CC) $(CFLAGS) src/keygen.c -o $@ -lsodium

test: all
	sh tests/run_tests.sh
	python3 tests/test_inspect_package.py

clean:
	rm -f device-sim pack keygen

.PHONY: all test clean
