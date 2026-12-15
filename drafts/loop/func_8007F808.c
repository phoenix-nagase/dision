/* z-ai/glm-5.3-flash, round 1 of 4: 47 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern void func_8007F298(void);
extern void func_8007EC54(int);
extern void func_8002759C(int, void *, int);
extern void func_8006C530(void);
extern void func_80037E50(void);
extern char D_800BD0B8[];
extern int D_800BCE5C[];
extern int *D_800BCE54;

void func_8007F808(void) {
    int i;

    func_8002C71C(0);
    func_8007F298();
    func_8007EC54(1);
    *(int *)D_800BCE60 &= 0xEFFFFFFF;
    for (i = 0; i < 0x40; i++) {
        func_8002759C(D_800BCE5C[i], D_800BD0B8 + 0x1850 + i * 0x20, 8);
    }
    func_8006C530();
    if (*(unsigned char *)((char *)D_800BCE60 + 0x3A5) != 0) {
        *D_800BCE54 |= 0x10000000;
    } else {
        func_80037E50();
    }
}
