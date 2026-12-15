/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 164, built 184 (46 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

typedef struct { s32 f0; s32 f4; char pad8[0x14]; s32 f18; s32 f1C; } S800BD098;
extern S800BD098 *D_800BD098;
typedef struct { s32 f0; s32 f4; s32 f8; s32 f10; } S800BD094;
extern S800BD094 *D_800BD094;
typedef struct { s32 f0; char pad4[0x34]; } S800BCE5C;
extern S800BCE5C **D_800BCE5C;

void func_80071AB0(void)
{
    int buf[6];
    int pad[4];
    S800BD098 *p;
    S800BCE5C *q;

    p = D_800BD098;
    if (p->f1C == 0)
        return;
    if (func_800718A0(p->f4, 0x4B) == 0)
        return;
    D_800BD094->f10 |= 0x4000;
    p = D_800BD098;
    p->f1C = p->f1C - 1;
    q = *D_800BCE5C;
    func_8002DB4C(0xE);
    func_80029448(2);
    func_80071770(q, buf);
    func_80068C0C(q->f0, buf, (char *)q + 0x38, D_800BD098->f18);
}
