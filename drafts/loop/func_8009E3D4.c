/* claude-opus-5-5, round 1 of 2: 11 word(s) differ */
#include "common.h"

typedef struct {
    char pad[0xF0];
} PadPortEntry;

extern PadPortEntry D_800C7CB8[];

int func_8009E3D4(PadPortEntry *p) {
    int i;
    for (i = 0; i < 2; i++) {
        if (p == &D_800C7CB8[i]) {
            return (i + 1) * 16;
        }
    }
    return 0xFF;
}
