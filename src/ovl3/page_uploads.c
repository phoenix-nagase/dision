#include "common.h"
#include "psyq/libgpu.h"

RECT ovl3FirstClear = {0};
RECT ovl3SecondClear = {0};

/* Page zero holds the palette. Image pages use the same index in both arrays. */
RECT ovl3PageRects[10] = {{0}};
u_long *ovl3PageSources[10] = {0};
int ovl3ScrollStep = 0;
