/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 164, built 184 (46 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern Unk800BD094 *D_800BD094;
extern int *D_800BD098;
extern char *D_800BCE5C;
extern int func_800718A0(int, int);
extern void func_8002DB4C(int);
extern void func_80029448(int);
extern void func_80071770(void *, void *);
extern void func_80068AFC(int, void *, void *, int);

void func_80071D40(void) {
    char buf[0x18];
    char *s0;

    if (D_800BD098[7] != 0) {
        if (func_800718A0(D_800BD098[1], 0xB4) != 0) {
            *(s32 *)((char *)D_800BD094 + 0x10) |= 0x4000;
            D_800BD098[7] = D_800BD098[7] - 1;
            s0 = *(char **)&D_800BCE5C;
            func_8002DB4C(0xF);
            func_80029448(6);
            func_80071770(s0, buf);
            func_80068AFC(*(int *)s0, buf, s0 + 0x38, D_800BD098[6]);
        }
    }
}
