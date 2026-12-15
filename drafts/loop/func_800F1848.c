/* claude-sonnet-5-5, round 1 of 4: size differs: retail 564, built 568 (30 word(s) differ word by word) */
#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
#include "psyq/libgpu.h"

extern char *D_800BCE60;
extern volatile int *D_80112DC0;
extern int *D_80112DC4;
extern int func_8002B59C(void);
extern int func_8002CAE4(int);
extern void func_800DEDF0(int, int);
extern void func_800DEE08(int, int, int, int);
extern int func_800DEE84(int);
void func_800EE9E4(void *);
extern int func_8002DB4C(int);
extern int func_8002C6A8(int, int);
extern int func_800F07B0(void);
extern int func_800F0174(int);

struct S_8010B400_l { char pad[6]; unsigned char f6; char pad2; };
extern struct S_8010B400_l D_8010B400[];
extern char *D_80112DB0;

int func_800F1848(void)
{
    int r;
    int t;
    int v;
    struct S_8010B400_l *tbl;

    r = func_800DEE84(3);
    func_800EE9E4(0);
    if (*(int *)(D_80112DB0 + 0x1698) != 0) {
        if (func_8002B59C() == 0) {
            t = *(int *)(D_80112DB0 + 0xF44);
            if (t > 0) {
                *(int *)(D_80112DB0 + 0xF44) = t - 1;
                return 0;
            }
        }
        if (*(int *)(D_80112DB0 + 0x1698) != 0) {
            if (func_8002CAE4(*(int *)((char *)D_80112DC4 + 0x12C)) == -1) {
                func_800DEE08(3, 3, -1, -1);
            } else if (*(int *)(D_800BCE60 + 0x12C) & 0x10) {
                func_800DEE08(3, 3, -1, -1);
                func_8002C6A8(0, 0);
            }
        }
    }
    if (r == 0) {
        func_800F07B0();
        func_800DEDF0(0, *(int *)(D_80112DB0 + 0xF30) | (1 << *(int *)(D_80112DB0 + 0x1C)));
        tbl = D_8010B400;
        v = func_800F0174(tbl[**(short **)(D_80112DB0 + 0x189C)].f6);
        *(int *)(D_80112DB0 + 0x16AC) = v;
        func_800DEE08(1, 1, 0, 15);
        if (*(int *)(D_80112DB0 + 0x16AC) != 0)
            func_800DEE08(*(int *)(D_80112DB0 + 0x16AC), 1, 0, 15);
        func_8002DB4C(100);
        v = tbl[**(short **)(D_80112DB0 + 0x189C)].f6;
        if (v == 0) {
            *(char *)(D_80112DC0[0x5C / 4] + 0x32) = 0;
            *(short *)((char *)D_80112DC4 + 0x86) = 8;
        } else {
            if (v == 1)
                *(char *)(D_80112DC0[0x5C / 4] + 0x32) = v;
            *(short *)((char *)D_80112DC4 + 0x86) = 8;
        }
    }
    return 0;
}
