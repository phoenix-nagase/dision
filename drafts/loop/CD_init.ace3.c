/* claude-sonnet-5-5, round 1 of 4: 9 word(s) differ */
#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "sdk_internal.h"

extern int D_800B6260;
extern int D_800B625C;
extern int D_800B6268;
extern int D_800B626C;
extern volatile unsigned int *D_800B6530;
extern volatile unsigned char D_800B6538[3];
extern volatile unsigned char *D_800B6520;
extern volatile unsigned char *D_800B6528;
extern volatile unsigned char *D_800B652C;
extern char D_80024DF4[];
extern char D_80024E00[];
extern char D_800B653C[];
extern unsigned char D_800B6278;
extern unsigned char D_800B6279;
extern int puts(const char *);
extern int printf(const char *, ...);
extern int CD_cw(int, int, int, int);
extern int CD_sync(int, int);
extern void func_800A4B48(void);
extern int InterruptCallback(int, void *);

int CD_init(void)
{
    puts(D_80024DF4);
    printf(D_80024E00, D_800B653C);
    D_800B6279 = 0;
    D_800B6278 = 0;
    D_800B6260 = 0;
    D_800B625C = 0;
    D_800B626C = 0;
    D_800B6268 = 0;
    ResetCallback();
    InterruptCallback(2, func_800A4B48);
    *D_800B6520 = 1;
    while ((*D_800B652C & 7) != 0) {
        *D_800B6520 = 1;
        *D_800B652C = 7;
        *D_800B6528 = 7;
    }
    D_800B6538[2] = 0;
    D_800B6538[1] = D_800B6538[2];
    D_800B6538[0] = 2;
    *D_800B6520 = 0;
    *D_800B652C = 0;
    *D_800B6530 = 0x1325;
    CD_cw(1, 0, 0, 0);
    if (D_800B6268 & 0x10) {
        CD_cw(1, 0, 0, 0);
    }
    if (CD_cw(10, 0, 0, 0) != 0) {
        return -1;
    }
    if (CD_cw(12, 0, 0, 0) != 0) {
        return -1;
    }
    if (CD_sync(0, 0) != 2) {
        return -1;
    }
    return 0;
}
