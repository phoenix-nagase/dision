/* z-ai/glm-5.3-flash, round 2 of 5: 3 word(s) differ */
#include "common.h"

extern char * volatile D_800BCE50; /* pointer variable, re-read after calls */
extern char *D_80112DC4;
extern char *D_800BCE60;
extern char D_8009B904[];

void func_800CE894(void)
{
    int ret;
    char *p;

    p = D_800BCE50;
    *(int *)(p + 0x60) = 0x7A;
    ret = func_80027410(func_8002C63C(p + 0x60, 1));
    p = D_800BCE50;
    *(int *)(D_80112DC4 + 0x108) = ret;
    *(int *)(D_800BCE60 + 0x44) = 1;
    func_8002C82C(p + 0x60, 1, ret, D_8009B904);
    *(unsigned short *)(D_80112DC4 + 0x1C6) = *(unsigned short *)(D_80112DC4 + 0x1C6) + 1;
}
