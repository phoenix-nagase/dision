/* z-ai/glm-5.3-flash, round 2 of 5: 45 word(s) differ */
#include "common.h"

typedef struct {
    short pad0[10];
    void *unk14;
} S1;

typedef struct {
    short unk00;
    short unk02;
    short unk04;
    short unk06;
    short unk08;
    short unk0A;
    short unk0C;
    short unk0E;
    short unk10;
    short unk12;
    short unk14;
    short unk16;
} S2;

extern S1 *D_80112DB0;

short func_800ED880(void) {
    S1 *p = D_80112DB0;
    S2 *r;
    short *q;
    short b, c, d;
    short v10, v14, v12, v16;
    int a;

    q = p->unk14;
    p->unk14 = q + 8;
    a = q[0];
    r = (S2 *)((char *)p + a * 0xA0 + 0x52C);
    r->unk00 = 4;
    b = q[1];
    v10 = r->unk10;
    v14 = r->unk14;
    r->unk02 = b;
    c = q[2];
    r->unk04 = c;
    d = q[3];
    v12 = r->unk12;
    v16 = r->unk16;
    r->unk08 = v10;
    r->unk0C = v14;
    r->unk0A = v12;
    r->unk14 = 1;
    r->unk16 = 2;
    r->unk0E = v16;
    r->unk10 = v10 + v14 / 2;
    r->unk06 = d;
    v12 = r->unk0A + v16 / 2 - 1;
    r->unk12 = v12;
    return v12;
}
