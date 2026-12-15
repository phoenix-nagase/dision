/* claude-sonnet-5-5, round 2 of 5: size differs: retail 400, built 388 (77 word(s) differ word by word) */
#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
#include "psyq/libgpu.h"

extern char *D_80112DF0;
extern char D_800CCD74[];
extern char D_800CCD84[];
extern char D_800CCD9C[];
extern void func_800E3E34(void);

typedef struct { int a, b, c; short d; } S14;
typedef struct { int a[5]; short s; char c; } S23;
typedef struct { int a[5]; short s; char c; } __attribute__((packed)) S23P;

void func_800E3E3C(void) {
    char *p;
    short i;
    char *base;

    p = D_80112DF0;
    *(short *)(p + 0x358) = 0;
    *(short *)(p + 0x35A) = 0;
    *(short *)(p + 0x35C) = 0;
    func_800E3AE8();
    func_800E3B7C();
    func_800E3E34();
    func_800E25D4();
    p = D_80112DF0;
    *(char *)(p + 0x336) = 0;
    *(int *)(p + 0x320) = 0;
    *(short *)(p + 0x4C) = 0;
    *(short *)(p + 0x4E) = 0;
    *(short *)(p + 0x50) = 0;
    *(short *)(p + 0x52) = 0;
    *(char *)(D_80112DF0 + 0x334) = 0;
    base = D_80112DF0;
    *(S14 *)(base + 0x338) = *(S14 *)D_800CCD74;
    *(S23 *)(D_80112DF0 + 0x2B4) = *(S23 *)D_800CCD84;
    *(S23P *)(D_80112DF0 + 0x2CE) = *(S23P *)D_800CCD9C;
    i = 0;
    do {
        *(short *)(base + i * 2 + 0x2C) = 2;
        *(short *)(base + i * 2 + 0x30) = 2;
        i++;
    } while (i < 2);
}
