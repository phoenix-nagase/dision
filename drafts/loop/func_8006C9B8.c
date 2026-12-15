/* claude-sonnet-5-5, round 1 of 4: size differs: retail 344, built 380 (67 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern char *D_800BD080;

void func_8006C9B8(void)
{
    int *mask;
    int i, j;
    unsigned m;

    mask = (int *)(D_800BD080 + 0x33D0);
    for (i = 0; i < 0x80; i += 0x20, mask++) {
        m = *mask;
        if (m == 0)
            continue;
        for (j = 0; j < 0x20; j++) {
            int bit = 1 << j;
            int *p;
            int flags, vx, vy, vz;
            if (!(m & bit))
                continue;
            p = (int *)(D_800BD080 + 0x15D0 + (i + j) * 60);
            p[1] = p[1] - 1;
            if (p[1] < 0) {
                m &= ~bit;
                continue;
            }
            vx = p[0x28 / 4];
            vy = p[0x2C / 4];
            vz = p[0x30 / 4];
            p[2] += vx;
            p[4] += vz;
            p[3] += vy;
            p[7] += vy;
            p[6] += vx;
            flags = ~p[0];
            p[8] += vz;
            if (flags & 2)
                vy += 0x444;
            vx >>= 6;
            vy >>= 6;
            vz >>= 6;
            if (flags & 1) {
                vx = (vx * 4000) >> 12;
                vy = (vy * 4000) >> 12;
                vz = (vz * 4000) >> 12;
            }
            p[0x28 / 4] = vx << 6;
            p[0x2C / 4] = vy << 6;
            p[0x30 / 4] = vz << 6;
        }
        *mask = m;
    }
}
