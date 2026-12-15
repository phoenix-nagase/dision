/* z-ai/glm-5.3-flash, round 4 of 7: size differs: retail 224, built 220 (51 word(s) differ word by word) */
#include "common.h"

extern int func_800DEE84(int);
extern void func_800DEE08(int, int, int, int);
extern void func_800DEDF0(int, int);
extern unsigned char *D_80112DC4;   /* pointer object: loaded with lw, field at 0x1C6 */
extern unsigned char *D_80112DDC;   /* non-volatile: reloads come from possible aliasing by the char stores */

void func_800D2FA8(void)
{
    unsigned char *p;
    int c;

    if (func_800DEE84(1) != 0)
        return;
    if (*(short *)(D_80112DC4 + 0x1C6) != 0)
        return;

    p = D_80112DDC;
    c = p[5];
    if (c == 0)
    {
        p[1] = 1;
        func_800DEE08(1, 1, 0, 0x28);
        func_800DEDF0(2, 1);
        return;
    }
    if (c == 1)
        p[0] = 7;

    p = D_80112DDC;
    c = p[5];
    if (c == 2)
    {
        p[0] = 8;
        p = D_80112DDC;
        c = p[5];
    }
    if (c == 3)
        p[0] = 9;

    p = D_80112DDC;
    p[1] = 0;
}
