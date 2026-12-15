/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 236, built 240 (43 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

typedef struct {
    u8 pad0[0x50];
    u32 f50;
    u32 f54;
} S_800684D4;

typedef struct {
    unsigned short count;
    u32 w1;
    u32 w2;
} Rec_800684D4;

extern void *D_800BD080;
extern S_800684D4 **D_800BCE5C;

void func_800684D4(void)
{
    Rec_800684D4 *r;
    S_800684D4 *p;
    u32 mask;
    u32 w;
    int i;

    mask = *(u32 *)((char *)D_800BD080 + 0x33E0);
    if (mask != 0) {
        r = (Rec_800684D4 *)((char *)D_800BD080 + 0x33E4);
        for (i = 0; i < 0x20; i++) {
            if ((~mask & (1 << i)) == 0) {
                r->count = r->count - 1;
                if ((short)r->count < 0) {
                    p = D_800BCE5C[(r->w1 & 0x3F)];
                    mask &= ~(1 << i);
                    w = *(u32 *)p;
                    if ((w & 0x4200) == 0x4200) {
                        if (!(w & (r->w2 & 0x1C0))) {
                            *(u32 *)((char *)p + 0x54) |= r->count;
                            *(u32 *)((char *)p + 0x50) = r->w2;
                        }
                    }
                }
            }
            r++;
        }
        *(u32 *)((char *)D_800BD080 + 0x33E0) = mask;
    }
}
