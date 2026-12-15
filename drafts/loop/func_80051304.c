/* z-ai/glm-5.3-flash, round 4 of 7: 26 word(s) differ (1 of them relocations to the wrong address) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

char *D_800BCEC0;
char *D_800BCEF8;
Unk800BCE60 *D_800BCE60;

void func_80051304(int idx)
{
    int id;
    char *a1;
    short v;
    unsigned char b;

    id = *(int *)(*(int **)(D_800BCEF8 + idx * 64 + 0x14));
    a1 = D_800BCEC0 + idx * 184;

    if (id == 7)
    {
        *(char *)(a1 + 0x3D) = 0xE;
        return;
    }
    if (id == 8)
    {
        *(char *)(a1 + 0x3D) = 0xF;
        return;
    }
    if (id == 6)
    {
        v = *(short *)((char *)D_800BCE60 + 0x38C);
        if (v == 0x1C)
        {
            b = *(unsigned char *)(a1 + 0x1F);
            *(char *)(a1 + 0x3D) = 0x10;
            *(char *)(a1 + 0x3F) = b;
        }
        else if (v == 0x24)
        {
            b = *(unsigned char *)(a1 + 0x1F);
            *(char *)(a1 + 0x3D) = 0x11;
            *(char *)(a1 + 0x3F) = b;
        }
        return;
    }
    else
    {
        v = *(short *)((char *)D_800BCE60 + 0x38C);
        if (v == 6 || v == 0x37)
        {
            b = *(unsigned char *)(a1 + 0x1F);
            *(char *)(a1 + 0x3D) = 0x12;
            *(char *)(a1 + 0x3F) = b;
        }
    }
}
