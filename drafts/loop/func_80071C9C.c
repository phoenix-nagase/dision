/* z-ai/glm-5.3-flash, round 4 of 7: size differs: retail 164, built 188 (45 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern Unk800BD094 *D_800BD094;
extern void *D_800BD098;
extern void *D_800BCE5C;
extern int func_800718A0(int, int);
extern void func_8002DB4C(int);
extern void func_80029448(int);
extern void func_80071770(void *, void *);
extern void func_80068A58(int, void *, void *, int);

void func_80071C9C(void) {
    char *p;
    Unk800BD094 *q;
    void *r;
    int buf[6];

    p = (char *)D_800BD098;
    if (*(s32 *)(p + 0x1C) == 0) {
        return;
    }
    if (func_800718A0(*(s32 *)(p + 4), 0xB4) == 0) {
        return;
    }
    q = D_800BD094;
    q->f0 = q->f0 | 0; /* placeholder */
    *(s32 *)((char *)q + 0x10) |= 0x4000;
    *(s32 *)(p + 0x1C) = *(s32 *)(p + 0x1C) - 1;
    r = *(void **)D_800BCE5C;
    func_8002DB4C(0x10);
    func_80029448(5);
    func_80071770(r, buf);
    func_80068A58(*(s32 *)r, buf, (char *)r + 0x38, *(s32 *)(p + 0x18));
}
