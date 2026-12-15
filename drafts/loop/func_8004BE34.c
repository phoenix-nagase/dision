/* z-ai/glm-5.3-flash, round 7 of 7: 11 word(s) differ */
#include "common.h"
#include "ace3/variables.h"

/* These small globals must be seen as defined (common) small data so the
   compiler reaches them with %gp_rel; extern-only declarations get lui/lw. */
unsigned char D_800BCEF1;
u8 *D_800BCF0C;
u32 *D_800BCF18;
extern u32 D_800C6FD0[];

void func_8004BE34(void)
{
    unsigned char n;
    u8 *p;
    u32 *q;
    int i;

    n = D_800BCEF1;
    if (n != 0) {
        p = D_800BCF0C;
        q = D_800BCF18;
        i = 0;
        do {
            if (*q & 1) {
                D_800C6FD0[p[2]] |= 0x200000;
                D_800C6FD0[p[3]] |= 0x400000;
            }
            p += 0x14;
            i++;
            q++;
        } while (i < n);
    }
}
