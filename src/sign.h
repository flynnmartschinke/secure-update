#ifndef SIGN_H
#define SIGN_H

#include <stddef.h>
#include <stdint.h>

#include "package.h"

#define PUBLIC_KEY_SIZE	32
#define SECRET_KEY_SIZE	64

/* Reads a key file of exactly this size. Returns 0, or -1 if it can't. */
int		 read_key(const char *, uint8_t *, size_t);

/* Fills in the signature. Returns 0, or -1 if it can't. */
int		 package_sign(uint8_t *, const uint8_t *, uint32_t,
		    const uint8_t *);

/* Returns NULL if the signature is genuine, or a reason if not. */
const char	*package_verify(const uint8_t *, const struct package *,
		    const uint8_t *);

#endif
