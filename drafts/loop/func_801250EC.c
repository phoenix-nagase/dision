/* claude-sonnet-5-5, round 1 of 4: size differs: retail 364, built 432 (103 word(s) differ word by word) */
#include "common.h"

extern void DrawSync(int);
extern int LoadImage(void *, void *);
extern char D_80122468[];
extern char D_80122488[];
extern int D_80194F74;
extern int D_80194F78;
extern int D_80194F7C;
extern int D_80194F80;
extern short D_80194F6C;
extern short D_80194F70;
extern short D_80194F64;
extern short D_80194F68;
extern int D_80194F50;
extern int D_80194F58;

void func_801250EC(char *p)
{
    short rect[4];
    int a, b, c;
    int i;
    short *q;

    rect[0] = D_80194F74;
    rect[1] = D_80194F78;
    rect[2] = D_80194F6C;
    rect[3] = D_80194F70;
    LoadImage(rect, D_80122488);
    DrawSync(0);
    rect[2] = 16;
    rect[3] = 1;
    rect[0] = D_80194F7C;
    rect[1] = D_80194F80;
    LoadImage(rect, D_80122468);
    DrawSync(0);

    a = D_80194F74;
    b = (a / 64) * 64;
    c = (D_80194F78 / 256) * 256;
    *(short *)(p + 0x14) = ((c & 0x100) >> 4) | ((b & 0x3FF) >> 6) | ((c & 0x200) << 2);
    *(short *)(p + 0xC) = (a - b) << 2;
    *(short *)(p + 0x16) = (D_80194F80 << 6) | ((D_80194F7C >> 4) & 0x3F);
    *(short *)(p + 4) = D_80194F64;
    *(short *)(p + 6) = D_80194F68;
    *(short *)(p + 0xE) = D_80194F78 - c;
    *(short *)(p + 0x10) = D_80194F64;
    *(short *)(p + 0x12) = D_80194F68;
    *(int *)(p + 0xE0) = D_80194F50;
    *(int *)(p + 0xE8) = D_80194F58;
    *(int *)(p + 0xE4) = 0;
    *(int *)(p + 0xEC) = 0;
    p[8] = 0;
    p[9] = 0;
    p[10] = 0;
    q = (short *)(p + 0xC6);
    for (i = 99; i >= 0; i--) {
        q[12] = 0;
        q--;
    }
}
