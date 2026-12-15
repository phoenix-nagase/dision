/* claude-sonnet-5-5, round 1 of 4: size differs: retail 628, built 640 (153 word(s) differ word by word) */
#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "sdk_internal.h"

extern int D_800B6584[];
extern int D_800B658C[];
extern int D_800B65A4[];
extern int D_800B61C8;
extern int (*D_800B61C4)(int, int);
extern char D_80025014[];
extern void func_800A5840();
extern void func_800A5598();
extern void func_800A5910(int);
extern int CdGetSector2(void *, int);
extern int puts(const char *);

void func_800A55CC(int a0, int a1)
{
    unsigned char c = a0;
    int *b = D_800B6584;
    int s1 = a1;
    int loc[4];
    int *p;

    b[0x34 / 4] = s1;
    if (c != 1) {
        b[0x14 / 4] = -1;
    } else if (b[0x14 / 4] > 0) {
        if (b[0x10 / 4] == 0x200) {
            if (D_800B61C8 & 1) {
                CdDataCallback(0);
                CdGetSector2(loc, 3);
                CdDataSync(0);
                CdDataCallback(func_800A5840);
            } else {
                CdGetSector(loc, 3);
            }
            if (CdPosToInt((CdlLOC *)loc) != D_800B65A4[0]) {
                puts(D_80025014);
                b[0x14 / 4] = -1;
            }
        }
        if (D_800B61C8 & 1) {
            CdGetSector2((void *)D_800B658C[0], D_800B658C[2]);
            goto out;
        } else {
            CdGetSector((void *)D_800B658C[0], D_800B658C[2]);
            b[8 / 4] = D_800B658C[0] + D_800B658C[2] * 4;
            b[0x14 / 4] = b[0x14 / 4] - 1;
            b[0x20 / 4] = b[0x20 / 4] + 1;
        }
    }
out:
    b[0x18 / 4] = VSync(-1);
    if (b[0x14 / 4] < 0)
        func_800A5910(1);
    if (VSync(-1) > b[0x1C / 4] + 0x4B0)
        b[0x14 / 4] = -1;
    if (b[0x14 / 4] == 0 || VSync(-1) > b[0x1C / 4] + 0x4B0) {
        CdReadyCallback((CdlCB)b[0x2C / 4]);
        if (D_800B61C8 & 1)
            CdDataCallback((void (*)())b[0x30 / 4]);
        CdSyncCallback((CdlCB)func_800A5598);
        CdControlF(9, 0);
        b[0x24 / 4] = 1;
        if (D_800B61C4)
            D_800B61C4(b[0x14 / 4] ? 5 : 2, s1);
    }
}
