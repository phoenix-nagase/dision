/* claude-sonnet-5-5, round 2 of 5: size differs: retail 212, built 204 (46 word(s) differ word by word) */
#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
#include "psyq/libgpu.h"

extern Unk80112E18 *D_80112E18;

int func_800FCA70(Unk80112E18 *a0, int a1)
{
    volatile int cnt;
    volatile int t;

    cnt = 0x40000;
    if (a1 == 0) {
        while (a0->f3 == 0) {
            t = D_80112E18->f4;
            cnt = cnt - 1;
            if (cnt <= 0 || t != 0) {
                a0->f3 = 1;
                a0->f2 = (a0->f2 == 0);
                a0->f48 = a0->f38[a0->f2].a;
                a0->f4A = a0->f38[a0->f2].b;
            }
        }
    }
    return a0->f3;
}
