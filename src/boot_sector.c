#include "common.h"

/* The loader reads the first sector separately from the executable body. */
u_long bootHeaderSector[2048 / sizeof(u_long)];
int bootReadState = 0;
u_long *bootHeaderBuffer = bootHeaderSector;
