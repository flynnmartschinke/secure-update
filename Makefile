CC = clang
CFLAGS = -Wall -Wextra -Werror -g -fsanitize=address,undefined

device-sim: src/device.c src/package.c src/package.h
	$(CC) $(CFLAGS) src/device.c src/package.c -o $@

test: device-sim
	sh tests/run_tests.sh

clean:
	rm -f device-sim

.PHONY: test clean
