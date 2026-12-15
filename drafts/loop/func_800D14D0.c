/* z-ai/glm-5.3-flash, round 2 of 5: 9 word(s) differ */
#include "common.h"

extern char *D_800BCE50;
extern char *D_800BCE60;
extern char D_8009B904[];
extern char *D_80112DC4;
extern int func_8002C63C();
extern int func_80027410();
extern void func_8002C82C();

void func_800D14D0(void)
{
    int r;

    *(int *)(D_800BCE50 + 0x60) = 0x7D;
    r = func_80027410(func_8002C63C(D_800BCE50 + 0x60, 1));
    *(int *)(D_800BCE60 + 0x44) = 1;
    func_8002C82C(D_800BCE50 + 0x60, 1, r, D_8009B904);
    *(unsigned short *)(D_80112DC4 + 0x1C6) =
        *(unsigned short *)(D_80112DC4 + 0x1C6) + 1;
}
