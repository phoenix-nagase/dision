/* claude-sonnet-5-5, round 4 of 7: 9 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

void func_8005EB20(short *dst, unsigned short *src, int count, unsigned char *p, long val)
{
    int i;
    unsigned int v;
    unsigned int r;
    unsigned int a = p[0];
    unsigned int b = p[1];
    unsigned int c = p[2];
    long w = val;

    a <<= 4;
    b <<= 4;
    c <<= 4;
    gte_ctc2(a, 21);
    gte_ctc2(b, 22);
    gte_ctc2(c, 23);
    gte_mtc2(w, 8);

    for (i = 0; i < count; i++)
    {
        v = *src++;
        if (v != 0)
        {
            gte_mtc2(v, 28);
            gte_nop();
            gte_intpl();
            gte_mfc2(r, 29);
            if (v & 0x8000)
            {
                r |= 0x8000;
            }
        }
        else
        {
            r = 0;
        }
        *dst++ = r;
    }
}
