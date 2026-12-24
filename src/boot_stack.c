#include "common.h"

/* crt0 subtracts this stack reserve from the top of RAM before sizing the heap. */
u32 bootStackBytes = 0x8000;
