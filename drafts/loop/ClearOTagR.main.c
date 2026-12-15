/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: size differs: retail 172, built 176 (19 word(s) differ word by word) */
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

extern u8 D_80192F2A;
extern void (*D_80192F24)();
extern char D_80122A70[];
extern u_long D_80192FE8;
extern u_long D_80192FD4;

extern struct {
    char pad[0x2C];
    void (*ClearOTagR)(u_long *, int);
} *D_80192F20;

u_long *ClearOTagR(u_long *ot, int n)
{
    if (D_80192F2A >= 2) {
        D_80192F24(D_80122A70, ot, n);
    }
    D_80192F20->ClearOTagR(ot, n);
    D_80192FE8 = ((u_long)&D_80192FD4 & 0xFFFFFF) | 0x04000000;
    *ot = (u_long)&D_80192FE8 & 0xFFFFFF;
    return ot;
}
