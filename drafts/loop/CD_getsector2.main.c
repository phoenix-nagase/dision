/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: size differs: retail 236, built 240 (1 word(s) differ word by word) */
#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "sdk_internal.h"

extern volatile unsigned char *D_80193474;
extern volatile unsigned char *D_80193480;
extern volatile unsigned int *D_80193484;
extern volatile unsigned int *D_801934A8;
extern volatile unsigned int *D_801934AC;
extern volatile unsigned int *D_801934B0;
extern volatile unsigned int *D_801934B4;
extern volatile unsigned int *D_801934B8;

int CD_getsector2(u32 madr, u32 bcr)
{
    volatile u32 dummy;

    *D_80193474 = 0;
    *D_80193480 = 0x80;
    *D_801934A8 = 0x21020843;
    *D_80193484 = 0x1325;
    *D_801934AC |= 0x8000;
    *D_801934B0 = madr;
    *D_801934B4 = bcr | 0x10000;

    while (!(*D_80193474 & 0x40))
        ;

    *D_801934B8 = 0x11400100;
    dummy = *D_801934B8;

    return 0;
}
