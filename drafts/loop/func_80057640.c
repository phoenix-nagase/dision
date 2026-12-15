/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 224, built 268 (67 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern int *D_800BCE60;
extern int *D_800BCE48;
extern int *D_800BCD8C;
extern int *D_800BCE54;
extern short D_800BD038[];
extern short D_800BD03A[];
extern short D_800BD03C[];
extern short D_800BD03E[];

void func_80057640(void)
{
    int *a;
    int *b;

    a = D_800BCE60;
    *a = *a & 0xEFFFFFFF;
    D_800BCE48[5] = 2;
    b = D_800BCD8C;
    if (b[1] != 0) {
        func_8002CC44(0xFF, 0, 0);
    }
    func_80027538(D_800BCE54[0xAE]);
    func_800323F8(D_800BCE54[0xAE]);

    D_800BD03C[0] = 0x140;
    D_800BD038[0] = 0;
    D_800BD03A[0] = 0;
    D_800BD03E[0] = 0xF0;
    ClearImage((RECT *)D_800BD038, 1, 1, 1);

    D_800BD038[0] = 0;
    D_800BD03A[0] = 0x100;
    ClearImage((RECT *)D_800BD038, 1, 1, 1);

    func_80037E50();
}
