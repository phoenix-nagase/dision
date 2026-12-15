/* claude-sonnet-5-5, round 1 of 4: size differs: retail 368, built 388 (97 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"
#include "psyq/libcd.h"

typedef struct {
    int flags;      /* 0x00 */
    int pad4;
    void (*cb)(int); /* 0x08 */
    int pad0c[2];
    int cnt;        /* 0x14 */
    int pad18[2];
    int state;      /* 0x20 */
    int f24;
    int pad28[2];
    int timer;      /* 0x30 */
} CdState80029E74;

extern CdState80029E74 *D_800BCBAC;
extern void func_80029A44();
extern void func_80029DFC();

void func_80029E74(void)
{
    CdState80029E74 *s = D_800BCBAC;
    u_char param[8];
    int f;

    switch (s->state) {
    case 0:
        param[0] = 0xA0;
        s->state = 1;
        CdControlF(0xE, param);
        break;
    case 1:
        s->f24 = 0;
        CdReadyCallback((CdlCB)func_80029A44);
        D_800BCBAC->state = 2;
        CdControlF(6, 0);
        break;
    case 2:
        s->timer = 0x12C;
        s->state = 3;
        s->flags |= 0x10;
        break;
    case 3:
        if (s->cnt > 0)
            break;
        s->flags &= 0x7EFFFFFF;
        CdSyncCallback(0);
        if (D_800BCBAC->cb)
            D_800BCBAC->cb(0);
        break;
    default:
        f = D_800BCBAC->flags;
        if (f & 0x20) {
            D_800BCBAC->flags = f & ~0x20;
            func_80029DFC();
        } else {
            D_800BCBAC->flags = f | 0x80;
            CdSyncCallback(0);
            if (D_800BCBAC->cb)
                D_800BCBAC->cb(-2);
        }
        break;
    }
}
