#include "common.h"

/* Two consecutive four-sector reads use separate halves of the same arena. */
static u_long cdReadBuffers[2][4 * 2048 / sizeof(u_long)];
