/* deepseek/deepseek-v4.1-flash-1214, round 5 of 7: 16 word(s) differ */
#include "common.h"

struct rcnt_8012 {
    char pad0[4];
    short field4;
    char pad6[2];
    short field8;
    char pad10[6];
};

extern struct rcnt_8012 *D_8019471C;

int SetRCnt(int spec, int target, int mode)
{
    int s;
    int flags;
    int c;
    int ret;
    struct rcnt_8012 *p;

    s = spec & 0xFFFF;
    flags = 0x48;

    if (s >= 3) {
        ret = 0;
    } else {
        p = &D_8019471C[s];
        c = (unsigned)s < 2;
        p->field4 = 0;
        p->field8 = target;

        if (c) {
            if (mode & 0x10)
                flags = 0x49;
            if (!(mode & 1))
                flags |= 0x100;
        } else if (s == 2) {
            if (!(mode & 1))
                flags = 0x248;
        }

        if (mode & 0x1000)
            flags |= 0x10;

        D_8019471C[s].field4 = flags;
        ret = 1;
    }

    return ret;
}
