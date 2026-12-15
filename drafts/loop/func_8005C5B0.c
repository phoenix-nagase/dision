/* z-ai/glm-5.3-flash, round 3 of 6: 44 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

void func_8005C5B0(char *a3)
{
    int i;
    char *p;

    p = a3 + 0x6B;
    for (i = 0; i < 2; i++) {
        p[-4] = 5;
        p[0] = 0x2A;
        p += 0x18;
    }

    p = a3 + 7;
    for (i = 0; i < 5; i++) {
        int v;
        p[0] = 0x64;
        v = 0x64 | 2;
        p[-4] = 4;
        *(short *)&p[7] = 0x7F98;
        p[0] = v;
        p += 0x14;
    }

    *(short *)&a3[0xD] = 0x19;
    *(short *)&a3[0x10] = 0x44;
    *(short *)&a3[0x12] = 0x14;
    *(short *)&a3[8] = 0xA;
    *(short *)&a3[0xA] = 0x80;

    *(u32 *)&a3[0x64] = (*(u32 *)&a3[0x64] & 0xFF000000) | ((u32)(a3 + 0x7C) & 0xFFFFFF);
    *(u32 *)&a3[0x7C] = (*(u32 *)&a3[0x7C] & 0xFF000000) | ((u32)a3 & 0xFFFFFF);
}
