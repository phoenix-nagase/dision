/* claude-sonnet-5-5, round 2 of 2: 13 word(s) differ */
#include "common.h"

extern char D_800C7CB8[];

int func_8009E3D4(char *p) {
    int i;
    int off = 0x10;
    char *q = D_800C7CB8;
    for (i = 0; i < 2; i++) {
        if (p == q) return off;
        off += 0x10;
        q += 0xF0;
    }
    return 0xFF;
}
