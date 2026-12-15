/* z-ai/glm-5.3-flash, round 3 of 6: 9 word(s) differ */
#include "common.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"

extern char *D_800BCE50;
extern char D_8009B904[];

void func_800D1418(void)
{
    int r;

    *(int *)(D_800BCE50 + 0x60) = 0x7C;
    r = func_80027410(func_8002C63C(D_800BCE50 + 0x60, 1));
    *(int *)(D_800BCE60 + 0x44) = 1;
    func_8002C82C(D_800BCE50 + 0x60, 1, r, D_8009B904);
    (*(unsigned short *)((char *)D_80112DC4 + 0x1C6))++;
}
