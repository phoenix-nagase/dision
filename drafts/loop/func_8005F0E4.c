/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 64, built 72 (16 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern int *D_800BCE54;

void func_8005F0E4(int a0) {
    if (a0 == 0) {
        *D_800BCE54 &= -5;
    } else {
        *D_800BCE54 |= 4;
    }
}
