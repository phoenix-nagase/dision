/* z-ai/glm-5.3-flash, round 4 of 7: size differs: retail 52, built 60 (14 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"

extern char *D_800BCB98;
extern int D_800BCE68;

void func_800275C8(void)
{
    char *p = (char *)D_800BCB98;

    D_800BCE68 = 0x100010;
    *(int *)(p + 0xE14) = 0x56140000;
    *(int *)(p + 0xE18) = 0x56540000;
    *(int *)(p + 0) = 0;
    *(int *)(p + 0xE1C) = 0x56940000;
    *(int *)(p + 0xE20) = 0;
}
