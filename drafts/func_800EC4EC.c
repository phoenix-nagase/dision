#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
#include "psyq/libgpu.h"

/* Used by this file alone; defined in another. */
extern char *D_80112DFC;
extern short *D_80112DB0;
struct S_8010B400 { short f0; short f; short pad1[2]; };
extern struct S_8010B400 D_8010B400[];
extern char *D_80112E00;
extern unsigned char *D_80112E04;
extern unsigned char D_80112750[];
extern char *D_80112DB8;
extern unsigned char D_8010B368[];

extern void func_800EC340(void);

void func_800EC4EC(RECT *a, RECT *b, RECT *c, RECT *d, int n)
{
    int i;
    char *p;

    *(RECT *)(D_80112DFC + 0x150) = *c;
    *(RECT *)(D_80112DFC + 0x158) = *a;
    *(int *)(D_80112DFC + 0x1A0) = n;
    for (i = 0; i < n; i++) {
        p = D_80112DFC;
        *(RECT *)(p + 0x160 + i * 8) = *b++;
        *(RECT *)(p + 0x180 + i * 8) = *d++;
    }
    p = D_80112DFC;
    *(int *)p = *(int *)((char *)D_800BCE60 + 4);
    *(int *)(p + 0x1A8) = *(int *)(p + 0x1A4) + 4;
    func_800A8318(a, 0, 0, 0);
    for (i = 0xFF; i >= 0; i--) {
    }
    func_800A8440((int)c, *(int *)(D_80112DFC + 0x1AC) + 4);
    p = D_80112DFC;
    *(short *)(p + 0x1B0) = a->w / 8;
    *(short *)(p + 0x1B2) = a->h / 8;
    *(short *)(p + 0x1B4) = 4;
    *(short *)(p + 0x1B6) = 4;
    *(int *)(p + 0x1B8) = 0;
    *(short *)(p + 8) = 4;
    *(short *)(p + 0xA) = 0;
    func_800EC340();
    *(int *)(D_80112DFC + 0x8000 + 0x4DC4) = 0;
    *(int *)(D_80112DFC + 0x8000 + 0x4DC8) = 0;
}
