/* claude-sonnet-5-5, round 3 of 6: 80 word(s) differ */
#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "sdk_internal.h"

extern int D_800B61C8;
extern int D_800B6584[];
extern int D_800B65AC[];
extern int D_800B65B0[];
extern void func_800A5598();

void CdReadBreak(void)
{
    int r;
    int t;
    int *d;

    if (D_800B61C8 & 1) {
        CdDataSync(0);
    }
    d = D_800B6584;
    d[5] = 0;
    if (d[9] != 0) {
        t = VSync(-1);
        if (d[9] != 0) {
            int *p = d + 9;
            do {
                if ((unsigned)(VSync(-1) - t) >= 0x79) {
                    int *q = D_800B65AC - 10;
                    CdSyncCallback((CdlCB)D_800B65AC[0]);
                    q[9] = 0;
                    r = -1;
                    goto done;
                }
            } while (*p != 0);
        }
        r = 0;
    } else {
        r = 1;
    }
done:
    if (r != 0) {
        int *e = D_800B65B0;
        CdReadyCallback((CdlCB)e[0]);
        if (D_800B61C8 & 1) {
            CdDataCallback((void (*)())e[1]);
        }
        CdSyncCallback((CdlCB)func_800A5598);
        CdControlF(9, 0);
        (e - 11)[9] = 1;
        if (e[-2] != 0) {
            t = VSync(-1);
            if (e[-2] != 0) {
                int *p = e - 2;
                do {
                    if ((unsigned)(VSync(-1) - t) >= 0x79) {
                        int *q = D_800B65AC - 10;
                        CdSyncCallback((CdlCB)D_800B65AC[0]);
                        q[9] = 0;
                        return;
                    }
                } while (*p != 0);
            }
        }
    }
}
