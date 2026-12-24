/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: size differs: retail 284, built 288 (57 word(s) differ word by word) */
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

struct GpuSysState {
    u8 flag;
    s16 w;
    s16 h;
};

extern struct GpuSysState gpuDebugLevel;
extern void (*gpuDebugPrint)();
extern char gpuBadRectFormat[];
extern char gpuRectCoordsFormat[];
extern char gpuLabelPrefixFormat[];

void func_80125D2C(char *name, RECT *rect)
{
    if (gpuDebugLevel.flag == 1) {
        if (rect->w > gpuDebugLevel.w ||
            rect->w + rect->x > gpuDebugLevel.w ||
            rect->y > gpuDebugLevel.h ||
            rect->y + rect->h > gpuDebugLevel.h ||
            rect->w <= 0 ||
            rect->x < 0 ||
            rect->y < 0 ||
            rect->h <= 0) {
            gpuDebugPrint(gpuBadRectFormat, name);
        } else {
            return;
        }
    } else if (gpuDebugLevel.flag == 2) {
        gpuDebugPrint(gpuLabelPrefixFormat, name);
    } else {
        return;
    }

    gpuDebugPrint(gpuRectCoordsFormat, rect->x, rect->y, rect->w, rect->h);
}
