/* claude-sonnet-5-5, round 2 of 5: 2 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern void func_800729DC(void);
extern void func_80045898(void);
extern void func_800517F4(void);
extern void func_8004658C(void);
extern void func_8006C5B4(void);
extern void func_8007E890(void);
extern void func_8007F0F8(void);
extern void func_8003A23C(s32 *);

typedef struct {
    char pad0[8];
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
} Unk800BD098_t;

extern Unk800BD098_t *D_800BD098;

void func_80032F3C(void)
{
    s32 buf[6];
    Unk800BCE54_28 *p;

    if ((~*(s32 *)D_800BCE60 & 0x20000000) == 0)
        return;
    p = D_800BCE54->f28;
    func_800729DC();
    func_80045898();
    func_80038A3C();
    func_800517F4();
    func_8004658C();
    func_8006C5B4();
    func_8007DAC8();
    func_800850D8();
    buf[0] = D_800BD098->f1C;
    buf[1] = D_800BD098->f8;
    buf[2] = D_800BD098->fC;
    buf[3] = D_800BD098->f10;
    func_8003A23C(buf);
    if (buf[5] != D_800BD098->f18) {
        if (D_800BCE54->f0 & 2)
            func_8007E890();
    }
    p->fBC = buf[4];
    D_800BD098->f18 = buf[5];
    if (D_800BCE54->f0 & 2)
        func_8007F0F8();
}
