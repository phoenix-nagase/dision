/* Earlier trial before updating the packet types. claude-sonnet-5-5, round 2 of 5: size differs: retail 420, built 424 (101 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

FadeState *D_800BCBE0;
extern const char *levelTitles[];
extern const char *stageTitles[];
extern char D_800BCC0C[];

u_long *func_80036824(u_long *a0, u_long *a1)
{
    int len;
    int x;
    int v;
    int s0;
    char *str;
    char *p;
    unsigned char t;

    if (D_800BCBE0->f0 < 40) {
        a1 = drawPromptText(a0, a1, 0xBE, 0x12, 0x4000,
                           (char *)levelTitles[D_800BCE60->difficulty & 3]);
    }
    t = D_800BCBE0->f6;
    if ((t == 1 && D_800BCBE0->f2 > 0) || t == 2) {
        str = (char *)stageTitles[D_800BCE60->f38C];
        len = 0;
        p = str + 1;
        if (*str) {
            do {
                len++;
            } while (*p++);
        }
        x = (0x140 - len * 8) >> 1;
        if (D_800BCBE0->f6 == 1) {
            v = D_800BCBE0->f2;
        } else {
            v = 0x1000 - D_800BCBE0->f2;
        }
        s0 = ((unsigned char)(v / 32)) << 8;
        a1 = drawPromptText(a0, a1, x, 0x76, s0, str);
        if (D_800BCE60->f20 & 0x10) {
            a1 = drawPromptText(a0, a1, x - 12, 0x76, s0, D_800BCC0C);
        }
    }
    return a1;
}
