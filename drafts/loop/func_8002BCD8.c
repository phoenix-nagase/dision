/* z-ai/glm-5.3-flash, round 3 of 6: size differs: retail 80, built 84 (16 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern int *D_800BCBBC;

void func_8002BCD8(void) {
    int *v;
    func_8002B034((int)((char *)D_800BCE60 + 0x20));
    v = D_800BCBBC;
    v[0x59] = 0xFF;
    v[0] = 0;
    v[1] = 0;
    v[0x52] = 0;
    v[0x58] = 0;
    v[0x5A] = 1;
    v[0x5B] = 0;
    v[0x5E] = 0;
}
