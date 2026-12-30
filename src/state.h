#ifndef STATE_H
#define STATE_H

#include <stdint.h>

/*
 * The device is a folder with three files:
 *   slot_a, slot_b	the software in each slot
 *   state		the active slot and its version, such as "a 2"
 */
struct state {
	char		 active;	/* 'a' or 'b' */
	uint32_t	 version;	/* 0 means nothing installed yet */
};

/* Each returns 0, or -1 if it can't. */
int	state_load(const char *, struct state *);
int	state_save(const char *, const struct state *);
int	slot_write(const char *, char, const uint8_t *, uint32_t);

#endif
