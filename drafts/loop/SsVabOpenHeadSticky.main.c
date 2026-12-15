/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: 6 word(s) differ */
#include "common.h"

extern int _SsVabOpenHeadWithMode();
extern int func_80131420();

short SsVabOpenHeadSticky(int a0, short a1, int a2)
{
    return _SsVabOpenHeadWithMode(a0, a1, func_80131420, a2);
}
