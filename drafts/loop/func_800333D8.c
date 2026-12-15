/* z-ai/glm-5.3-flash, round 1 of 4: 20 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern char *D_800BCE54;
extern char D_800B09B4[];

void func_800333D8(void)
{
    int pad[4];
    char *p;

    p = *(char **)&D_800BCE54;
    SetRotMatrix((MATRIX *)(p + 0x4C));
    SetTransMatrix((MATRIX *)D_800B09B4);

    p = *(char **)&D_800BCE54;
    *(int *)(p + 0x14) = func_8006C5EC((void *)(*(char **)(p + 0x10) + 4));
}
