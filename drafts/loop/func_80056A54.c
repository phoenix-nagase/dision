/* z-ai/glm-5.3-flash, round 3 of 6: 1 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern void *D_800B29F4[];
extern int func_80056A44();

int func_80056A54(int a0, int a1)
{
    void *p;

    func_8002C71C(0);
    if (a1 != 0xFF) {
        p = D_800B29F4[a0];
        func_8002C8D8(p + a1 * 12, 1, (int)func_80056A44);
    }
    return a1;
}
