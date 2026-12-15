/* claude-sonnet-5-5, round 5 of 7: size differs: retail 376, built 448 (112 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern int D_800B7104[];

void func_8008591C(int *a0, short *a1)
{
    short *s = (short *)a0;
    int x = s[0xE];
    int y = s[0xF];
    int idx = (a0[4] >> 2) & 0xFFF;
    int hw, hh, hh2;
    int ox, oy, ox2, oy2;

    if (idx == 0) {
        x += s[0xC];
        y += s[0xD];
        hw = (unsigned short)s[0xA] << 16 >> 17;
        hh = (unsigned short)s[0xB] << 16 >> 17;
        hh2 = (1 - (short)s[0xB]) >> 1;
        ox = hw;
        oy = hh;
        ox2 = hw;
        oy2 = hh2;
    } else {
        int c, cs, sn;
        int vx = s[0xC];
        int vy = s[0xD];
        if (a0[0x16] != idx) {
            a0[0x16] = idx;
        }
        c = D_800B7104[idx];
        cs = (short)c;
        sn = c >> 16;
        if (vx != 0 || vy != 0) {
            x += (vx * cs - vy * sn) >> 12;
            y += (vx * sn + vy * cs) >> 12;
        }
        hw = (unsigned short)s[0xA] << 16 >> 17;
        hh = (unsigned short)s[0xB] << 16 >> 17;
        hh2 = (1 - (short)s[0xB]) >> 1;
        ox = (hw * cs - hh * sn) >> 12;
        oy = (hw * sn + hh * cs) >> 12;
        ox2 = (hw * cs + hh2 * sn) >> 12;
        oy2 = (hw * sn - hh2 * cs) >> 12;
    }
    a1[4] = x - ox2;
    a1[5] = y - oy2;
    a1[8] = x + ox;
    a1[9] = y + oy;
    a1[12] = x - ox;
    a1[13] = y - oy;
    a1[16] = x + ox2;
    a1[17] = y + oy2;
}
