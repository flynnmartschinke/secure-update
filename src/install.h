#ifndef INSTALL_H
#define INSTALL_H

#include "package.h"

/*
 * Installs a package that has already been checked.
 * Returns NULL if it worked, or a reason if not.
 */
const char	*package_install(const char *, const struct package *);

#endif
