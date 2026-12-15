/* claude-sonnet-5-5, round 1 of 4: size differs: retail 748, built 920 (223 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern Unk800BCE54 *D_800BCE54;
extern char *D_800BCE60;
extern s16 D_800BCF8A;
extern s32 D_800BCF8C;
extern s32 D_800BCF64;
extern u16 D_800BCF74;
extern s32 D_800BCF6C;
extern s32 D_800BCF78;
extern u_int *D_800BCF80;
extern Unk8002B9EC *D_800BCF84;
extern s16 D_800BCF88;
extern s32 *D_800BCF60;
extern s32 D_800BCF68;
extern void func_80039430(void);
extern void func_800399D4(void);
extern void func_800395D4(void);
extern s32 func_8002BCA4(void);
extern void func_80093FC0(s32);
extern void func_80094380(s32);
extern void func_80038E48(void);
extern void func_80038E58(void);
extern s32 func_80092AB8(void);
extern void func_800393B8(s32 *);
extern void func_80030528(s32 *);

void func_800396E8(void)
{
    s32 v;
    s32 s;
    s32 r;

    v = D_800BCE54->f4;
    if (v == 0x10) {
        func_80039430();
        func_800399D4();
        D_800BCF8A = 0;
        D_800BCF8C = 0;
        return;
    }
    if (v == 0x40) {
        func_800399D4();
        func_800395D4();
        D_800BCF64 = 0;
        return;
    }
    if (D_800BCF74 < 0x17) {
        func_8002CC44(0xFF, 0, 0);
    }
    func_800399D4();
    r = func_8002BCA4();
    if (D_800BCF6C != 0) {
        if (r < 2 && D_800BCF78 != 1) {
            D_800BCF6C = 0;
            return;
        }
        if (D_800BCF8A == 0) {
            if (func_8002B9EC(&D_800BCF80, &D_800BCF84)) {
                D_800BCF6C = 0;
                if (D_800BCF78 == 0)
                    return;
                goto L;
            }
            D_800BCF88 = D_800BCF84->f2;
        }
        D_800BCF60 = (s32 *)((char *)D_800BCF80 + D_800BCF8A * 0x1E4);
        D_800BCF74 = D_800BCF84->f6 - D_800BCF8A;
        s = *(s32 *)(D_800BCE60 + 0x1038);
        if (s == 0x26) {
            func_80093FC0(D_800BCF68 - D_800BCF74 + 2);
        } else if (s == 0x48) {
            func_80094380(D_800BCF68 - D_800BCF74 + 2);
        } else {
            return;
        }
        func_80038E48();
        func_80038E58();
        s = *D_800BCF60;
        func_80092AB8();
        func_800393B8(D_800BCF60 + 1);
        func_800850D8();
        v = *(s32 *)(D_800BCE60 + 0x1038);
        if (v != 0x4B && v != 0x25) {
            func_80030528((s32 *)((char *)D_800BCF60 + (((u32)s >> 2) << 2)));
        }
        D_800BCF8A = D_800BCF8A + 1;
        if (D_800BCF8A >= D_800BCF88) {
            func_8002BBE0(D_800BCF84);
            D_800BCF8A = 0;
        }
        return;
    }
    if (r < 4 && D_800BCF78 == 1) {
    } else {
        D_800BCF8C = D_800BCF8C + 1;
        if (D_800BCF8C < 0x96)
            return;
        goto L;
    }
    v = D_800BCF64;
    D_800BCF6C = 1;
    D_800BCF8A = 0;
    D_800BCF8C = 0;
    if (v == 0)
        D_800BCF64 = 1;
    return;
L:
    D_800BCF64 = 5;
    func_80032F18(0x40, D_800BCE54->f8);
}
