/* z-ai/glm-5.3-flash, round 2 of 5: 15 word(s) differ */
#include "common.h"

extern int *D_800BCE50;
extern int *D_800BCE60;
extern char D_8009B904[];
extern int *D_80112DC4;

int func_800FB4F0(void)
{
    int *p;
    int r;
    int one;
    int *q;

    p = *(int *volatile *)&D_800BCE50;
    *(int *)((char *)p + 0x60) = 0x71;
    func_8002C63C((int *)((char *)p + 0x60), 1);
    r = func_80027410();
    one = 1;
    p = *(int *volatile *)&D_800BCE50;
    q = D_800BCE60;
    func_8002C82C((int *)((char *)p + 0x60), r, one, D_8009B904);
    *(int *)((char *)q + 0x44) = one;
    *(int *)((char *)D_80112DC4 + 0x1C8) = one;
    *(int *)((char *)D_80112DC4 + 0x1CC) = 0;
    return 1;
}
