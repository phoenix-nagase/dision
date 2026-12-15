/* claude-sonnet-5-5, round 4 of 7: 51 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern char *D_800BD080;

void func_8006B034(s32 arg0, Unk80071770 *arg1, void *arg2, s32 arg3)
{
    s32 *base;
    s32 w;
    int bit;
    int off;
    int i;
    char *p;

    if (*(s32 *)(D_800BD080 + 0x154C) >= 8)
        return;
    base = (s32 *)(D_800BD080 + 0x33D0);
    w = *base;
    off = 0;
    if (w == -1) {
        for (;;) {
            off += 0x20;
            if (off >= 0x80)
                return;
            base++;
            w = *base;
            if (w != -1)
                break;
        }
    }
    bit = 0;
    if (w & 1) {
        do {
            bit++;
        } while (w & (1 << bit));
    }
    *base = *base | (1 << bit);
    p = D_800BD080;
    i = *(s32 *)(p + 0x154C);
    *(s32 *)(p + 0x154C) = i + 1;
    p += i * 16 + 0x1550;
    *(s16 *)(p + 0) = bit + off;
    *(s16 *)(p + 2) = arg3;
    *(s32 *)(p + 4) = arg0;
    *(s32 *)(p + 8) = (s32)arg1;
    *(s32 *)(p + 12) = (s32)arg2;
}
