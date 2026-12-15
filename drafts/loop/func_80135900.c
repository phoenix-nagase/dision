/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: 2 word(s) differ */
#include "common.h"

extern void func_80135EE8();
extern void func_80135F08();
extern void func_80135F28();
extern void func_80135F48();

void func_80135900(u8 *p)
{
    switch (p[0x46]) {
    case 2:
        func_80135EE8(p, p[0x47]);
        break;
    case 3:
        func_80135F08(p, p[0x47]);
        break;
    case 4:
        if (p[0x48] == 0)
            func_80135F28(p, p[0x47]);
        else
            func_80135F48(p);
        break;
    }
}
