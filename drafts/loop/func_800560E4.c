/* z-ai/glm-5.3-flash, round 4 of 7: 2 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

Unk800BCE60 *D_800BCE60;
extern void func_80054EBC(unsigned char *, unsigned char *);

unsigned char *func_800560E4(unsigned char *p)
{
    unsigned char *a1;
    unsigned char c0;
    unsigned char c1;
    Unk800BCE60 *v;
    unsigned char *end;
    unsigned char *a0;
    unsigned char b;

    a1 = p;
    c0 = *a1;
    a1 = a1 + 1;
    c1 = *a1;
    v = D_800BCE60;
    end = a1 + c1;
    a1 = a1 + 1;
    if (c0 == *((unsigned char *)v + 0x394)) {
        a0 = a1 + 1;
    } else {
        b = *a1;
        a0 = a1 + b;
    }
    func_80054EBC(a0, a1);
    return end;
}
