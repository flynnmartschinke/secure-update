#ifndef PACKAGE_H
#define PACKAGE_H

#include <stddef.h>
#include <stdint.h>

#define PKG_HEADER_SIZE	16
#define PKG_SIG_SIZE	64
#define PKG_MAX_SIZE	(16 * 1024 * 1024)
#define PKG_FORMAT	1

struct package {
	uint32_t	 version;
	uint32_t	 payload_len;
	const uint8_t	*payload;
	const uint8_t	*sig;
};

/* Returns NULL if the package is well formed, or a reason if not. */
const char	*package_parse(const uint8_t *, size_t, struct package *);

#endif
