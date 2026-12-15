/* deepseek/deepseek-v4.1-flash-1214, round 2 of 5: 3 word(s) differ */
#include "common.h"

int func_8009E8B8(unsigned char *p)
{
    if (*(unsigned short *)(p + 0xE6) != 0 && *(unsigned char *)(p + 0x46) == 0xFF)
        return 0;
    return 1;
}
