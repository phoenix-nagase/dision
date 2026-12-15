/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 164, built 124 (41 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

/* The cfc2/save block is handwritten; it is assumed the project headers
   provide the macro used to store the GTE control registers here. */
extern void func_8009236C(int, int, int);

void func_80092850(short *arg)
{
    short bits;
    char *p;

    bits = *arg;
    if (bits != 0) {
        volatile int *regs = (volatile int *)0x1F800118;

        gte_save_ctrl(regs); /* cfc2 $0..$4 -> 0x1F800118..0x1F800128 */

        p = (char *)(arg + 1);
        for (;;) {
            if (bits & 1) {
                func_8009236C(0x1F800000, 0x1F80001C, (int)p);
            }
            bits = bits >> 1;
            if (bits == 0) {
                break;
            }
            p += 0x1C;
        }
    }
}
