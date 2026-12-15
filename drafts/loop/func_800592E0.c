/* claude-sonnet-5-5, round 2 of 5: 22 word(s) differ, plus 2 relocated word(s) unchecked */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern int func_80059488(void *p, int a, int b);
extern int func_800598BC(void *p, int a, int b);
extern int func_80059BD8(void *p, int a, int b);
extern int func_80059E1C(void *p, int a, int b);
extern int func_8005A034(void *p, int a, int b);
extern void func_8005A2C4(int a, int b);

void func_800592E0(unsigned char *p, int a1, int a2)
{
    int r;
    unsigned char *q;

    q = p + (p[0x10] * 7 + p[0x9F] * 35) * 2;
    if (*(int *)(p + 4) == *(short *)(q + 0x16) + *(short *)(q + 0x1E)) {
        p[0xA] = 0;
        *(int *)(p + 0xC) = 0;
        p[0x10] = p[0x10] + 1;
    }
    q = p + (p[0x10] * 7 + p[0x9F] * 35) * 2;
    if (*(int *)(p + 4) == *(short *)(q + 0x14)) {
        unsigned char t = q[0x12];
        *(int *)(p + 0xC) = 0;
        p[0xA] = t;
    }
    switch (p[0xA]) {
    case 0:
        a1 = func_80059488(p, a1, a2);
        break;
    case 1:
        r = func_80059488(p, a1, a2);
        a1 = func_800598BC(p, r, a2);
        *(int *)(p + 0xC) = *(int *)(p + 0xC) + 1;
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        r = func_80059488(p, a1, a2);
        a1 = func_80059BD8(p, r, a2);
        *(int *)(p + 0xC) = *(int *)(p + 0xC) + 1;
        break;
    case 6:
        a1 = func_80059E1C(p, a1, a2);
        *(int *)(p + 0xC) = *(int *)(p + 0xC) + 1;
        break;
    case 7:
        a1 = func_8005A034(p, a1, a2);
        *(int *)(p + 0xC) = *(int *)(p + 0xC) + 1;
        break;
    case 8:
    case 9:
        a1 = func_80059488(p, a1, a2);
        *(int *)(p + 0xC) = *(int *)(p + 0xC) + 1;
        break;
    }
    func_8005A2C4(a1, a2);
}
