/* z-ai/glm-5.3-flash, round 1 of 4: 9 word(s) differ */
#include "common.h"

extern void *D_80112DB0;
extern void *D_800BCE50;
extern void *D_800BCE60;
extern char D_8010B400[];
extern char D_8009B904[];

extern int func_8002C63C(void *, int);
extern int func_80027410(int);
extern int func_8002C82C(void *, int, int, char *);

int func_800F07F4(void) {
    char *p = D_80112DB0;
    void **pp;
    char *q;
    short *t;
    int v, r;

    if (*(int *)(p + 0xC) == 0) {
        return 0;
    }
    pp = &D_800BCE50;
    t = *(short **)(p + 0x189C);
    v = *(short *)(D_8010B400 + *t * 8);
    q = *pp;
    *(int *)(q + 0x60) = v;
    r = func_80027410(func_8002C63C(q + 0x60, 1));
    *(int *)((char *)D_800BCE60 + 0x44) = 1;
    func_8002C82C(*pp + 0x60, 1, r, D_8009B904);
    return 1;
}
