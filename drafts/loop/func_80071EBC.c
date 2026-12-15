/* claude-opus-5-5, round 2 of 2: size differs: retail 164, built 172 (27 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

Unk800BD094 *D_800BD094;
int *D_800BD098;
extern int func_800718A0(int, int, int);
extern void func_80029448(int);
extern void func_80071770(Unk800BCE4C *, Unk80071770 *);
extern void func_80068BA8(int, Unk80071770 *, void *, int);

void func_80071EBC(int arg)
{
    Unk80071770 buf;
    Unk800BCE4C *s;

    if (D_800BD098[7] == 0)
        return;
    if (func_800718A0(arg, D_800BD098[1], 0x5A) == 0)
        return;
    *(int *)((char *)D_800BD094 + 0x10) |= 0x4000;
    D_800BD098[7] = D_800BD098[7] - 1;
    s = *D_800BCE5C;
    func_8002DB4C(0xE);
    func_80029448(8);
    func_80071770(s, &buf);
    func_80068BA8(s->f0, &buf, s->f38, D_800BD098[6]);
}
