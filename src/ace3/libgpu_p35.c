#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "sdk_internal.h"

/* Builds the packet header that loads rect into the frame buffer. */
void SetDrawLoad(DR_LOAD *p, RECT *r) {
    int n = (r->w * r->h + 1) / 2;
    int len = n + 4;
    if ((unsigned)n >= 13)
        len = 0;
    setlen(p, len);
    p->code[0] = 0xA0000000;
    p->code[1] = *(unsigned int *)&r->x;
    p->code[2] = *(unsigned int *)&r->w;
    p->code[len - 1] = 0x1000000;
}
