/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 228, built 244 (61 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

typedef struct {
    char pad0[4];
    u8 f4;
    u8 f5;
    u8 f6;
    char pad7[1];
    short f8;
    short fA;
    short fC;
    short fE;
} Entry80064CB4;

extern void *D_800BD074;
extern char D_800BD078[];
extern Unk800C6D60 D_800C6D60;

void func_80064CB4(s32 arg0)
{
    Entry80064CB4 *p;
    u8 r;
    u8 g;
    u8 b;

    p = (Entry80064CB4 *)(D_800BD078 + (*(s32 *)((char *)D_800BD074 + 0x14)) * 0x10 + 0x3D8);
    r = D_800C6D60.f8 >> 1;
    g = D_800C6D60.f9 >> 1;
    b = D_800C6D60.fA >> 1;
    p->f4 = r;
    p->f5 = g;
    p->f6 = b;
    p->f8 = 0x3C;
    p->fC = 0x3C;
    p->fE = 0x78;
    p->fA = 0x78;
    (*(s32 *)((char *)D_800BD074 + 0x14)) = (*(s32 *)((char *)D_800BD074 + 0x14)) + 1;
    p++;
    p->f4 = r;
    p->f5 = g;
    p->f6 = b;
    p->f8 = 0x104;
    p->fC = 0x122;
    p->fE = 0x78;
    p->fA = 0x78;
    (*(s32 *)((char *)D_800BD074 + 0x14)) = (*(s32 *)((char *)D_800BD074 + 0x14)) + 1;
    p++;
    p->f4 = r;
    p->f5 = g;
    p->f6 = b;
    p->f8 = 0x13A;
    p->fC = 0x140;
    p->fE = 0x78;
    p->fA = 0x78;
    (*(s32 *)((char *)D_800BD074 + 0x14)) = (*(s32 *)((char *)D_800BD074 + 0x14)) + 1;
}
