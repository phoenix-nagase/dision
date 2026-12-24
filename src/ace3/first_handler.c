#include "common.h"
#include "psyq/kernel.h"

/* firstfile saves the device's handler until the first lookup restores it. */
int (*savedFirstHandler)(int *, char *, struct DIRENTRY *);
