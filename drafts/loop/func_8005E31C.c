/* z-ai/glm-5.3-flash, round 4 of 7: size differs: retail 240, built 248 (56 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern char *D_800BCEB0;
extern char *D_800BD060;
extern char *D_800BCE54;
extern unsigned char D_800C6D60[];
extern void func_8005E178();

typedef struct {
    int f00;
    int f04;
    int f08;
    int f0C;
    int f10;
    int f14;
    int f18;
    u8 f1C;
    u8 f1D;
    u8 f1E;
    char pad1F[1];
    u8 f20;
    u8 f21;
    u8 f22;
    char pad23[1];
    u16 f24;
    char pad26[2];
    int f28;
} Stk8005E31C;

void func_8005E31C(void *a0)
{
    Stk8005E31C s;
    char *p;
    int w;

    s.f00 = 0x7F;
    p = *(char **)((char *)a0 + 4);
    s.f04 = *(int *)(p + 4) + *(int *)(D_800BCEB0 + 4) + 0x42000;
    s.f08 = *(int *)((char *)a0 + 0x14);
    s.f0C = *(int *)((char *)a0 + 0x18);
    s.f10 = *(int *)((char *)a0 + 0x1C);
    s.f14 = *(int *)((char *)a0 + 0x24);
    s.f24 = *(unsigned short *)(D_800C6D60 + 4);
    s.f18 = *(int *)((char *)a0 + 0x28);
    s.f28 = *(int *)D_800C6D60;
    s.f22 = D_800C6D60[0x11];
    s.f1C = D_800C6D60[8];
    s.f1D = D_800C6D60[9];
    s.f1E = D_800C6D60[0xA];
    s.f20 = D_800C6D60[0xB];
    s.f21 = D_800C6D60[0xC];
    s.f22 = D_800C6D60[0xD];
    func_8005E178(&s,
                  *(int *)(D_800BCE54 + 0x10),
                  D_800BD060[*(int *)((char *)D_800BCE60 + 4)]);
}
