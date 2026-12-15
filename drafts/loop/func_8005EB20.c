/* z-ai/glm-5.3-flash, round 3 of 6: size differs: retail 152, built 252 (63 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

void func_8005EB20(short *dst, short *src, int count, unsigned char *p, long val)
{
    int i;
    int v;
    int r;

    CTC2(p[0] << 4, 21);
    CTC2(p[1] << 4, 22);
    CTC2(p[2] << 4, 23);
    MTC2(val, 8);

    for (i = 0; i < count; i++)
    {
        v = *src++;
        if (v != 0)
        {
            MTC2(v, 28);
            INTPL();
            r = MFC2(29);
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
