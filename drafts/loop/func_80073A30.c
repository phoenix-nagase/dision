/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 232, built 240 (41 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern int *D_800BD094;
extern int *D_800BD098;
extern int D_800BCE14;

void func_80073A30(void)
{
    int *p = D_800BD094;
    int *q = D_800BD098;

    p[4] = 0;
    q[9] = 0;

    switch (p[1]) {
    case 0x4000:
        func_80076DEC(0, 1);
        break;
    case 0x8:
        if (D_800BCE14 != 0) {
            func_80076B18(1, 1);
        } else {
            func_80076B18(0, 1);
        }
        break;
    case 0x100:
        if (D_800BCE14 == 0x100) {
            func_80076C54(1, 1);
        } else {
            func_80076C54(0, 1);
        }
        break;
    case 0x8000:
        func_80076DEC(1, 1);
        break;
    case 0x4000000:
        func_80076360(1);
        break;
    default:
        break;
    }
}
