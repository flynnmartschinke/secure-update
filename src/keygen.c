#include <fcntl.h>
#include <sodium.h>
#include <stdio.h>
#include <unistd.h>

#include "sign.h"

/* Creates a new file, and refuses to replace one that exists. */
static int
write_new(const char *path, const uint8_t *data, size_t size, mode_t mode)
{
	ssize_t n;
	int fd;

	if ((fd = open(path, O_WRONLY | O_CREAT | O_EXCL, mode)) == -1) {
		perror(path);
		return (-1);
	}
	n = write(fd, data, size);
	if (close(fd) != 0 || n < 0 || (size_t)n != size) {
		fprintf(stderr, "keygen: could not write %s\n", path);
		unlink(path);
		return (-1);
	}
	return (0);
}

int
main(int argc, char *argv[])
{
	uint8_t pk[PUBLIC_KEY_SIZE], sk[SECRET_KEY_SIZE];
	int failed;

	if (argc != 3) {
		fprintf(stderr, "usage: keygen secret.key public.pub\n");
		return (2);
	}
	if (sodium_init() < 0 || crypto_sign_keypair(pk, sk) != 0) {
		fprintf(stderr, "keygen: could not make keys\n");
		return (1);
	}
	/* 0600: only you can read the secret key. */
	failed = write_new(argv[1], sk, sizeof(sk), 0600) != 0;
	sodium_memzero(sk, sizeof(sk));
	if (failed)
		return (1);
	if (write_new(argv[2], pk, sizeof(pk), 0644) != 0) {
		unlink(argv[1]);
		return (1);
	}
	printf("made %s (keep secret) and %s\n", argv[1], argv[2]);
	return (0);
}
