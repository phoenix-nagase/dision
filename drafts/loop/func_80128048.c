/* claude-sonnet-5-5, round 1 of 4: size differs: retail 336, built 352 (80 word(s) differ word by word) */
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

extern unsigned char D_801C9D48[0x100];
extern unsigned char D_801C9E50[];
extern volatile unsigned int *D_8019303C;
extern volatile unsigned int *D_8019304C;
extern volatile unsigned int *D_80193030;
extern volatile int D_80193054;
extern int D_80193050;
extern int D_80193060;
extern int func_8012892C(void *p, int v, int n);
extern int func_8012844C(int mode);

int func_80128048(int mode)
{
    D_80193060 = 0;
    D_80193054 = 0;
    D_80193060 = SetIntrMask(0);
    D_80193050 = D_80193054;
    switch (mode & 7) {
    case 1:
    case 3:
        *D_8019303C = 0x401;
        *D_8019304C |= 0x800;
        *D_80193030 = 0x2000000;
        *D_80193030 = 0x1000000;
        break;
    case 0:
    case 5:
        *D_8019303C = 0x401;
        *D_8019304C |= 0x800;
        *D_80193030 = 0;
        func_8012892C(D_801C9D48, 0, 0x100);
        func_8012892C(D_801C9E50, 0, 0x1800);
        break;
    }
    SetIntrMask(D_80193060);
    if ((mode & 7) == 0)
        return func_8012844C(mode);
    return 0;
}
