#include <string.h>

#include "package.h"

/* Read a 4-byte little-endian number, one byte at a time. */
static uint32_t
read_u32(const uint8_t *p)
{
	return ((uint32_t)p[0] | (uint32_t)p[1] << 8 |
	    (uint32_t)p[2] << 16 | (uint32_t)p[3] << 24);
}

const char *
package_parse(const uint8_t *buf, size_t len, struct package *pkg)
{
	/*
	 * if len is too small to hold a header and a signature,
	 * return ("file is too short"). Then delete the (void)len line.
	 */
	// whats the smallest len that could hold both a header and sig?
	if (len < (PKG_HEADER_SIZE + PKG_SIG_SIZE)) {
            return ("file is too short"); 
	}

	if (memcmp(buf, "SUPD", 4) != 0)
		return ("not an update package");
	if (read_u32(buf + 4) != PKG_FORMAT)
		return ("unknown format version");

	pkg->version = read_u32(buf + 8);
	if (pkg->version == 0) {
	    return ("bad version number");
	}
	pkg->payload_len = read_u32(buf + 12);

	/*
	 * TODO 2: if payload_len is not exactly the space left in the file
	 * after the header and signature, return ("wrong payload length").
	 */
	
	if (pkg->payload_len != (len - (PKG_HEADER_SIZE + PKG_SIG_SIZE))) {
	    return ("wrong payload length");
	}
	pkg->payload = buf + PKG_HEADER_SIZE;
	pkg->sig = pkg->payload + pkg->payload_len;
	return (NULL);
}
