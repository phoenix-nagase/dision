/* claude-sonnet-5-5, round 3 of 6: size differs: retail 588, built 596 (83 word(s) differ word by word) */
#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
#include "psyq/libgpu.h"

extern char *D_80112DB0;
extern char D_8010B400[];
extern void func_800F07F4(void);
extern int func_800F00A8(int);

int func_800F23CC(void)
{
    int r;
    int t;
    unsigned char *e;

    r = func_800DEE84(3);
    ((void (*)(void))func_800EE9E4)();
    if (*(int *)(D_80112DB0 + 0x1698) != 0) {
        if (func_8002B59C() == 0) {
            *(int *)(D_80112DB0 + 0xF44) = *(int *)(D_80112DB0 + 0xF44) - 1;
            return 0;
        }
        if (*(int *)(D_80112DB0 + 0x1698) != 0) {
            if (func_8002CAE4(D_80112DC4[0x12C / 4]) == -1) {
                func_800DEE08(3, 3, -1, -1);
            } else if (*(int *)(D_800BCE60 + 0x12C) & 0x10) {
                func_800DEE08(3, 3, -1, -1);
                func_8002C6A8(0, 0);
            }
        }
    }
    if (r != 0)
        return 0;
    func_800F07B0();
    func_800F07F4();
    t = func_800F00A8(((unsigned char *)D_8010B400)[**(short **)(D_80112DB0 + 0x189C) * 8 + 6]);
    *(int *)(D_80112DB0 + 0x1C) = t;
    if (*(int *)(D_80112DB0 + 0xC) != 0) {
        e = (unsigned char *)D_8010B400 + **(short **)(D_80112DB0 + 0x189C) * 8;
        t = e[6];
        if (t != 10) {
            switch (t) {
            case 0:
            case 1:
            case 2:
                if (*(unsigned *)(D_80112DB0 + 0x24) < 3) {
                    *(short *)((char *)D_80112DC4 + 0x86) = 5;
                } else {
                    *(short *)((char *)D_80112DC4 + 0x86) = 14;
                    *(int *)(D_80112DB0 + 0x10) = 30;
                }
                break;
            case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 11:
                if (*(unsigned *)(D_80112DB0 + 0x24) < 3) {
                    *(short *)((char *)D_80112DC4 + 0x86) = 14;
                    *(int *)((char *)D_80112DC4 + 0x1A4) = 30;
                } else {
                    *(short *)((char *)D_80112DC4 + 0x86) = 5;
                }
                break;
            }
            return 0;
        }
    }
    *(short *)((char *)D_80112DC4 + 0x86) = 14;
    *(int *)((char *)D_80112DC4 + 0x1A4) = 30;
    return 0;
}
