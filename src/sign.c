#include <sodium.h>
#include <stdio.h>

#include "sign.h"

_Static_assert(PUBLIC_KEY_SIZE == crypto_sign_PUBLICKEYBYTES, "key size");
_Static_assert(SECRET_KEY_SIZE == crypto_sign_SECRETKEYBYTES, "key size");
_Static_assert(PKG_SIG_SIZE == crypto_sign_BYTES, "signature size");

int
read_key(const char *path, uint8_t *key, size_t size)
{
	FILE *f;
	int ok;

	if ((f = fopen(path, "rb")) == NULL)
		return (-1);
	/* The file must hold the whole key and nothing after it. */
	ok = fread(key, 1, size, f) == size && fgetc(f) == EOF && !ferror(f);
	fclose(f);
	return (ok ? 0 : -1);
}

/*
 * How many bytes does the signature cover, counting from the very start
 * of the package? Signing and checking both use this, so they agree.
 */
static size_t
signed_size(uint32_t payload_len)
{
	return (PKG_HEADER_SIZE + payload_len);

}

/* buf holds the header with the payload straight after it. */
int
package_sign(uint8_t *sig, const uint8_t *buf, uint32_t payload_len,
    const uint8_t *secret_key)
{
	size_t n = signed_size(payload_len);

	if (crypto_sign_detached(sig, NULL, buf, n, secret_key) == 0) {
	    return (0);
	}

	return (-1);

}

const char *
package_verify(const uint8_t *buf, const struct package *pkg,
    const uint8_t *public_key)
{
	size_t n = signed_size(pkg->payload_len);

	if (crypto_sign_verify_detached(pkg->sig, buf, n, public_key) == 0) {
	    return (NULL);
	}

	return ("bad signature");

}
