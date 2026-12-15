/* claude-sonnet-5-5, round 1 of 4: 43 word(s) differ (2 of them relocations to the wrong address) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern int D_800BD080[];

Unk80067380 *func_80067144(Unk80067380 *arg0) {
    int i;
    int j;
    int t5;
    int t0;
    int mask;
    Unk800BCE4C *p;
    char *base;
    char *e;

    t5 = D_800BCE54->f28->fC4;
    t0 = D_800BCE54->f28->fC8;
    for (i = 0; i < 0x20; i++) {
        p = D_800BCE5C[i];
        if ((p->f0 & 0x14000) != 0x14000) continue;
        if (t5 == i) continue;
        if (p->f5 & 1) {
            if (t0 == i && (D_800BCE54->f28->f50 & 6)) {
                arg0->f4 = 2;
            } else {
                arg0->f4 = 4;
            }
        } else {
            arg0->f4 = 1;
        }
        arg0->f0 = p->f4;
        arg0->f1 = p->f5;
        arg0->f8 = &p->f8;
        arg0->f2 = p->f6;
        arg0->f6 = 0;
        arg0->f7 = 0;
        arg0->fC = p->f0;
        if (p->f48 == 0x2B) {
            arg0->f6 = 3;
        } else if (p->f48 == 0x23) {
            arg0->f6 = 4;
        } else if (p->f48 == 0x24) {
            arg0->f6 = 5;
        }
        if (p->f48 == 0x19) {
            arg0->f7 = 2;
        } else {
            arg0->f7 = 1;
        }
        if (t0 == i) {
            arg0->f5 = 1;
        } else {
            arg0->f5 = 0;
        }
        arg0++;
    }
    base = (char *)D_800BD080[0];
    mask = *(int *)(base + 0x1548);
    if (mask) {
        for (j = 0; j < 0x20; j++) {
            if (!(~mask & (1 << j))) {
                arg0->f4 = 1;
                e = (char *)D_800BD080[0] + 0xC8 + j * 0xA4;
                if (*(u8 *)(e + 0x34)) {
                    arg0->f0 = *(u8 *)(e + 0x34) + 0x17;
                    arg0->f1 = 0;
                    arg0->f8 = e + 0x1C;
                    arg0->fC = 0;
                    arg0->f5 = 0;
                    arg0->f6 = 0;
                    arg0->f7 = 0;
                    if (*(u8 *)(e + 0x35) & 0x10) arg0->f5 = 1;
                    if (*(u8 *)(e + 0x35) & 0x20) arg0->f5 = 2;
                    arg0++;
                }
            }
        }
    }
    arg0->f0 = 0xFF;
    return arg0;
}
