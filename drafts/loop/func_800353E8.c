/* z-ai/glm-5.3-flash, round 6 of 7: 26 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern int *D_800BCE54;
extern char D_800104AC[];
extern char D_800235F4[];
extern void func_8003563C(char *, int, int, int);

void func_800353E8(void) {
    int x;
    int y;

    x = *(short *)(D_800104AC + ((*D_800BCE54 << 9) & 0x7E00));
    if (x < 0) x = -x;
    y = (x / 64) << 8;
    func_8003563C(D_800235F4, y, 0x28, 0xD4);
}
