/* z-ai/glm-5.3-flash, round 3 of 6: 10 word(s) differ */
#include "common.h"

struct S_80112E04 {
    unsigned char b0;
    unsigned char pad[0x3D1];
    unsigned char b3D2;
    unsigned char pad2;
    unsigned short h3D4;
};
extern struct {
    struct S_80112E04 *ptr;
} D_80112E04;
extern short D_8010E634[];

void func_800F59B4(void)
{
    struct S_80112E04 *s = D_80112E04.ptr;
    short *t = D_8010E634;
    int c = s->h3D4;
    int b = s->b0;

    c = c + 1;
    s->h3D4 = c;
    if ((short)c < t[b])
        return;
    if (b != 0)
        s->b3D2 = 1;
    else
        s->b0 = b + 1;
    D_80112E04.ptr->h3D4 = 0;
}
