/* claude-sonnet-5-5, round 4 of 7: size differs: retail 552, built 628 (155 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern char D_800B0380[];
extern char D_800C1368[];
extern char D_800C1378[];
extern char D_800103D8[];
extern char D_800103F8[];
extern char D_80010414[];
extern int *D_800BCBB8;
extern int *D_800BCE78;
extern int *D_800BCE7C;
extern int *D_800BCBA8;

int func_8002AE0C(void)
{
    char *s0;
    int r, i, n, b, id;
    int *p;
    int *q;

    D_800BCE78 = D_800BCBB8;
    D_800BCE7C = D_800BCBB8 + 0x800;
    CdSyncCallback(0);
    CdDataCallback(0);
    CdReadyCallback(0);
    s0 = D_800C1368;
    r = func_8002ACD4(D_800B0380, 4, s0, D_800C1378);
    if (r <= 0) {
        D_800BCBA8[3] = 5;
        return;
    }
    func_8002AD90(4, s0, D_800BCE78);
    func_8002AD90(4, s0 + 4, D_800BCE7C);
    id = D_800BCE78[0];
    if (id != 0x45334341 || D_800BCE7C[0] != id) {
        D_800BCBA8[3] = 5;
        printf(D_800103D8, D_800BCE78[0], 0x45334341);
        return 1;
    }
    D_800BCBA8[4] = CdPosToInt(s0 + 8);
    D_800BCBA8[5] = CdPosToInt(s0 + 0xC);
    D_800BCBA8[6] = (int)(D_800BCE78 + 5);
    D_800BCBA8[7] = (int)(D_800BCE7C + 5);
    n = D_800BCE78[4];
    b = D_800BCBA8[4];
    i = 0;
    if (n > 0) {
        p = D_800BCE78 + 5 + 1;
        do {
            *p += b;
            i++;
            p += 2;
        } while (i < n);
    }
    n = D_800BCE7C[4];
    b = D_800BCBA8[5];
    q = (int *)D_800BCBA8[7];
    i = 0;
    if (n > 0) {
        q = q + 1;
        do {
            *q += b;
            i++;
            q += 2;
        } while (i < n);
    }
    D_800BCBA8[3] = 0;
    r = D_800BCE7C[1];
    if (r != 0)
        D_800BCBA8[3] = r;
    if (D_800BCE78[2] != 0x427) {
        D_800BCBA8[3] = 5;
        printf(D_800103F8, 0x427);
    }
    if (D_800BCE7C[2] != 0x19990427) {
        D_800BCBA8[3] = 5;
        printf(D_80010414, 0x19990427);
    }
    return 1;
}
