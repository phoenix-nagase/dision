/* claude-sonnet-5-5, round 3 of 6: size differs: retail 660, built 664 (41 word(s) differ word by word) */
#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
#include "psyq/libgpu.h"

extern short *D_80112DB0;
struct S_8010B400 { char pad[5]; unsigned char f5; char pad2[2]; };
extern struct S_8010B400 D_8010B400[];
typedef struct { char a[8]; } B8;
extern char D_800CCF60[];
extern char D_800CCF68[];
extern void func_8002D6E0(int);
extern void func_800A8500(void *, int, int);
extern void func_800EDDF4(void);

void func_800F1430(void)
{
    int *s3;
    int *s1;
    int s0;
    int s2;
    B8 buf1;
    B8 buf2;

    func_800EE9E4(0);
    if (*(int *)(D_800BCE60 + 0x44) != 0)
        return;
    s0 = *(int *)((char *)D_800BCE50 + 0x60);
    s3 = (int *)func_80027338(s0);
    *(int *)((char *)D_80112DC4 + 0x28) = s0;
    if (*(int *)s3[3] != 0)
        func_8002D6E0(s3[3]);
    *(int *)((char *)D_80112DB0 + 0xF34) = s3[0];
    *(unsigned char *)(*(int *)((char *)D_80112DC0 + 0x5C) + 0x33) =
        D_8010B400[**(short **)((char *)D_80112DB0 + 0x189C)].f5;
    s2 = *(int *)s3[1];
    buf1 = *(B8 *)D_800CCF60;
    *(int *)((char *)D_80112DC4 + 0xB0) = 0;
    *(int *)((char *)D_80112DC4 + 0xB4) = 0;
    s1 = (int *)func_80027338(s3[1]);
    buf2 = *(B8 *)D_800CCF68;
    func_800A8500(&buf2, 0x340, 0x100);
    func_800A8194(0);
    *(int *)((char *)D_80112DB0 + 0x1694) = 0;
    switch (s2) {
    case 1:
        func_800ECF88(s1[0]);
        break;
    case 2:
        func_800ECF88(s1[0]);
        func_800ECF88(s1[1]);
        break;
    case 3:
        func_800ECF88(s1[0]);
        func_800ECF88(s1[1]);
        func_800ECF88(s1[2]);
        break;
    case 4:
        func_800ECF88(s1[0]);
        func_800ECF88(s1[1]);
        func_800ECF88(s1[2]);
        func_800ECF88(s1[3]);
        break;
    }
    if (*(int *)s3[2] != 0) {
        func_800ECE38(s3[2], 0x4000);
        func_800EDDF4();
    }
    func_80027538(s1[0]);
    s0 = func_80027410(0x8100);
    *(int *)((char *)D_80112DB0 + 0x1694) = s0;
    func_800A84A0((int)&buf1, s0);
    func_800A8194(0);
    *(short *)((char *)D_80112DC4 + 0x86) = 6;
}
