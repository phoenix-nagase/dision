/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: size differs: retail 200, built 208 (41 word(s) differ word by word) */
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
extern char D_80122A58[];
extern u_long D_80192FE8;
extern u_long D_80192FD4;

u_long *ClearOTag(u_long *ot, int n)
{
    if (D_80192F2A >= 2) {
        D_80192F24(D_80122A58, ot, n);
    }

    n--;
    if (n != 0) {
        do {
            n--;
            *(u8 *)((u8 *)ot + 3) = 0;
            *ot = (*ot & 0xFF000000) | ((u_long)(ot + 1) & 0xFFFFFF);
            ot++;
        } while (n != 0);
    }

    D_80192FE8 = ((u_long)&D_80192FD4 & 0xFFFFFF) | 0x04000000;
    *ot = (u_long)&D_80192FE8 & 0xFFFFFF;
    return ot;
}
