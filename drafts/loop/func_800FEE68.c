/* z-ai/glm-5.3-flash, round 6 of 7: 4 word(s) differ */
#include "common.h"

extern short D_80112330[];
extern char *D_800BCE60;

void func_800FEE68(int a0)
{
    int i;
    int j;
    int k;

    for (i = 0; i < 0x3E; i++)
    {
        k = i * 8;
        for (j = 0; j < 8; j++)
        {
            if (D_80112330[k] == a0)
            {
                char *q = D_800BCE60 + i;
                if (q[0xD48] == 0)
                {
                    q[0xD48] = 1;
                }
            }
            k++;
        }
    }
}
