/* claude-sonnet-5-5, round 1 of 2: size differs: retail 276, built 284 (51 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern char *D_800BCF90;

void func_800890D8(int a0, int a1, int a2)
{
    Unk800BCF90_36C4 *p;

    func_8008721C(a0, a1, a2);
    func_800873E0(a0, a1, a2);
    func_80087168(a0, a1, a2, 0x7080018);
    p = (Unk800BCF90_36C4 *)func_8007FDB4((s32 *)(D_800BCF90 + 0x36C4), 1, 5);
    if (p != 0) {
        *(s32 *)p = 0x97FFFF;
        p->f4 = a0;
        p->f8 = a1 + 0x1EA000;
        p->fC = a2 - 0x258000;
        p->f10 = (void (*)())func_80088A84;
    }
    if (D_800BCE54->f0 & 2) {
        p = (Unk800BCF90_36C4 *)func_8007FDB4((s32 *)(D_800BCF90 + 0x36C4), 1, 5);
        if (p != 0) {
            p->f2 = 0xE10;
            p->f0 = 0;
            p->f4 = a0;
            p->f8 = a1;
            p->fC = a2;
            p->f10 = (void (*)())func_80089C40;
        }
    }
}
