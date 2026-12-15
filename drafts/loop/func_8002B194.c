/* claude-sonnet-5-5, round 1 of 4: size differs: retail 660, built 724 (158 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

typedef struct CdSt {
    int pad0;
    int state;
    int val;
    int mode;
    int pad10[4];
    int *ptr;
} CdSt;
extern CdSt *D_800BCBA8;
extern u8 D_800BCE74[4];
extern u8 D_800BCE71;
extern int CdSync(int, u8 *);
extern int CdControl(int, u8 *, u8 *);
extern int CdControlB(int, u8 *, u8 *);

int func_8002B194(u8 *r)
{
    if (((r[0] & 1) && (r[1] & 0x40)) || ((r[0] & 4) && (r[1] & 4))) {
        D_800BCBA8->mode = 5;
        return -1;
    }
    if (r[0] & 0x10) {
        D_800BCBA8->state = 0;
        D_800BCBA8->mode = 4;
    }
    if (CdSync(1, r) != 2)
        return 0;
    switch (D_800BCBA8->state) {
    case 0:
        if (!(~r[0] & 0x10))
            goto go;
        D_800BCBA8->state = 1;
        D_800BCBA8->mode = 0;
        D_800BCBA8->val = *D_800BCBA8->ptr;
        goto go;
    case 1:
        if (D_800BCBA8->val + 0xB4 < *D_800BCBA8->ptr) {
            D_800BCBA8->mode = 4;
            return -2;
        }
        if (r[0] & 2)
            D_800BCBA8->state = 2;
    go:
        CdControlB(1, 0, r);
        return 0;
    case 2:
        if (CdControlB(0x13, 0, r))
            D_800BCBA8->state = 3;
        break;
    case 3:
        D_800BCE74[0] = 0;
        D_800BCE74[1] = 2;
        D_800BCE74[2] = 0;
        D_800BCE74[3] = 0;
        if (CdControl(2, D_800BCE74, r))
            D_800BCBA8->state = 4;
        break;
    case 4:
        if (CdControl(0x15, 0, r))
            D_800BCBA8->state = 5;
        break;
    case 5:
        if (CdControl(1, 0, r))
            D_800BCBA8->state = 6;
        break;
    case 6:
        D_800BCE71 = 0x80;
        if (CdControl(0xE, &D_800BCE71, r)) {
            D_800BCBA8->state = 7;
            D_800BCBA8->val = *D_800BCBA8->ptr;
        }
        break;
    case 7:
        if (D_800BCBA8->val + 3 < *D_800BCBA8->ptr)
            return 1;
        break;
    }
    return 0;
}
