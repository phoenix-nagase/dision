/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 188, built 192 (43 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern int D_800BD01C;
extern Unk800BCE60 *D_800BCE60;
extern void *D_800BCE54;
extern void *D_800BCEB4;
extern unsigned char D_800BCE8E[];

int func_80056634(void) {
    int a1;

    if (D_800BD01C == 2) {
        if (*(unsigned char *)((char *)D_800BCE60 + 0x39C) == 1) {
            a1 = 0x10C;
        } else {
            a1 = 0x52;
        }
        func_80041920(D_800BCE8E[0], a1, 0x1E);
        return 1;
    }
    if (D_800BD01C == 1) {
        func_8002CC44(0xFF, 0, 0);
        D_800BD01C = 0;
        if (*(int *)((char *)D_800BCE54 + 4) == 4) {
            func_8005697C(*(unsigned char *)((char *)D_800BCEB4 + 0x2C));
        }
        func_8004197C(1);
    }
    return 0;
}
