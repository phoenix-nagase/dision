/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 112, built 108 (17 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"

typedef struct {
    short h;
    unsigned char b2;
    unsigned char b3;
} Tbl_800B149C;

typedef struct {
    unsigned char f;
    unsigned char b;
    short t;
} Sub_800C7180;

extern struct {
    int x;
    int y;
    Sub_800C7180 s[2];
} D_800C7180;

extern Tbl_800B149C D_800B149C[];

void func_8004287C(int a0)
{
    struct { int x; int y; Sub_800C7180 s[2]; } *p = (void *)&D_800C7180;
    if (p->x == -1 || a0 < p->x) {
        Tbl_800B149C *t = D_800B149C + a0;
        int v;
        p->x = a0;
        v = t->h;
        p->s[0].f = 1;
        p->y = v;
        p->s[0].t = 0;
        p->s[0].b = t->b2;
        p->s[1].f = 1;
        p->s[1].t = 0;
        p->s[1].b = t->b3;
    }
}
