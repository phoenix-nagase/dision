/* z-ai/glm-5.3-flash, round 4 of 7: size differs: retail 220, built 252 (61 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern void *D_800BD080;

void func_8006B034(s32 arg0, Unk80071770 *arg1, void *arg2, s32 arg3)
{
    char *p;
    s32 *base;
    s32 w;
    int bit;
    int off;
    int i;

    p = (char *)D_800BD080;
    if (*(s32 *)(p + 0x154C) >= 8)
        return 0; /* GNU extension: sets $v0 = 0 */
    base = (s32 *)(p + 0x33D0);
    w = *base;
    off = 0;
    if (w == -1) {
        off = 0x20;
        for (; off < 0x80; off += 0x20) {
            w = *++base;
            if (w != -1) {
                off -= 0x20;
                break;
            }
        }
    }
    bit = 0;
    if (w & 1) {
        bit = 1;
        while (w & (1 << bit))
            bit++;
        bit--;
    }
    *base = w | (1 << bit);
    p = (char *)D_800BD080;
    i = *(s32 *)(p + 0x154C);
    *(s32 *)(p + 0x154C) = i + 1;
    p += 0x1550 + i * 16;
    *(s16 *)(p + 0) = bit + off;
    *(s16 *)(p + 2) = arg3;
    *(s32 *)(p + 4) = arg0;
    *(s32 *)(p + 8) = (s32)arg1;
    *(s32 *)(p + 12) = (s32)arg2;
    return 0;
}
