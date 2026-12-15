/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 128, built 132 (28 word(s) differ word by word) */
#include "common.h"

struct S_800BCE60 { char pad_128[0x128]; int field_128; int field_12C; };
extern struct S_800BCE60 **D_800BCE60;
extern char *D_80112DDC;
void func_800DEE08(int, int, int, int);
int func_800DEE84(int);

void func_800DA5EC(void)
{
    struct S_800BCE60 *v = *D_800BCE60;
    if (v->field_12C & 0x10 && !(v->field_128 & 0x2F))
    {
        func_800DEE08(1, 2, 0x1E, 0x1E);
    }
    if (func_800DEE84(1) == 2)
    {
        *(char *)(D_80112DDC + 1) = 2;
    }
}
