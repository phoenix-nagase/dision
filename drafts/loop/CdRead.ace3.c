/* claude-sonnet-5-5, round 3 of 6: size differs: retail 412, built 416 (46 word(s) differ word by word) */
#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "sdk_internal.h"

extern int D_800B61C8;
extern volatile int D_800B6584[];
extern int func_800A5910(int);

int CdRead(int sectors, u_long *buf, int mode)
{
    int t;

    if (D_800B6584[9]) {
        t = VSync(-1);
        while (D_800B6584[9]) {
            if ((unsigned)(VSync(-1) - t) >= 0x79) {
                CdSyncCallback((CdlCB)D_800B6584[10]);
                D_800B6584[9] = 0;
                break;
            }
        }
    }
    D_800B6584[3] = mode;
    switch (D_800B6584[3] & 0x30) {
    case 0:
        D_800B6584[4] = 0x200;
        break;
    case 0x20:
        D_800B6584[4] = 0x249;
        break;
    default:
        D_800B6584[4] = 0x246;
        break;
    }
    D_800B6584[3] = D_800B6584[3] | 0x20;
    D_800B6584[1] = (int)buf;
    D_800B6584[0] = sectors;
    D_800B6584[10] = (int)CdSyncCallback(0);
    D_800B6584[11] = (int)CdReadyCallback(0);
    if (D_800B61C8 & 1) {
        D_800B6584[12] = (int)CdDataCallback(0);
    }
    D_800B6584[7] = VSync(-1);
    if (CdStatus() & 0xE0) {
        CdControlB(9, 0, 0);
    }
    return func_800A5910(0) > 0;
}
