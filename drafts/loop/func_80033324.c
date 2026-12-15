/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 180, built 160 (45 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern char *D_800BCE54;
extern int func_8007DB00(int, int);
extern int func_80085204(int, int);

void func_80033324(void)
{
    char *p = D_800BCE54;
    int r;

    SetRotMatrix((MATRIX *)(p + 0x4C));
    SetTransMatrix((MATRIX *)(p + 0x4C));
    SetBackColor(*(int *)(p + 0xAC), *(int *)(p + 0xB0), *(int *)(p + 0xB4));
    SetColorMatrix((MATRIX *)(p + 0x8C));
    r = func_8007DB00(*(int *)(p + 0x10) + 4, *(int *)(p + 0x14));
    SetRotMatrix((MATRIX *)(p + 0x4C));
    *(int *)(p + 0x14) = r;
    SetTransMatrix((MATRIX *)(p + 0x4C));
    *(int *)(p + 0x14) = func_80085204(*(int *)(p + 0x10) + 4, *(int *)(p + 0x14));
}
