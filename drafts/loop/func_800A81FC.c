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

extern struct G800BB966 D_800BB966;
extern void (*D_800BB960)();
extern char D_80025154[];
extern char D_80025160[];
extern char D_80025174[];

void func_800A81FC(char *name, RECT *r)
{
    switch (D_800BB966.mode) {
    case 1:
        if (r->w > D_800BB966.maxX) goto bad;
        if (r->w + r->x > D_800BB966.maxX) goto bad;
        if (r->y > D_800BB966.maxY) goto bad;
        if (r->y + r->h > D_800BB966.maxY) goto bad;
        if (r->w <= 0) goto bad;
        if (r->x < 0) goto bad;
        if (r->y < 0) goto bad;
        if (r->h <= 0) goto bad;
        return;
    bad:
        D_800BB960(D_80025154, name);
        break;
    case 2:
        D_800BB960(D_80025174, name);
        break;
    default:
        return;
    }
    D_800BB960(D_80025160, r->x, r->y, r->w, r->h);
}
