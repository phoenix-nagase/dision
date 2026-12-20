#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"

extern char *D_80112DAC;
extern unsigned char D_801127AC[];
typedef struct { short f0, f2; } Pair;
extern Pair D_80112AAC[];
extern void (*D_80112B9C[])(short);
extern void func_8002CC44(int, int, int);
extern void func_8002D6E0(int);
extern void func_800ECEC8(int);
extern int func_800F3218(int);
extern void setOverlayTextBlend(short);
extern void func_800F34B0(int);
extern void func_800F34C8(int, int, int);
extern void selectOverlayFont(int);
extern void func_801020C0(short);
extern void func_801020F4(void);
extern void func_80102564(void);
extern void func_80105F04(void);
extern void func_80105F78(void);

int func_801067B0(void)
{
    short t;
    char *q, *p;

    t = *(short *)(D_800BCE60 + 0x38C);
    if (*(short *)(D_801127AC + t * 12) == -1) {
        ((Unk80112DC4_84 *)D_80112DC4)->f84 += 1;
        return 0;
    }
    func_801020C0(t);
    func_80105F04();
    func_80105F78();
    func_801020F4();
    func_800F7514(D_801127AC);
    if (D_80112AAC[*(short *)(D_800BCE60 + 0x38C)].f2 == 1) {
        func_8002CC44(2, 0, 0);
        func_8002D6E0(*(int *)(*(char **)((char *)D_80112DC4 + 0x20) + 0x18));
    }
    if (D_80112AAC[*(short *)(D_800BCE60 + 0x38C)].f2 == 0) {
        func_8002CC44(2, 0, 0);
    }
    func_800ECEC8(*(int *)(*(char **)((char *)D_80112DC4 + 0x20) + 0xC));
    *(char **)(D_80112DAC + 0x9C8) = *(char **)((char *)D_80112DC4 + 0x1C0);
    if (**(short **)(D_80112DAC + 0x9C8) == -1) {
        do {
            q = *(char **)(D_80112DAC + 0x9C8);
            D_80112B9C[*(unsigned char *)(q + 2)](*(short *)q);
            p = *(char **)(D_80112DAC + 0x9C8);
            *(char **)(D_80112DAC + 0x9C8) = p + 0x10;
        } while (*(short *)(p + 0x10) == -1);
    }
    D_80112DAC[0x9CE] = 0;
    func_80102564();
    ((Unk80112DC4_84 *)D_80112DC4)->f86 += 1;
    D_80112DAC[0x9D4] = 0;
    D_80112DAC[0x9D5] = 0;
    D_80112DAC[0x9D6] = 0;
    func_800DEE08(2, 0, 0, 0);
    func_800DEE08(3, 0, 0, 0);
    func_800DEE08(4, 0, 0, 0);
    selectOverlayFont(7);
    setOverlayTextBlend(-1);
    func_800F34C8(1, 1, 1);
    func_800F34B0(1);
    return func_800F3218(0x100);
}
