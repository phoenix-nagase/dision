/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: size differs: retail 164, built 160 (33 word(s) differ word by word) */
#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "psyq/libspu.h"
#include "psyq/libpress.h"
#include "sdk_internal.h"

extern int D_801948FC;
extern unsigned int D_80194904;
extern unsigned int D_80194908;
extern int D_80194900;
extern volatile unsigned short *D_801948D8;

int _spu_FsetRXXa(int a0, unsigned int a1)
{
    int a2;
    unsigned int a3;

    a2 = a0;
    if (D_801948FC != 0) {
        unsigned int d;
        d = D_80194904;
        if (a1 % d != 0) {
            a1 = (a1 + d) & ~D_80194908;
        }
    }

    a3 = a1 >> D_80194900;

    if (a2 == -2) {
        return a1;
    }
    if (a2 == -1) {
        return a3 & 0xFFFF;
    }

    D_801948D8[a2] = a3;
    return a1;
}
