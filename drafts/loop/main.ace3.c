/* claude-sonnet-5-5, round 2 of 5: size differs: retail 424, built 408 (60 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libapi.h"
#include "psyq/stdio.h"

extern int *D_800BCE48;
void func_80025F68(void);
void func_80025BC8(void);
void func_80026050(void);
void func_80026E84(void);
void func_80028C24(void *, void *, void *);
void func_8002E1F4(void);
void func_80026350(void);
int func_800278A8(int, int);
void func_800260C0(void);

int main(void)
{
    char *p;
    unsigned *f;
    unsigned v;

    func_80025F68();
    VSync(0);
    SetDispMask(1);
    for (;;) {
        func_80025BC8();
        func_80026050();
        func_80026E84();
        p = (char *)D_800BCE60;
        func_80028C24(p + 0x50, p + 0x120, p + 0x15C);
        func_8002E1F4();
        func_80026350();
        func_8002C4DC();
        p = (char *)D_800BCE60;
        *(int *)(((char *)D_800BCE60) + 0x14) = func_800278A8(*(int *)(p + 0xC), *(int *)(p + 0x14));
        *(int *)(((char *)D_800BCE60) + 0x48) = GetRCnt(0xF2000001);
        DrawSync(0);
        *(int *)(((char *)D_800BCE60) + 0x4C) = GetRCnt(0xF2000001);
        VSync(D_800BCE48[5]);
        *(int *)(((char *)D_800BCE60) + 0x20) = VSync(-1);
        ResetRCnt(0xF2000001);
        func_800260C0();
        f = (unsigned *)D_800BCE60;
        v = *f;
        if (v & 8) {
            *f = v & ~8;
            DrawSync(0);
        }
        f = (unsigned *)D_800BCE60;
        v = *f;
        if (v & 0x10000000) {
            *f = v & 0xD3FFFFFF;
            continue;
        }
        if (v & 0x4000000) {
            *f = (v & 0xFBFFFFFF) | 0x20000000;
        }
        f = (unsigned *)D_800BCE60;
        v = *f;
        if (v & 0x8000000) {
            *f = (v & 0xF7FFFFFF) & 0xDFFFFFFF;
        }
    }
}
