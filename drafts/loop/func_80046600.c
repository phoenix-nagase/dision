/* claude-sonnet-5-5, round 1 of 4: size differs: retail 596, built 628 (142 word(s) differ word by word) */
#include "common.h"
#include "ace3/functions.h"

typedef struct { char pad[0x154]; u8 *f154; } UnkAC;
typedef struct { s32 f0; char pad4[0x44]; s16 f48; char pad4A[4]; s16 f4E; s32 f50; } UnkEnt;
typedef struct { char pad[0x20]; u8 f20; u8 f21; } UnkB4;
typedef struct { char pad[0x38C]; s16 f38C; char pad2[0x0F]; u8 f39D; } UnkSix;
typedef struct { char pad[0xC]; s32 fC; } Unk54;
typedef struct { char pad[0x10]; u16 **f10; } UnkF8x;

extern UnkEnt **D_800BCE5C;
extern UnkB4 *D_800BCEB4;
extern UnkAC *D_800BCEAC;
extern char *D_800BCEF8;
extern UnkSix *D_800BCE60;
extern Unk54 *D_800BCE54;
extern s32 D_800C6FD0[];
void func_800382D4(s32);

void func_80046600(void)
{
    int i;
    int off = 0x80;
    s32 *p = D_800C6FD0 + 2;
    UnkEnt *e;
    s32 v;

    for (i = 2; i < 0x20; i++, p++) {
        e = D_800BCE5C[i];
        if ((~*p & 1) != 0) goto next;
        if (e->f4E > 0) goto next;
        if (*p & 0x100)
            D_800BCEB4->f20++;
        if (*p & 0x200)
            D_800BCEB4->f21++;
        v = *p;
        if (v & 0x80000) {
            func_80054EBC(D_800BCEAC->f154);
            e->f4E = **(u16 **)(D_800BCEF8 + off + 0x10);
            *p = *p & 0xFFF7FFFF;
            if (e->f48 != 0x1B) goto next;
            if (D_800BCE60->f38C != 0x21 && D_800BCE60->f38C != 0x3A) goto next;
            *p = *p | 0x800;
            func_80048758(i);
            off += 0x40;
            continue;
        } else if ((v & 0x800) && (e->f50 & 0x3F) == 0 && (~e->f0 & 0x40) != 0 && e->f48 != 0x2C) {
            if (D_800BCE60->f39D & 1)
                func_800797FC(0);
            if (e->f0 & 0x80) {
                func_8004CEB0((D_800BCE54->fC & 7) ? 7 : 6);
            }
        }
        func_80048758(i);
        func_800382D4(i);
        if (*(u8 **)(D_800BCEF8 + off + 0x34))
            func_80054EBC(*(u8 **)(D_800BCEF8 + off + 0x34));
next:
        off += 0x40;
    }
}
