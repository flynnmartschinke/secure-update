#include <stddef.h>

#include "install.h"
#include "state.h"

/* Which slot is NOT in use? active is 'a' or 'b'. */
static char
spare_slot(char active)
{

	if (active == 'a') {
	    return ('b');
	}
	if (active == 'b') {
	    return ('a');
	}

	return ('?');
}

const char *
package_install(const char *dir, const struct package *pkg)
{
	struct state now, next;

	if (state_load(dir, &now) != 0)
		return ("could not read the device state");

	next.active = spare_slot(now.active);
	next.version = pkg->version;

	if (slot_write(dir, next.active, pkg->payload, pkg->payload_len) != 0) {
            return ("could not write the slot");
        }

	if (state_save(dir, &next) != 0) {
	    return ("could not save the device state");
	}

	return (NULL);
}
