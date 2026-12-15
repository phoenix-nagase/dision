/* claude-sonnet-5-5, round 2 of 5: 9 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
} Loc54;
typedef struct {
    char pad0[0x70];
    s32 f70;
    s32 f74;
} Loc50;
extern Loc50 *D_800BCE50;
extern s32 func_80032080(s32 a, s32 b);
extern void func_800371C4(void);

typedef struct {
    s32 f0;
    char pad4[0x3A1];
    u8 f3A5;
    char pad3A6[0x5B1];
    u8 f957;
} Loc60;

int func_80033DC0(void)
{
    if (((Loc60 *)D_800BCE60)->f3A5 == 0) {
        func_800371C4();
    }
    if ((~((Loc60 *)D_800BCE60)->f0) & 0x20000000) {
        ((Loc54 *)D_800BCE54)->fC = ((Loc54 *)D_800BCE54)->fC + 1;
    }
    if (((Loc54 *)D_800BCE54)->f0 & 0x40000000) {
        ((Loc54 *)D_800BCE54)->f0 = ((Loc54 *)D_800BCE54)->f0 & 0xBFFFFFFF;
        func_80032F18(0x10000000, 0);
    } else if (((Loc54 *)D_800BCE54)->f0 < 0) {
        ((Loc60 *)D_800BCE60)->f957 = 1;
        ((Loc54 *)D_800BCE54)->f0 = ((Loc54 *)D_800BCE54)->f0 & 0x7FFFFFFF;
        func_80032F18(0x800000, 0);
    }
    {
        Loc54 *q = (Loc54 *)D_800BCE54;
        if (q->f0 & 0x20000000) {
            s32 a = q->f4;
            s32 b = q->f8;
            q->f0 = q->f0 & 0xDFFFFFFF;
            q->f4 = D_800BCE50->f70;
            q->fC = 0;
            q->f8 = D_800BCE50->f74;
            return func_80032080(a, b);
        }
    }
    return 0;
}
