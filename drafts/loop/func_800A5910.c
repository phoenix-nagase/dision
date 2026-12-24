/* claude-sonnet-5-5, round 2 of 5: size differs: retail 488, built 480 (119 word(s) differ word by word) */
#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "sdk_internal.h"

extern int D_800B61C8;
extern volatile int D_800B6584[];
extern int D_800B6590;
extern char cdReadShellOpen[];
extern char cdReadRetry[];
extern int puts(const char *);
extern void func_800A55CC(unsigned char a, unsigned char *b);
extern void func_800A5840();

int func_800A5910(int arg)
{
    u_char mode[8];
    int m;

    CdSyncCallback(0);
    CdReadyCallback(0);
    if (D_800B61C8 & 1) {
        CdDataCallback(0);
    }
    if (CdStatus() & 0x10) {
        if ((VSync(-1) & 0x3F) == 0) {
            puts(cdReadShellOpen);
        }
        CdControlF(1, 0);
        D_800B6584[7] = VSync(-1);
        D_800B6584[5] = -1;
        return D_800B6584[5];
    }
    if (arg) {
        puts(cdReadRetry);
        CdControl(9, 0, 0);
        if (CdControl(2, (u_char *)CdLastPos(), 0) == 0) goto fail;
    }
    CdFlush();
    m = D_800B6590;
    mode[0] = m;
    if ((m & 0xFF) != CdMode() || arg) {
        if (CdControl(14, mode, 0) == 0) {
fail:
            D_800B6584[5] = -1;
            return D_800B6584[5];
        }
    }
    D_800B6584[8] = CdPosToInt(CdLastPos());
    CdReadyCallback(func_800A55CC);
    if (D_800B61C8 & 1) {
        CdDataCallback(func_800A5840);
    }
    D_800B6584[2] = D_800B6584[1];
    CdControlF(6, 0);
    D_800B6584[5] = D_800B6584[0];
    D_800B6584[6] = VSync(-1);
    return D_800B6584[5];
}
