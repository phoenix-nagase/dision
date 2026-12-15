/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 112, built 120 (28 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern Unk800BD094 *D_800BD094;

void func_800718E0(void)
{
    int i;

    for (i = 0; i < 12; i++) {
        unsigned char *p = (unsigned char *)D_800BD094 + i;
        unsigned char c = p[0x58];
        if (c != 0) {
            p[0x58] = c - 1;
        }
    }
    for (i = 0; i < 12; i++) {
        unsigned char *p = (unsigned char *)D_800BD094 + i;
        unsigned char c = p[0x64];
        if (c != 0) {
            p[0x64] = c - 1;
        }
    }
}
