/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 132, built 136 (11 word(s) differ word by word) */
#include "common.h"

struct S_80112DC4 {
    u8 pad[0x7D];
    u8 b7D;
    u8 pad2[0x1C6 - 0x7E];
    short h1C6;
};

struct S_800BCE48 {
    u8 pad[0x10];
    u8 b10;
    u8 b11;
    u8 b12;
    u8 pad2[0xC];
    int w0;
};

extern struct S_80112DC4 *D_80112DC4;
extern volatile struct S_800BCE48 *D_800BCE48;
extern void func_800FF19C(int);

void func_800DE4BC(void)
{
    struct S_80112DC4 *p;

    p = D_80112DC4;
    p->b7D = p->b7D + 1;

    D_800BCE48->b10 = 0x8F;
    D_800BCE48->b11 = 0x87;
    D_800BCE48->b12 = 0x53;
    D_800BCE48->w0 |= 8;
    func_800FF19C(2);

    p = D_80112DC4;
    p->h1C6 = 10;
}
