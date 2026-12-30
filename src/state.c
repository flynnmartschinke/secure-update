#include <errno.h>
#include <inttypes.h>
#include <limits.h>
#include <stdio.h>
#include <string.h>

#include "state.h"

/* Builds "dir/name". Returns 0, or -1 if it doesn't fit. */
static int
make_path(char *path, size_t size, const char *dir, const char *name)
{
	int n = snprintf(path, size, "%s/%s", dir, name);

	return (n < 0 || (size_t)n >= size ? -1 : 0);
}

int
state_load(const char *dir, struct state *st)
{
	char path[PATH_MAX], line[32], expect[32];
	size_t n;
	FILE *f;

	if (make_path(path, sizeof(path), dir, "state") != 0)
		return (-1);
	if ((f = fopen(path, "r")) == NULL) {
		/* A new device has no state file yet. Slot a counts as active. */
		if (errno != ENOENT)
			return (-1);
		st->active = 'a';
		st->version = 0;
		return (0);
	}
	n = fread(line, 1, sizeof(line) - 1, f);
	if (ferror(f)) {
		fclose(f);
		return (-1);
	}
	fclose(f);
	line[n] = '\0';

	if (sscanf(line, "%c %10" SCNu32, &st->active, &st->version) != 2)
		return (-1);
	if ((st->active != 'a' && st->active != 'b') || st->version == 0)
		return (-1);
	/* The file must be exactly what state_save() would have written. */
	snprintf(expect, sizeof(expect), "%c %" PRIu32 "\n",
	    st->active, st->version);
	return (strcmp(line, expect) == 0 ? 0 : -1);
}

int
state_save(const char *dir, const struct state *st)
{
	char path[PATH_MAX];
	FILE *f;
	int ok;

	if (make_path(path, sizeof(path), dir, "state") != 0)
		return (-1);
	if ((f = fopen(path, "w")) == NULL)
		return (-1);
	ok = fprintf(f, "%c %" PRIu32 "\n", st->active, st->version) > 0;
	/* Some write errors only show up when the file is closed. */
	if (fclose(f) != 0)
		ok = 0;
	return (ok ? 0 : -1);
}

int
slot_write(const char *dir, char slot, const uint8_t *data, uint32_t len)
{
	char path[PATH_MAX], name[] = "slot_?";
	FILE *f;
	int ok;

	if (slot != 'a' && slot != 'b')
		return (-1);
	name[5] = slot;
	if (make_path(path, sizeof(path), dir, name) != 0)
		return (-1);
	if ((f = fopen(path, "wb")) == NULL)
		return (-1);
	ok = fwrite(data, 1, len, f) == len;
	if (fclose(f) != 0)
		ok = 0;
	return (ok ? 0 : -1);
}
