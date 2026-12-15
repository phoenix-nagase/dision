/* z-ai/glm-5.3-flash, round 6 of 7: size differs: retail 164, built 168 (38 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

Unk800BCE60 *D_800BCE60;
int D_800BCF5C;
int D_800BCF58;
int *D_800BCE5C;
int *D_800BCE54;

void func_80038C78(void) {
    int i;
    int off;
    int t;

    *(int *)D_800BCE60 |= 0x10000000;
    func_8006C530(D_800BCE60);
    t = func_80027478(0);
    D_800BCF5C = t;
    t = func_80027410(0x98C);
    D_800BCF58 = t;
    func_8002759C(t, D_800BCE54[10], 0x63);
    i = 0;
    off = 0x18C;
    do {
        func_8002759C(D_800BCF58 + off, D_800BCE5C[i], 8);
        i++;
        off += 0x20;
    } while (i < 0x40);
}
