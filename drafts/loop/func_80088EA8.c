/* claude-sonnet-5-5, round 1 of 2: size differs: retail 276, built 284 (51 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern char *D_800BCF90;
extern void func_80088B48();
extern void func_80088D60();

void func_80088EA8(int a0, int a1, int a2)
{
    Unk800BCF90_33C0 *p;

    func_80088B48();
    func_80088D60(a0, a1, a2);
    func_80087168(a0, a1, a2, 0x7080018);
    p = func_8007FDB4((s32 *)(D_800BCF90 + 0x36C4), 1, 5);
    if (p != 0) {
        p->f4 = a0 + 0x384000;
        p->f0 = 0x79FFFF;
        p->f8 = a1 + 0x3E8000;
        p->fC = a2;
        p->f10 = (s32)func_80088A84;
    }
    if (D_800BCE54->f0 & 2) {
        p = func_8007FDB4((s32 *)(D_800BCF90 + 0x36C4), 1, 5);
        if (p != 0) {
            p->f0 = 0x3840001;
            p->f4 = a0;
            p->f8 = a1;
            p->fC = a2;
            p->f10 = (s32)func_80089C40;
        }
    }
}
