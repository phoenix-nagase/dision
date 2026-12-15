/* z-ai/glm-5.3-flash, round 4 of 7: size differs: retail 164, built 192 (48 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern Unk800BD098 *D_800BD098;
extern Unk800BD094 *D_800BD094;
extern char **D_800BCE5C;
extern int func_800718A0(int, void *, int);
extern void func_8002DB4C(int);
extern void func_80029448(int);
extern void func_80071770(void *, void *);
extern void func_80068D0C(int, void *, void *, int);

void func_80071BF8(int arg) {
    char buf[0x18];
    char *s0;

    if (((Unk800BD098 *)D_800BD098)->f1C != 0) {
        if (func_800718A0(arg, *(void **)((char *)D_800BD098 + 4), 0xFA) != 0) {
            *(int *)((char *)D_800BD094 + 0x10) |= 0x4000;
            ((Unk800BD098 *)D_800BD098)->f1C =
                ((Unk800BD098 *)D_800BD098)->f1C - 1;
            s0 = *D_800BCE5C;
            func_8002DB4C(0xE);
            func_80029448(4);
            func_80071770(s0, buf);
            func_80068D0C(*(int *)s0, buf, s0 + 0x38,
                          *(int *)((char *)D_800BD098 + 0x18));
        }
    }
}
