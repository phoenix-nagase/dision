/* claude-sonnet-5-5, round 2 of 5: size differs: retail 420, built 424 (101 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern void *D_800BCBE0;
extern int D_800B0D90[];
extern char *D_800B0CA0[];
extern char D_800BCC0C[];
extern int func_8003563C();

typedef struct {
    short a;
    short b;
    unsigned char pad[2];
    unsigned char c;
} Loc800BCBE0;

int func_80036824(int a0, int a1)
{
    int len;
    int x;
    int v;
    int s0;
    char *str;
    char *p;
    unsigned char t;

    if (((Loc800BCBE0 *)D_800BCBE0)->a < 40) {
        a1 = func_8003563C(a0, a1, 0xBE, 0x12, 0x4000,
                           D_800B0D90[*(int *)((char *)D_800BCE60 + 0x394) & 3]);
    }
    t = ((Loc800BCBE0 *)D_800BCBE0)->c;
    if ((t == 1 && ((Loc800BCBE0 *)D_800BCBE0)->b > 0) || t == 2) {
        str = D_800B0CA0[*(short *)((char *)D_800BCE60 + 0x38C)];
        len = 0;
        p = str + 1;
        if (*str) {
            do {
                len++;
            } while (*p++);
        }
        x = (0x140 - len * 8) >> 1;
        if (((Loc800BCBE0 *)D_800BCBE0)->c == 1) {
            v = ((Loc800BCBE0 *)D_800BCBE0)->b;
        } else {
            v = 0x1000 - ((Loc800BCBE0 *)D_800BCBE0)->b;
        }
        s0 = ((unsigned char)(v / 32)) << 8;
        a1 = func_8003563C(a0, a1, x, 0x76, s0, str);
        if (*(int *)((char *)D_800BCE60 + 0x20) & 0x10) {
            a1 = func_8003563C(a0, a1, x - 12, 0x76, s0, D_800BCC0C);
        }
    }
    return a1;
}
