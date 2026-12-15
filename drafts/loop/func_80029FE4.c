/* claude-sonnet-5-5, round 1 of 4: size differs: retail 540, built 592 (122 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"
#include "psyq/libcd.h"

typedef struct CdState {
    unsigned flags;
    int f4;
    void (*cb)(int);
    int pad0[2];
    int f14;
    int pad1;
    unsigned char param[4];
    int state;
    int f24;
    int pad2[2];
    int f30;
} CdState;

extern CdState *D_800BCBAC;
extern int *D_800BCBB0;
extern void func_80029D70();
extern void func_8002999C(int);
extern void func_80029DFC();

void func_80029FE4(void)
{
    CdState *s = D_800BCBAC;
    u_char buf[8];

    switch (s->state) {
    case 0:
        s->state = 0x10;
        CdControlF(0xD, (u_char *)&s->param[0]);
        break;
    case 0x10:
        buf[0] = 0xE8;
        s->state = 0x20;
        s->flags = s->flags | 0x1000;
        CdControlF(0xE, buf);
        break;
    case 0x20:
        s->f24 = 0;
        CdReadyCallback((CdlCB)func_80029D70);
        D_800BCBAC->state = 0x30;
        CdControlF(0x1B, 0);
        break;
    case 0x30:
        func_8002999C(0);
        D_800BCBAC->f30 = 0x12C;
        D_800BCBAC->state = 0x40;
        D_800BCBAC->flags = (D_800BCBAC->flags & 0xBFFFFFFF) | 0x10;
        break;
    case 0x40:
        if (s->f14 <= 0) {
            s->flags = s->flags & 0x7EFFFFFF;
            CdSyncCallback(0);
            D_800BCBAC->f4 = 0;
            *D_800BCBB0 = 0;
            if (D_800BCBAC->cb != 0)
                D_800BCBAC->cb(0);
        } else {
            unsigned f = s->flags;
            if (f & 0x40000000) {
                if (f & 0x2000000) {
                    s->flags = f & 0xFCFFFFFF;
                    s->state = 0x20;
                    CdControlF(0x1B, 0);
                } else {
                    s->flags = f | 0x2000000;
                }
            }
        }
        break;
    default: {
        CdState *p = D_800BCBAC;
        unsigned f = p->flags;
        if (f & 0x20) {
            p->flags = f & ~0x20;
            func_80029DFC();
        } else {
            p->flags = f | 0x80;
            CdSyncCallback(0);
            D_800BCBAC->f4 = 0;
            *D_800BCBB0 = 0;
            if (D_800BCBAC->cb != 0)
                D_800BCBAC->cb(-2);
        }
        break;
    }
    }
}
