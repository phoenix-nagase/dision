/* z-ai/glm-5.3-flash, round 4 of 7: 38 word(s) differ (1 of them relocations to the wrong address) */
#include "common.h"

extern int *func_8007ECE8(int a0, int a1);
extern void func_80083C3C(int a0, int a1, int a2, int a3);

void func_80083CA4(int val, int type, int obj)
{
    int x;
    int *p;
    int t8;
    int t4;

    x = val;
    switch (type) {
    case 0:
        if ((x & 0xF) != 0) {
            return;
        }
        x = 0;
        if (((val >> 4) & 7) == 0) {
            x = 1;
            if ((rand() & 7) == 0) {
                x = 0;
            }
        }
        break;
    case 1:
        if ((x & 3) != 0) {
            return;
        }
        break;
    }

    p = func_8007ECE8(6, obj);
    t8 = (p[2] & ~0xFF0) | ((x & 0xFF) << 4);
    t4 = (p[1] & ~0xF00) | ((type & 0xF) << 8);
    p[1] = t4;
    func_80083C3C(obj, x, type, t8);
    p[2] = t8;
}
