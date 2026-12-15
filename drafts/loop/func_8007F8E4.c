/* z-ai/glm-5.3-flash, round 1 of 4: 51 word(s) differ (1 of them relocations to the wrong address) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern char *D_800BCE54;
extern void func_8007F448(void);
extern void func_8007F808(void);
extern s32 func_8007F5B4(void);
extern void func_80079680(void);
extern void func_8007F298(void);
extern void func_8007EC54(s32 arg0);

void func_8007F8E4(void)
{
    s32 r;

    if (*(s32 *)((char *)D_800BCE54 + 4) == 0x80) {
        func_8007F448();
        return;
    }
    if (*(s32 *)((char *)D_800BCE54 + 4) == 0x200) {
        func_8007F808();
        return;
    }
    r = func_8007F5B4();
    if (*(u8 *)((char *)D_800BCE60 + 0x3A5) == 0) {
        if (!(*(u32 *)((char *)D_800BCE60 + 0x12C) & 0x40)) {
            if (r == 1) {
                func_80079680();
                func_8007F298();
                func_8007EC54(0);
            }
            return;
        }
    } else {
        if ((*(u32 *)((char *)D_800BCE60 + 0x12C) & 0x10) || r == 1) {
            func_80032F18(0x200, *(s32 *)((char *)D_800BCE54 + 8));
        }
        return;
    }
    func_80032F18(0x200, *(s32 *)((char *)D_800BCE54 + 8));
}
