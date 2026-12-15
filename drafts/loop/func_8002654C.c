/* z-ai/glm-5.3-flash, round 3 of 6: 29 word(s) differ */
#include "common.h"
#include "ace3/structs.h"

extern char D_800BCB84[];

void func_8002654C(int a0, int a1, int a2, int a3)
{
    int i;
    char *p;
    char *q;

    p = *(char **)&D_800BCB84;
    for (i = 0; i < 0xD0; i++)
        *p++ = 0;

    *(int *)(*(char **)&D_800BCB84 + 0xC8) = a1;
    *(int *)(*(char **)&D_800BCB84 + 0xC4) = a2;
    *(int *)(*(char **)&D_800BCB84 + 0xCC) = a3;

    q = *(char **)&D_800BCB84 + 0x44;
    for (i = 0; i < 8; i++) {
        *(int *)(q + 4) = a0;
        a0 += 0x1A;
        q[i] = (i < 4) ? 0 : 0xC;
        q += 0x10;
    }
    q += i;

    PadInitDirect(*(char **)&D_800BCB84, *(char **)&D_800BCB84 + 0x22);
    PadStartCom();
    PadEnableCom(3);
}
