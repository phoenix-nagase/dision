/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: 4 word(s) differ */
#include "common.h"

extern short _SsVabOpenHeadWithMode(u8 *addr, short id, void (*callback)(), int mode);
extern void func_8013134C();

short SsVabOpenHead(u8 *addr, short id)
{
    return _SsVabOpenHeadWithMode(addr, id, func_8013134C, 0);
}
