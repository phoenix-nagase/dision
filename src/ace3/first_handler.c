#include "common.h"
#include "psyq/kernel.h"

/* firstfile saves the device's handler until the first lookup restores it. */
int (*D_800CBF88)(int *, char *, struct DIRENTRY *);
