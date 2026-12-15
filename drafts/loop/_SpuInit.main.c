/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: size differs: retail 232, built 256 (51 word(s) differ word by word) */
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

extern void _spu_init(int);
extern void _spu_FsetRXX(int, int, int);

struct SpuInitStruct {
    int f0;
    short f4;
    short f6;
    int f8;
    int fC;
};

extern struct SpuInitStruct D_8019487C;
extern int D_8019486C;
extern int D_80194870;
extern int D_80194874;
extern int D_80194E68;
extern int D_80194938;
extern int D_8019493C;
extern int D_80194940;
extern int D_80194868;
extern int D_801948F4;
extern int D_80194864;
extern int D_80194890;
extern int D_8019488C;
extern int D_801948C4;
extern short D_801948C2[];

void _SpuInit(int a0)
{
    int i;
    short *p;

    ResetCallback();
    _spu_init(a0);
    if (a0 == 0) {
        p = D_801948C2;
        for (i = 0x17; i >= 0; i--) {
            *p = 0xC000;
            p--;
        }
    }
    SpuStart();
    D_8019486C = 0;
    D_80194870 = 0;
    D_8019487C.f0 = 0;
    D_8019487C.f4 = 0;
    D_8019487C.f6 = 0;
    D_8019487C.f8 = 0;
    D_8019487C.fC = 0;
    D_80194874 = D_80194E68;
    _spu_FsetRXX(0xD1, D_80194E68, 0);
    D_80194938 = 0;
    D_8019493C = 0;
    D_80194940 = 0;
    D_80194868 = 0;
    D_801948F4 = 0;
    D_80194864 = 0;
    D_80194890 = 0;
    D_8019488C = 0;
    D_801948C4 = 0;
}
