/* z-ai/glm-5.3-flash, round 1 of 4: 26 word(s) differ */
#include "common.h"

extern unsigned char *D_80112E30;
extern void *D_800BCE50;
extern void *D_800BCE60;
extern char D_80112C08[];
extern char D_8009B904[];
extern int func_8002C63C(void *a0, int a1);
extern int func_80027410(int a0);
extern void func_8002C82C(void *a0, int a1, int a2, char *a3);

void func_80108298(void)
{
    unsigned char *p;
    void *q;
    int v;
    int r;

    p = D_80112E30;
    v = *(short *)(D_80112C08 + (p[0x4000] * 8));
    q = D_800BCE50;
    *(int *)((char *)q + 0x60) = v;
    r = func_8002C63C((char *)q + 0x60, 1);
    r = func_80027410(r);
    *(int *)((char *)D_800BCE60 + 0x44) = 1;
    func_8002C82C((char *)q + 0x60, 1, r, D_8009B904);
    D_80112E30[0x4001] = 1;
}
