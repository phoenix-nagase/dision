/* claude-sonnet-5-5, round 1 of 4: 66 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern short D_800104AC[];

int func_8007AC50(int *a0, int *s, int dur)
{
    int ret = 0;
    int t, a, x, fl;
    int vec[3];

    if (s[0] == 0) {
        s[7] = 0;
        s[0] = 1;
        s[9] = *(int *)((char *)D_800BCE60 + 0x24) & 0xF;
        if (dur > 0)
            s[8] = dur;
        else
            s[8] = 60;
    } else if (s[0] != 1) {
        return ret;
    }
    t = (s[7] << 12) / s[8];
    fl = s[9];
    a = (D_800104AC[(2 * (0x1000 - t) - 0x1000) & 0x3FFF] >> 3) + 0x800;
    x = 0;
    if (fl & 2) {
        if (fl & 1)
            x = (a * 15 << 15) >> 12;
        else
            x = (-((a * 15) << 15)) >> 12;
    }
    {
        int z = 0xFFFB0000;
        vec[0] = x;
        vec[1] = z >> 2;
        vec[2] = z;
    }
    func_80079DAC(a0, vec, s + 1);
    if (s[9] & 8) {
        if (s[9] & 4)
            *(unsigned short *)(s + 6) = *(unsigned short *)(*(char **)a0 + 0x14);
        else
            *(short *)(s + 6) = -*(unsigned short *)(*(char **)a0 + 0x14);
    }
    if (s[7] < s[8])
        s[7] = s[7] + 1;
    if (dur > 0 && s[7] >= s[8])
        ret = 1;
    return ret;
}
