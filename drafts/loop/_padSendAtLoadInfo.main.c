/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: 2 word(s) differ */
#include "common.h"

extern void func_80135ED4();
extern void func_80135EE8();
extern void func_80135F28();

void _padSendAtLoadInfo(unsigned char *p)
{
    switch (p[0x46]) {
    case 2:
        func_80135ED4(p);
        break;
    case 3:
        func_80135EE8(p, p[0xE4]);
        break;
    case 4:
        func_80135F28(p, p[0x47]);
        break;
    }
}
