/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 164, built 180 (43 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern Unk800BD094 *D_800BD094;
extern void *D_800BD098;
extern void **D_800BCE5C;
extern int func_800718A0(int, int, int);
extern void func_8002DB4C(int);
extern void func_80029448(int);
extern void func_80071770(void *, void *);
extern void func_80068BA8(int, int, void *, void *);

void func_80071EBC(int arg)
{
    int buf[6];
    int *p;
    void *s;
    Unk800BD094 *q;

    p = (int *)D_800BD098;
    if (p[7] == 0)
        return;
    if (func_800718A0(arg, p[1], 0x5A) == 0)
        return;
    q = D_800BD094;
    *(int *)((char *)q + 0x10) |= 0x4000;
    p[7] = p[7] - 1;
    s = D_800BCE5C[0];
    func_8002DB4C(0xE);
    func_80029448(8);
    func_80071770(s, buf);
    func_80068BA8(*(int *)s, p[6], (char *)s + 0x38, buf);
}
