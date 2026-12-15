/* claude-sonnet-5-5, round 1 of 4: size differs: retail 64, built 60 (1 word(s) differ word by word) (retail has 4 byte(s) of padding a */
#include "common.h"

unsigned short GetTPage(int tp, int abr, int x, int y)
{
    return (((tp) & 0x3) << 7) | (((abr) & 0x3) << 5) | (((y) & 0x100) >> 4) | (((x) & 0x3ff) >> 6) | (((y) & 0x200) << 2);
}
