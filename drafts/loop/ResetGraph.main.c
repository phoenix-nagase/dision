/* claude-sonnet-5-5, round 1 of 4: size differs: retail 372, built 384 (83 word(s) differ word by word) */
#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "psyq/libspu.h"
#include "psyq/libpress.h"
#include "sdk_internal.h"

extern char D_80192EE0[];
extern char D_80192F28[];
extern unsigned char gpuDebugLevel;
extern int (*gpuDebugPrint)();
extern int *D_80192F20;
extern char gpuResetTablesFormat[];
extern char gpuResetGraphFormat[];
extern struct { unsigned short a, b; } D_80192FA8[];
extern struct { unsigned short a, b; } D_80192FB4[];
extern int func_80128048();
extern int gpuFillBytes();
extern int GPU_cw();
extern int printf();

int ResetGraph(int mode)
{
    unsigned char *e;
    switch (mode & 7) {
    case 3:
    case 0:
        printf(gpuResetTablesFormat, D_80192EE0, D_80192F28);
    case 5:
        e = (unsigned char *)D_80192F28;
        gpuFillBytes(e, 0, 0x80);
        ResetCallback();
        GPU_cw((int)D_80192F20 & 0xFFFFFF);
        e[0] = func_80128048(mode);
        e[1] = 1;
        *(unsigned short *)(e + 4) = *(unsigned short *)((char *)D_80192FA8 + e[0] * 4);
        *(unsigned short *)(e + 6) = *(unsigned short *)((char *)D_80192FB4 + e[0] * 4);
        gpuFillBytes(e + 0x10, -1, 0x5C);
        gpuFillBytes(e + 0x6C, -1, 0x14);
        return e[0];
    default:
        if (gpuDebugLevel >= 2)
            gpuDebugPrint(gpuResetGraphFormat, mode);
        ((int (*)())D_80192F20[13])(1);
        return 0;
    }
}
