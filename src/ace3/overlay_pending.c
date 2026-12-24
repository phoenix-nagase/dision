#include "common.h"

/* Set before the overlay read and cleared by its completion callback. */
int overlayReadPending;
