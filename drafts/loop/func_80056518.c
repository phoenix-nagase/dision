/* z-ai/glm-5.3-flash, round 5 of 7: size differs: retail 208, built 224 (53 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern int D_800BD028;
extern unsigned char *D_800BD030;
extern unsigned char * volatile D_800BD020; /* reloaded every use */
extern void func_8004167C(void);
extern void func_8005671C(int);
extern void func_8004197C(int);

void func_80056518(void)
{
    int pad[1];

    if (D_800BD028 == 1) {
        func_8002C71C(0);
    } else if (D_800BD028 == 2) {
        D_800BD028 = 0;
        func_8004167C();
    } else if (D_800BD028 == 3) {
        unsigned char *p = D_800BD030;
        unsigned char c = p[7];
        if (c != 0xFF) {
            func_8002DDA8(c);
        }
        func_8005671C(0);
    }

    func_8004197C(0);

    {
        int i;
        *(int *)D_800BD020 = 0xFF;
        for (i = 0; i < 4; i++) {
            unsigned char *base = D_800BD020;
            base[i + 0x14] = 0xFF;
            *(short *)(base + i * 2 + 0xC) = 0;
            *(short *)(base + i * 2 + 4) = 0;
        }
    }
}
