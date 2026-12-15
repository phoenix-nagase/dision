/* claude-sonnet-5-5, round 4 of 7: size differs: retail 164, built 180 (44 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

typedef struct { int f0; int f4; char pad8[0x10]; int f18; int f1C; } Loc98;
extern Unk800BD094 *D_800BD094;
extern Loc98 *D_800BD098;
extern int func_800718A0();
extern void func_80029448();
extern void func_80071770();
extern void func_80068A58();

void func_80071C9C(int a0) {
    Unk800BCE4C *s;
    int buf[8];

    if (D_800BD098->f1C == 0) {
        return;
    }
    if (func_800718A0(a0, D_800BD098->f4, 0xB4) == 0) {
        return;
    }
    D_800BD094->f8 |= 0x4000;
    D_800BD098->f1C = D_800BD098->f1C - 1;
    s = *D_800BCE5C;
    func_8002DB4C(0x10);
    func_80029448(5);
    func_80071770(s, buf);
    func_80068A58(s->f0, buf, s->f38, D_800BD098->f18);
}
