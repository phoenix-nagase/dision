/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: 36 word(s) differ (1 of them relocations to the wrong address) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern void func_80083C3C(VECTOR *, int, int, int);

void func_80083CA4(VECTOR *a0, Unk800BCE60_28 *a1, s32 a2)
{
    int x;
    int type;
    int *p;
    int t8;
    int t4;

    x = (int)a1;
    type = a2;

    switch (type) {
    case 0:
        if ((x & 0xF) != 0) {
            return;
        }
        if (((x >> 4) & 7) != 0) {
            x = 0;
            break;
        }
        x = 0;
        if ((rand() & 7) != 0) {
            x = 1;
        } else {
            x = 0;
        }
        break;
    case 1:
        if ((x & 3) != 0) {
            return;
        }
        break;
    }

    p = func_8007ECE8(6, a0);
    t8 = (p[2] & ~0xFF0) | ((x & 0xFF) << 4);
    t4 = (p[1] & ~0xF00) | ((type & 0xF) << 8);
    p[1] = t4;
    func_80083C3C(a0, x, type, t8);
    p[2] = t8;
}
