/* z-ai/glm-5.3-flash, round 6 of 7: size differs: retail 168, built 184 (42 word(s) differ word by word) */
#include "common.h"

extern char D_80122258[];
extern int D_80194F5C;
extern unsigned short D_80194F60;

void func_80124E98(char *s)
{
    short r[4];
    unsigned short x;
    unsigned short y;
    short *out;
    int i;

    x = *(unsigned short *)&D_80194F5C;
    y = D_80194F60;
    *(int *)(s + 0x28) = 10;
    r[2] = 0x100;
    r[3] = 1;
    r[1] = y;
    r[0] = x;
    LoadImage(r, D_80122258);
    DrawSync(0);
    out = (short *)s;
    for (i = 0; i < *(volatile int *)(s + 0x28); i++) {
        *out = (D_80194F60 << 6) | ((D_80194F5C >> 4) & 0x3F);
        out++;
    }
}
