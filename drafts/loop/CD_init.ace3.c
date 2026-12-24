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
extern volatile unsigned int *cdCommonDelay;
extern volatile unsigned char cdInterruptStatus[3];
extern volatile unsigned char *cdReg0;
extern volatile unsigned char *cdReg2;
extern volatile unsigned char *cdReg3;
extern char cdInitPrefix[];
extern char cdInitAddressFormat[];
extern char D_800B653C[];
extern unsigned char D_800B6278;
extern unsigned char D_800B6279;
extern int puts(const char *);
extern int printf(const char *, ...);
extern int CD_cw(int, int, int, int);
extern int CD_sync(int, int);
extern void cdDispatchInterrupts(void);
extern int InterruptCallback(int, void *);

int CD_init(void)
{
    puts(cdInitPrefix);
    printf(cdInitAddressFormat, D_800B653C);
    D_800B6279 = 0;
    D_800B6278 = 0;
    D_800B6260 = 0;
    D_800B625C = 0;
    D_800B626C = 0;
    D_800B6268 = 0;
    ResetCallback();
    InterruptCallback(2, cdDispatchInterrupts);
    *cdReg0 = 1;
    while ((*cdReg3 & 7) != 0) {
        *cdReg0 = 1;
        *cdReg3 = 7;
        *cdReg2 = 7;
    }
    cdInterruptStatus[2] = 0;
    cdInterruptStatus[1] = cdInterruptStatus[2];
    cdInterruptStatus[0] = 2;
    *cdReg0 = 0;
    *cdReg3 = 0;
    *cdCommonDelay = 0x1325;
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
