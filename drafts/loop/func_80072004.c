/* z-ai/glm-5.3-flash, round 6 of 7: size differs: retail 144, built 172 (38 word(s) differ word by word) */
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

void func_80072004(void) {
    if (*(volatile int *)((char *)D_800BD098 + 0x1C)) {
        if (func_800718A0(*(int *)((char *)D_800BD098 + 4), 0xB4)) {
            *(volatile int *)((char *)D_800BD094 + 0x10) |= 0x4000;
            *(volatile int *)((char *)D_800BD098 + 0x1C) =
                *(volatile int *)((char *)D_800BD098 + 0x1C) - 1;
            func_8002DB4C(0x58);
            func_80068FA8(*(void **)D_800BCE5C,
                          *(void **)D_800BCE5C + 8,
                          *(void **)D_800BCE5C + 0x38,
                          *(int *)((char *)D_800BD098 + 0x18));
        }
    }
}
