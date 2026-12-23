#include "common.h"
#include "psyq/libgte.h"
#include "psyq/inline_c.h"

/* Convert pixel coordinates to 16.16 screen offsets. */
void SetGeomOffset(int x, int y)
{
    unsigned ofx = (unsigned)x << 16;
    unsigned ofy = (unsigned)y << 16;

    gte_ctc2(ofx, 24);
    gte_ctc2(ofy, 25);
}
