/* claude-sonnet-5-5, round 1 of 4: size differs: retail 600, built 620 (145 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

#define W(p,o) (*(s32 *)((char *)(p) + (o)))
#define H(p,o) (*(s16 *)((char *)(p) + (o)))

void func_8007601C(Unk8007599C_A *a, Unk8007599C_B *b)
{
    int t, x, a3;
    s32 save[4];

    if (W(b, 8) == 0) {
        if (W(b, 4) == 0x4000000) {
            W(b, 8) = 1;
            W(b, 0xC) = 0;
            H(b, 0x4E) = 0;
            H(b, 0x50) = 0;
            W(b, 0) = 0x10;
        }
        return;
    }
    if (W(b, 8) != 1)
        return;

    t = W(b, 0xC);
    if (t >= 0x12D)
        t = 0x12C;
    x = (t * 5) << 10;
    a3 = (x / 300) << 6;
    W(a, 0x3C) = (W(a, 0x3C) * (t - 0x12C)) / 300;
    W(a, 0x40) = (W(a, 0x40) * (t - 0x12C)) / 300;
    if (W(a, 0xC) > 0xEA5FFFF) {
        W(a, 0xC) = 0xEA60000;
    } else {
        W(a, 0xC) = W(a, 0xC) + (a3 >> 1);
        W(a, 0x10) = W(a, 0x10) + (a3 << 1);
    }
    save[0] = W(a, 0x38);
    save[1] = W(a, 0x3C);
    save[2] = W(a, 0x40);
    save[3] = W(a, 0x44);
    W(a, 0x3C) = a3;
    func_8006EE38(a, b);
    W(b, 0x48) = func_80083F40(-W(a, 0x38) >> 6, -W(a, 0x3C) >> 6, -W(a, 0x40) >> 6) << 6;
    W(a, 0x38) = save[0];
    W(a, 0x3C) = save[1];
    W(a, 0x40) = save[2];
    W(a, 0x44) = save[3];
    W(b, 0xC) = W(b, 0xC) + 1;
    if (W(a, 0xC) > 0) {
        H(b, 0x4E) = H(b, 0x4E) + 1;
        if (H(b, 0x4E) > 0x12C && W(b, 4) == 0x4000000) {
            H(a, 0x4E) = -1;
        } else if (H(b, 0x4E) >= 0x1F && W(b, 4) == 0x8000000) {
            W(b, 0) = W(b, 0) | 0x200;
        }
    }
}
