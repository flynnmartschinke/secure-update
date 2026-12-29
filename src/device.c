#include <stdio.h>
#include <stdlib.h>

#include "package.h"

int
main(int argc, char *argv[])
{
	struct package pkg;
	const char *error;
	uint8_t *buf;
	size_t len;
	FILE *f;

	if (argc != 2) {
		fprintf(stderr, "usage: device-sim package\n");
		return (2);
	}
	if ((f = fopen(argv[1], "rb")) == NULL) {
		perror(argv[1]);
		return (2);
	}
	/* One spare byte lets us notice a file that is over the limit. */
	if ((buf = malloc(PKG_MAX_SIZE + 1)) == NULL) {
		perror("malloc");
		fclose(f);
		return (2);
	}
	len = fread(buf, 1, PKG_MAX_SIZE + 1, f);
	if (ferror(f))
		error = "could not read file";
	else if (len > PKG_MAX_SIZE)
		error = "file is too large";
	else
		error = package_parse(buf, len, &pkg);
	fclose(f);

	if (error != NULL)
		printf("REJECTED: %s\n", error);
	else
		printf("OK: version %u, %u byte payload\n",
		    pkg.version, pkg.payload_len);
	free(buf);
	return (error != NULL);
}
