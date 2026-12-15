/* deepseek/deepseek-v4.1-flash-1214, round 2 of 5: 32 word(s) differ */
#include "common.h"
#include "ace3/functions.h"

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
} Entry;

extern Entry D_800C6D80[];
extern u8 D_800C6D81;
u8 *D_800BCE60;

u8 func_800463B8(s32 a0, s32 a1)
{
    Entry *p;

    if (a1 == 0xFF) {
        return a1;
    }
    if (a1 == 0 && D_800C6D81 == a0) {
        return 0xFF;
    }
    p = &D_800C6D80[a1];
    if (p->f2 == 0xFF) {
        p->f2 = a0;
    } else if (p->f3 == 0xFF) {
        if (*(int *)(D_800BCE60 + 0x394) == 0 && a1 == 0) {
            return 0xFF;
        }
        D_800C6D80[a1].f3 = a0;
    } else {
        if (a0 != 0) {
            return 0xFF;
        }
        func_800464B0(p->f3);
        p->f3 = 0;
    }
    D_800C6D80[a0].f1 = a1;
    return a1;
}
