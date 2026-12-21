/* z-ai/glm-5.3-flash, round 3 of 6: 11 word(s) differ */
#include "common.h"

extern int func_800DEB5C(int, int, int, int, int, int);

struct game_800DECD4_s { char pad[0x16C]; int *p; };
extern struct game_800DECD4_s D_80112DC4;

struct game_800DECD4_e { char pad[4]; short f4; short f6; unsigned short f8; char pad2[2]; };

void func_800DECD4(int a0, int a1)
{
    struct game_800DECD4_e *e = (struct game_800DECD4_e *)(D_80112DC4.p[a0] + a1 * 12);
    int f6 = e->f6;
    short f8 = -e->f8;
    int f4 = e->f4;
    return func_800DEB5C(a0, a1, 2, f4, f6, f8);
}
