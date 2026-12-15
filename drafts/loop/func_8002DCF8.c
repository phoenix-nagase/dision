/* z-ai/glm-5.3-flash, round 4 of 7: 1 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

int func_8002DCF8(int c) {
    int i;
    for (i = 12; i < 0x18; i++) {
        if (D_800C5830[i].b == c) {
            return i;
        }
    }
    return 0xFF;
}
