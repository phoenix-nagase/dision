/* claude-sonnet-5-5, round 3 of 6: size differs: retail 524, built 512 (118 word(s) differ word by word) */
#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
#include "psyq/libgpu.h"

extern char D_800CCD38[];
extern char D_800CCD3C[];
extern char D_800CCD64[];
extern char *D_80112DEC;

struct S3 { short a; char b; };
struct S39 { int a[9]; short b; char c; };
struct S5 { char c[5]; };

void func_800E38DC(int a, int b)
{
    int *p[4];
    int i, j, n;
    int *src = (int *)b;

    D_80112DEC = (char *)func_80027410(0x280);
    *(struct S3 *)D_80112DEC = *(struct S3 *)D_800CCD38;
    D_80112DEC[2] = 0x13;
    D_80112DEC[3] = 2;
    *(struct S39 *)(D_80112DEC + 4) = *(struct S39 *)D_800CCD3C;
    for (i = 2; i >= 0; i--)
        ((int *)(D_80112DEC + 8))[i + 0x11] = 0;
    *(short *)(D_80112DEC + 0x50) = 1;
    *(struct S5 *)(D_80112DEC + 0x52) = *(struct S5 *)D_800CCD64;
    D_80112DEC[0x56] = 0;
    D_80112DEC[0x57] = 0;
    *(int *)(D_80112DEC + 0x58) = 0;
    *(int *)(D_80112DEC + 0x5C) = 0;
    n = ((int (*)(int, int))func_800ECD4C)(a, (int)p);
    D_80112DEC[2] = n + 0x10;
    for (i = 0; i < 8; i++)
        ((int *)(D_80112DEC + 0x60))[i] = p[0][i + 5];
    for (j = 0; j < n; j++) {
        for (i = 0; i < 0x20; i++)
            ((int *)(D_80112DEC + 0x80 + j * 0x80))[i] = p[j][i + 16];
    }
    for (i = 0; i < 0x20; i++)
        ((int *)(D_80112DEC + 0x200))[i] = src[i];
}
