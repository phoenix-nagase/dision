/* z-ai/glm-5.3-flash, round 5 of 7: size differs: retail 240, built 244 (24 word(s) differ word by word) */
#include "common.h"

typedef void (*Fn)(void *);

typedef struct {
    unsigned char pad0[0x7C];
    unsigned char b7C;
    unsigned char b7D;
    unsigned char pad1[0x1C4 - 0x7E];
    short h1C4;
    short h1C6;
    unsigned char pad2[0x274 - 0x1C8];
    int p274;
} S1;

typedef struct {
    unsigned char b0;
    unsigned char b1;
    unsigned char b2;
    unsigned char pad[5];
    int w8;
} S2;

extern S1 *volatile D_80112DC4;
extern S2 *D_80112DDC;
extern Fn *D_8010AD00[];
extern void (*D_8010AC6C[])(void);
extern void func_80027538(void *);

void func_800DE3CC(void)
{
    volatile S1 *p;

    D_80112DDC->w8 = D_80112DC4->p274;
    D_8010AD00[D_80112DDC->b0][D_80112DDC->b1](D_80112DDC);
    if (D_80112DDC->b2 == 1) {
        D_80112DC4->b7C = 0;
        D_80112DC4->b7D = 0;
        p = D_80112DC4;
        p->h1C4 = 0;
        p->h1C6 = 0;
        func_80027538(D_80112DDC);
    }
    D_8010AC6C[D_80112DC4->h1C6]();
    D_80112DC4->p274 = D_80112DDC->w8;
}
