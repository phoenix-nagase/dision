/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: size differs: retail 284, built 288 (60 word(s) differ word by word) */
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

struct G800BB966 {
    unsigned char mode;
    short maxX;
    short maxY;
};

extern struct G800BB966 gpuDebugLevel;
extern void (*gpuDebugPrint)();
extern char gpuBadRectFormat[];
extern char gpuRectCoordsFormat[];
extern char gpuLabelPrefixFormat[];

void func_800A81FC(char *name, RECT *r)
{
    switch (gpuDebugLevel.mode) {
    case 1:
        if (r->w > gpuDebugLevel.maxX) goto bad;
        if (r->w + r->x > gpuDebugLevel.maxX) goto bad;
        if (r->y > gpuDebugLevel.maxY) goto bad;
        if (r->y + r->h > gpuDebugLevel.maxY) goto bad;
        if (r->w <= 0) goto bad;
        if (r->x < 0) goto bad;
        if (r->y < 0) goto bad;
        if (r->h <= 0) goto bad;
        return;
    bad:
        gpuDebugPrint(gpuBadRectFormat, name);
        break;
    case 2:
        gpuDebugPrint(gpuLabelPrefixFormat, name);
        break;
    default:
        return;
    }
    gpuDebugPrint(gpuRectCoordsFormat, r->x, r->y, r->w, r->h);
}
