/* z-ai/glm-5.3-flash, round 3 of 6: 8 word(s) differ */
#include "common.h"

typedef struct {
    char pad0[0x44];
    int f44;
    char pad48[0x95F - 0x48];
    unsigned char f95F;
} S1;

typedef struct {
    char pad0[0x1C];
    void *f1C;
    char pad20[0x98 - 0x20];
    int f98;
    char pad9C[4];
    int fA0;
    int fA4;
    int fA8;
    char padAC[0x1C6 - 0xAC];
    unsigned short f1C6;
} S2;

typedef struct {
    char pad0[0x60];
    void *f60;
} S3;

extern void *D_800BCE60;
extern void *D_800BCE50;
extern void *D_80112DC4;

extern void *func_80027338(void *);
extern int func_800DE908(void *, int, int);

void func_800CEB94(void)
{
    S1 *a;
    S3 *e;
    void *p;
    void *q;
    S2 *s;
    void *t;

    a = (S1 *)D_800BCE60;
    if (a->f44 == 1)
        return;
    if (a->f95F == 0) {
        ((S2 *)D_80112DC4)->f1C6 = 3;
        return;
    }
    e = (S3 *)D_800BCE50;
    p = func_80027338(e->f60);
    ((S2 *)D_80112DC4)->f1C = p;
    q = func_80027338(*(void **)((char *)p + 4));
    func_800DE908(q, 0x16, 2);
    s = (S2 *)D_80112DC4;
    s->f98 = *(int *)((char *)s->f1C + 8);
    t = s->f1C;
    s->fA0 = *(int *)((char *)t + 0x10);
    s->fA4 = *(int *)((char *)t + 0x14);
    s->f1C6 = s->f1C6 + 1;
    s->fA8 = *(int *)((char *)t + 0x18);
}
