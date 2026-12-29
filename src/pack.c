#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "package.h"

#define MAX_PAYLOAD	(PKG_MAX_SIZE - PKG_HEADER_SIZE - PKG_SIG_SIZE)

/* Store v as 4 bytes, smallest part first. The opposite of read_u32(). */
static void
write_u32(uint8_t *p, uint32_t v)
{
	/* fill in p[0], p[1], p[2] and p[3] */
	p[0] = v & 0xff;
	p[1] = (v >> 8) & 0xff;
        p[2] = (v >> 16) & 0xff;
	p[3] = (v >> 24) & 0xff;

}

/* Returns 0 if everything was written, or -1 if something failed. */
static int
write_package(FILE *out, uint32_t version, const uint8_t *payload,
    uint32_t payload_len)
{
	uint8_t header[PKG_HEADER_SIZE] = { 0 };
	uint8_t sig[PKG_SIG_SIZE] = { 0 };

	memcpy(header, "SUPD", 4);
	write_u32(header + 4, PKG_FORMAT);
	write_u32(header + 8, version);
	write_u32(header + 12, payload_len);


	if (fwrite(header, 1, sizeof(header), out) != sizeof(header))
		return (-1);
	if (fwrite(payload, 1, payload_len, out) != payload_len)
		return (-1);
        if (fwrite(sig, 1, sizeof(sig), out) != sizeof(sig))
                return (-1);

	return (0);
}

int
main(int argc, char *argv[])
{
	unsigned long version;
	uint8_t *buf;
	size_t len;
	FILE *in, *out;
	char *end;
	int failed;

	if (argc != 4) {
		fprintf(stderr, "usage: pack input version output\n");
		return (2);
	}
	errno = 0;
	version = strtoul(argv[2], &end, 10);
	if (argv[2][0] < '0' || argv[2][0] > '9' || *end != '\0' ||
	    errno != 0 || version == 0 || version > UINT32_MAX) {
		fprintf(stderr, "pack: bad version number\n");
		return (2);
	}

	if ((in = fopen(argv[1], "rb")) == NULL) {
		perror(argv[1]);
		return (1);
	}
	if ((buf = malloc(MAX_PAYLOAD + 1)) == NULL) {
		perror("malloc");
		fclose(in);
		return (1);
	}
	len = fread(buf, 1, MAX_PAYLOAD + 1, in);
	failed = ferror(in);
	fclose(in);
	if (failed || len > MAX_PAYLOAD) {
		fprintf(stderr, "pack: input is unreadable or too large\n");
		free(buf);
		return (1);
	}

	if ((out = fopen(argv[3], "wb")) == NULL) {
		perror(argv[3]);
		free(buf);
		return (1);
	}
	failed = write_package(out, (uint32_t)version, buf, (uint32_t)len) != 0;
	/* fclose() can fail too, for example if the disk is full. */
	if (fclose(out) != 0)
		failed = 1;
	free(buf);
	if (failed) {
		fprintf(stderr, "pack: could not write the package\n");
		remove(argv[3]);
		return (1);
	}
	printf("packed version %lu, %zu byte payload\n", version, len);
	return (0);
}
