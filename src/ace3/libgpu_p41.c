#include "common.h"
#include "psyq/libgpu.h"

void SetDrawMode(DR_MODE *p, int dfe, int dtd, int tpage, RECT *tw)
{
    setlen(p, 2);
    p->code[0] = 0xE1000000 | (dtd ? 0x200 : 0) | (dfe ? 0x400 : 0) | (tpage & 0x9FF);

    if (tw) {
        p->code[1] = (((tw->y & 0xFF) >> 3) << 15) | 0xE2000000
                   | (((tw->x & 0xFF) >> 3) << 10)
                   | (((-tw->h & 0xFF) >> 3) << 5)
                   | ((-tw->w & 0xFF) >> 3);
    } else {
        p->code[1] = 0;
    }
}
