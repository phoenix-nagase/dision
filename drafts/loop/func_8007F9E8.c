/* claude-sonnet-5-5, round 3 of 6: size differs: retail 316, built 324 (79 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern void func_80080140(void *, int, int);
extern void func_80082594(void *, int);
extern void func_80080EB4(void *, int);
extern void func_80083C3C(void *, int, int);

void func_8007F9E8(unsigned int a0, int *a1)
{
    int v[3];
    int x, y, z;

    x = a1[0] >> 12;
    y = a1[1] >> 12;
    z = a1[2] >> 12;
    v[0] = x << 12;
    v[1] = y << 12;
    v[2] = z << 12;
    switch (a0) {
    case 0:
        ((void (*)(void *, int))func_8007FE28)(v, ((unsigned)a1[2] >> 4) & 0xFF);
        break;
    case 1:
        func_80080140(v, (unsigned)a1[2] & 0xF, ((unsigned)a1[2] >> 4) & 0xFF);
        break;
    case 2:
        func_80082594(v, ((unsigned)a1[1] >> 8) & 0xF);
        break;
    case 3:
        func_80082D80((VECTOR *)v, ((unsigned)a1[2] >> 4) & 0xFF);
        break;
    case 4:
        ((void (*)(void *, int))func_80089BB4)(v, ((unsigned)a1[2] >> 4) & 0xFF);
        break;
    case 5:
        func_80080EB4(v, ((unsigned)a1[2] >> 4) & 0xFF);
        break;
    case 6:
        func_80083C3C(v, ((unsigned)a1[2] >> 4) & 0xFF, ((unsigned)a1[1] >> 8) & 0xF);
        break;
    }
}
