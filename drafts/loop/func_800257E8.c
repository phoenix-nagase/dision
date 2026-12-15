/* deepseek/deepseek-v4.1-flash-1214, round 6 of 7: size differs: retail 792, built 928 (222 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libapi.h"
#include "psyq/stdio.h"

extern char D_800BD0D0[];
extern char D_80010000[];
extern char D_800CBFB8[];
extern char *D_800BCE48;
extern char *D_800BCE50;
extern char *D_800BCE58;
extern char *D_800BCE60;

void func_800257E8(void)
{
    char *base;
    char *p;
    char *q;
    char *r;
    int b;

    base = (char *)&D_800BD0D0;
    D_800BCE48 = (void *)(base + 0x150);
    D_800BCE60 = (char *)(base + 0x2200);
    D_800BCE50 = (void *)(base + 0x32CC);

    SetDefDrawEnv((void *)base, 0, 0, 0x140, 0xF0);
    SetDefDispEnv((void *)(base + 0x114), 0, 0x100, 0x140, 0xF0);
    SetDefDrawEnv((void *)(base + 0x5C), 0, 0x100, 0x140, 0xF0);
    SetDefDispEnv((void *)(base + 0x128), 0, 0, 0x140, 0xF0);
    SetDefDrawEnv((void *)(base + 0xB8), 0, 0, 0x140, 0x1E0);
    SetDefDispEnv((void *)(base + 0x13C), 0, 0, 0x140, 0x1E0);

    base[0x14C] = 1;
    base[0x19] = 4;
    base[0x1A] = 0x38;
    base[0x1B] = 0x48;
    base[0x75] = 4;
    base[0x76] = 0x38;
    base[0x77] = 0x48;
    base[0xD1] = 4;
    base[0xD2] = 0x38;
    base[0xD3] = 0x48;
    base[0x18] = 0;
    base[0x74] = 0;
    base[0xD0] = 0;

    *(short *)(base + 0x11C) = -2;
    *(short *)(base + 0x11E) = 0;

    p = (char *)D_800BCE48;
    *(int *)(p + 0) = 0;
    *(int *)(p + 4) = 0;
    *(int *)(p + 8) = *(short *)(base + 0x11C);
    b = *(short *)(base + 0x11E);
    D_800BCE58 = (void *)(base + 0x1D8);
    *(char *)(p + 0x10) = 0;
    *(int *)(p + 0x14) = 0;
    *(int *)(p + 0xC) = b;
    ((char *)D_800BCE48)[0x11] = 0;
    ((char *)D_800BCE48)[0x12] = 0;

    *(int *)(D_800BCE60 + 0x0) = 0;
    *(int *)(D_800BCE60 + 0x44) = 0;
    *(int *)(D_800BCE60 + 0x4) = 0;
    *(int *)(D_800BCE60 + 0x20) = 0;
    *(int *)(D_800BCE60 + 0x34) = -1;
    *(int *)(D_800BCE60 + 0x38) = -1;
    *(char **)(D_800BCE60 + 0x3C) = D_80010000;
    *(char **)(D_800BCE60 + 0x40) = (char *)&D_800CBFB8;
    D_800BCE60[0x398] = 0xD0;

    *(int *)(D_800BCE60 + 0x24) = 0;
    *(int *)(D_800BCE60 + 0x28) = 0;
    *(int *)(D_800BCE60 + 0x2C) = 0;
    *(int *)(D_800BCE60 + 0x30) = 0;
    *(short *)(D_800BCE60 + 0x38C) = 1;
    *(short *)(D_800BCE60 + 0x38E) = 1;
    *(short *)(D_800BCE60 + 0x390) = 1;
    *(short *)(D_800BCE60 + 0x392) = 1;
    *(int *)(D_800BCE60 + 0x394) = 1;
    D_800BCE60[0x399] = 0xD0;

    D_800BCE60[0x39A] = 0;
    D_800BCE60[0x39C] = 1;
    D_800BCE60[0x39D] = 0;
    D_800BCE60[0x39E] = 0;
    D_800BCE60[0x39F] = 0;

    p = D_800BCE60;
    p[0x3A4] = 0;
    *(int *)(p + 0x3A0) = 0;
    D_800BCE60[0x3A5] = 0;

    D_800BCE60[0x3A6] = 0;
    *(short *)(D_800BCE60 + 0x3AE) = 0;
    D_800BCE60[0x3A7] = 1;
    D_800BCE60[0x3A8] = 0;
    D_800BCE60[0x3A9] = 1;
    D_800BCE60[0x3AA] = 1;
    D_800BCE60[0x3AB] = 1;

    p = D_800BCE60;
    p[0x95E] = 0;
    *(short *)(p + 0x3AC) = 0;
    *(int *)(p + 0x3B0) = 0;
    *(int *)(p + 0x3B4) = 0;
    *(short *)(p + 0x954) = 0;

    q = D_800BCE60;
    q[0x158] = 0;
    *(int *)(q + 0x96C) = 0;
    *(int *)(q + 0x1038) = 0;
    *(int *)(q + 0x120) = 0;

    r = D_800BCE60;
    r[0x15B] = 0;
    r[0x15A] = 0;
    r[0x159] = 0;

    *(int *)(D_800BCE60 + 0x1048) = 0;
    *(int *)(D_800BCE60 + 0x106C) = 0;
    *(int *)(D_800BCE60 + 0x4C) = 0;
    *(int *)(D_800BCE60 + 0x48) = 0;
    *(int *)(D_800BCE60 + 0x1068) = 0;
    *(int *)(D_800BCE60 + 0x1064) = 0;
    *(int *)(D_800BCE60 + 0x1060) = 0;
    *(int *)(D_800BCE60 + 0x105C) = 0;
    *(int *)(D_800BCE60 + 0x1058) = 0;
    *(int *)(D_800BCE60 + 0x1054) = 0;
    *(int *)(D_800BCE60 + 0x1050) = 0;
    *(int *)(D_800BCE60 + 0x104C) = 0;
    *(int *)(D_800BCE60 + 0x1074) = 0;
    *(int *)(D_800BCE60 + 0x1070) = 0;

    *(int *)((char *)D_800BCE50 + 0x70) = 1;
    *(int *)((char *)D_800BCE50 + 0x74) = 0;

    func_800273FC(*(void **)(D_800BCE60 + 0x40));
}
