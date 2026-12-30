#include <sodium.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "install.h"
#include "package.h"
#include "sign.h"
#include "state.h"

static int
usage(void)
{
	fprintf(stderr, "usage: device-sim check package public.pub\n"
	    "       device-sim install device-folder package public.pub\n"
	    "       device-sim status device-folder\n");
	return (2);
}

static int
status(const char *dir)
{
	struct state st;

	if (state_load(dir, &st) != 0) {
		printf("ERROR: could not read the device state\n");
		return (1);
	}
	if (st.version == 0)
		printf("nothing installed yet\n");
	else
		printf("slot %c, version %u\n", st.active, st.version);
	return (0);
}

int
main(int argc, char *argv[])
{
	uint8_t public_key[PUBLIC_KEY_SIZE];
	struct package pkg;
	const char *dir, *error, *key_path, *pkg_path;
	uint8_t *buf;
	size_t len;
	FILE *f;

	if (argc == 3 && strcmp(argv[1], "status") == 0)
		return (status(argv[2]));
	if (argc == 4 && strcmp(argv[1], "check") == 0)
		dir = NULL;
	else if (argc == 5 && strcmp(argv[1], "install") == 0)
		dir = argv[2];
	else
		return (usage());
	pkg_path = argv[argc - 2];
	key_path = argv[argc - 1];

	if (sodium_init() < 0) {
		fprintf(stderr, "device-sim: could not start libsodium\n");
		return (2);
	}
	if (read_key(key_path, public_key, sizeof(public_key)) != 0) {
		fprintf(stderr, "device-sim: could not read the public key\n");
		return (2);
	}
	if ((f = fopen(pkg_path, "rb")) == NULL) {
		perror(pkg_path);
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
	/* Only check the signature once we know the shape is safe. */
	if (error == NULL)
		error = package_verify(buf, &pkg, public_key);
	fclose(f);

	if (error != NULL)
		printf("REJECTED: %s\n", error);
	else if (dir != NULL) {
		/* Install from the same buffer we just checked. */
		if ((error = package_install(dir, &pkg)) != NULL)
			printf("FAILED: %s\n", error);
		else
			printf("INSTALLED: version %u\n", pkg.version);
	} else
		printf("OK: version %u, %u byte payload\n",
		    pkg.version, pkg.payload_len);
	free(buf);
	return (error != NULL);
}
