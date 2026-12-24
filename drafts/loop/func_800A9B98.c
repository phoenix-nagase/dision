/* claude-sonnet-5-5, round 1 of 4: 128 word(s) differ */
#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "psyq/libspu.h"
#include "psyq/libpress.h"
#include "sdk_internal.h"

extern volatile unsigned int *D_800BBA74;
extern volatile unsigned int *D_800BBA78;
extern volatile unsigned int *D_800BBA70;
extern volatile unsigned int *D_800BBA68;
extern volatile unsigned int *D_800BBA6C;
extern short gpuFrameWidth;
extern short gpuFrameHeight;

int StoreImage_(RECT *rect, unsigned int *p);

int func_800A9B98(RECT *rect, unsigned int *p)
{
    int n, nb, r;
    gpuArmTimeout();
    if (rect->w < 0) {
        rect->w = 0;
    } else if (rect->w > gpuFrameWidth) {
        rect->w = gpuFrameWidth;
    }
    if (rect->h < 0) {
        rect->h = 0;
    } else if (rect->h > gpuFrameHeight) {
        rect->h = gpuFrameHeight;
    }
    n = (rect->w * rect->h + 1) / 2;
    nb = (rect->w * rect->h + 1) / 32;
    if (n <= 0) {
        return -1;
    }
    r = n - nb * 16;
    if (!(*D_800BBA6C & 0x4000000)) {
        do {
            if (func_800AA6FC()) return -1;
        } while (!(*D_800BBA6C & 0x4000000));
    }
    *D_800BBA6C = 0x4000000;
    *D_800BBA68 = 0x1000000;
    *D_800BBA68 = 0xC0000000;
    *D_800BBA68 = *(unsigned int *)rect;
    *D_800BBA68 = *((unsigned int *)rect + 1);
    if (!(*D_800BBA6C & 0x8000000)) {
        do {
            if (func_800AA6FC()) return -1;
        } while (!(*D_800BBA6C & 0x8000000));
    }
    while (r-- != -1) {
        *p++ = *D_800BBA68;
    }
    if (nb) {
        *D_800BBA6C = 0x4000003;
        *D_800BBA70 = (unsigned int)p;
        *D_800BBA74 = (nb << 16) | 0x10;
        *D_800BBA78 = 0x1000200;
    }
    return 0;
}
