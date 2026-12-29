#include "types.h"

/* Each coordinate is read as a halfword at a separate word boundary. */
#define IMAGE(i, w, h, x, y, cx, cy) \
    short image##i##W __attribute__((aligned(4))) = w; \
    short image##i##H __attribute__((aligned(4))) = h; \
    short image##i##X __attribute__((aligned(4))) = x; \
    short image##i##Y __attribute__((aligned(4))) = y; \
    short image##i##ClutX __attribute__((aligned(4))) = cx; \
    short image##i##ClutY __attribute__((aligned(4))) = cy

IMAGE(0,  22, 204, 896, 256, 768, 3);
IMAGE(1,  18,  72, 928, 256, 784, 3);
IMAGE(2,  48,  24, 848, 256, 800, 3);
IMAGE(3,  32,  32, 928, 328, 816, 3);

#undef IMAGE
