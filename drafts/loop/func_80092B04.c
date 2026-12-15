/* z-ai/glm-5.3-flash, round 3 of 6: 23 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern u8 D_800BCF90[];

int func_80092B04(void)
{
    u32 *p;
    int i;
    int bit;
    int addr;

    p = (u32 *)(D_800BCF90 + 0x600);
    addr = 0x60C;
    for (i = 0; i < 3; i++, addr += 0x380) {
        if (p[i] != -1) {
            bit = 1;
            while (p[i] & bit) {
                bit <<= 1;
                addr += 0x1C;
            }
            p[i] |= bit;
            *(u32 *)((char *)p + 0xA8C + i * 4) |= bit;
            return addr;
        }
    }
    return 0;
}
