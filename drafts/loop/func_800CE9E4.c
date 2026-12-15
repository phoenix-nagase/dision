/* z-ai/glm-5.3-flash, round 1 of 4: 10 word(s) differ */
#include "common.h"

extern char *D_800BCE50;
extern char *D_800BCE60;
extern char D_8009B904[];
extern char *D_80112DC4;
extern void func_8002C63C(char *, int);
extern int func_80027410(void);
extern void func_8002C82C(char *, int, int, char *);

void func_800CE9E4(void)
{
    char *p;
    int r;

    p = D_800BCE50;
    *(int *)(p + 0x60) = 0x7B;
    func_8002C63C(p + 0x60, 1);

    r = func_80027410();

    *(int *)(D_800BCE60 + 0x44) = 1;
    func_8002C82C(D_800BCE50 + 0x60, 1, r, D_8009B904);

    *(unsigned short *)(D_80112DC4 + 0x1C6) += 1;
}
