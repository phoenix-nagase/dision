/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 204, built 196 (44 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern char *D_800BCE54;

void func_80079730(int *src, int *src2, short mode)
{
    int *p;

    if (src == 0 || mode == 0) {
        *(short *)(*(int **)(D_800BCE54 + 0x28) + 0x15C) = 0;
        return;
    }
    p = *(int **)(D_800BCE54 + 0x28);
    p[0x4D] = src[0];
    p[0x4E] = src[1];
    p[0x4F] = src[2];
    *(short *)((char *)p + 0x144) = *(short *)((char *)src + 0x10);
    *(short *)((char *)p + 0x146) = *(short *)((char *)src + 0x12);
    *(short *)((char *)p + 0x148) = *(short *)((char *)src + 0x14);
    p[0x53] = src2[0];
    p[0x54] = src2[1];
    p[0x55] = src2[2];
    p = *(int **)(D_800BCE54 + 0x28);
    if (*(short *)((char *)p + 0x15C) == 0) {
        *(short *)((char *)p + 0x15E) = 1;
    }
    *(short *)((char *)p + 0x15C) = mode;
}
