/* z-ai/glm-5.3-flash, round 5 of 7: 29 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

typedef struct { unsigned char pad[4]; unsigned char b4; unsigned char b5; } Bcb800BCBE0;
extern volatile Bcb800BCBE0 *D_800BCBE0;
extern Unk800BCE60 *D_800BCE60;
extern void func_800369C8(void);
extern int func_80036440(int, int);

void func_80037070(void)
{
    int c;

    D_800BCBE0->b5 = 0;
    c = D_800BCBE0->b4;
    switch (c) {
    case 0:
    case 1:
        func_800369C8();
        break;
    case 2:
        *(int *)((char *)D_800BCE60 + 0x14) =
            func_80036440(*(int *)((char *)D_800BCE60 + 0xC),
                          *(int *)((char *)D_800BCE60 + 0x14));
        break;
    }
}
