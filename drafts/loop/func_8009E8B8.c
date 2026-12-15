/* claude-sonnet-5-5, round 2 of 2: size differs: retail 56, built 48 (8 word(s) differ word by word) (retail has 12 byte(s) of padding  */
#include "common.h"

int func_8009E8B8(char *p) {
    if (*(unsigned short *)(p + 0xE6) == 0 || *(unsigned char *)(p + 0x46) != 0xFF) return 1;
    return 0;
}
