/* claude-opus-5-5, round 2 of 2: MATCH, rejected by the host check: error: implicit declaration of function 'DecDCToutSync' [-Werror, */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"
#include "psyq/libspu.h"
#include "psyq/libcd.h"

int *D_800BCBA8;
int *D_800BCBAC;
int D_800BCE80;

void func_80029D70(unsigned char arg, int *src)
{
    int *p = D_800BCBA8;

    p[10] = src[0];
    p[11] = src[1];

    if (arg == 1) {
        if (p[9] != 0 && DecDCToutSync(1)) {
            D_800BCE80 = arg;
        } else {
            func_80029BD8();
        }
    } else {
        D_800BCBAC[13] = 5;
    }
}
