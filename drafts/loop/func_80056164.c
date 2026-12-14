/* z-ai/glm-5.3-flash, round 2 of 5: 6 word(s) differ */
#include "common.h"
#include "ace3/structs.h"

u32 func_80056164(u8 *p)
{
    u32 a = *p++;
    u32 b = *p++;
    u32 c = *p++;
    return a | (b << 8) | (c << 16) | (*p << 24);
}
