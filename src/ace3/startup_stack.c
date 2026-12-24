#include "common.h"

/* crt0 subtracts the stack reserve before sizing the heap. */
u32 residentStackBytes = 0x8000;
