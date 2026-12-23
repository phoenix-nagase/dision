#include "common.h"
#include "psyq/libgte.h"
#include "psyq/inline_c.h"

/* Background colour components have four fractional bits. */
void SetBackColor(int r, int g, int b)
{
    unsigned red = (unsigned)r << 4;
    unsigned green = (unsigned)g << 4;
    unsigned blue = (unsigned)b << 4;

    gte_ctc2(red, 13);
    gte_ctc2(green, 14);
    gte_ctc2(blue, 15);
}
