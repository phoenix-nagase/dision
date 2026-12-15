/* claude-sonnet-5-5, round 1 of 2: 2 word(s) differ */
#include "common.h"

extern int func_8009DD58();
extern int func_8009DD78();
extern int func_8009DD98();
extern int func_8009DDB8();

void func_8009D5EC(unsigned char *p)
{
    switch (p[0x46]) {
    case 2:
        func_8009DD58(p, p[0x47]);
        break;
    case 3:
        func_8009DD78(p, p[0x47]);
        break;
    case 4:
        if (p[0x48] == 0) {
            func_8009DD98(p, p[0x47]);
        } else {
            func_8009DDB8(p);
        }
        break;
    }
}
