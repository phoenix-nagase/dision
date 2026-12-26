#include "common.h"
#include "psyq/inline_c.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

/* The load display uses the previous presentation's VSync sample. */
u_long *drawStageLoadDotField(u_long *ot, u_long *cursor)
{
    SVECTOR rotation;
    MATRIX matrix;
    u32 tick;
    s16 angle;
    s32 distance;

    tick = gameDisplayState->vsyncTick;
    angle = angleSinTable[(tick << 1) & 0x3FFF];
    rotation.vx = angle;
    rotation.vy = angle;
    rotation.vz = angle;
    buildYxzRotationQ12(&rotation, &matrix);
    gte_SetRotMatrix(&matrix);

    rotation.vx = angleSinTable[(tick << 3) & 0x3FFF] >> 1;
    rotation.vy = angle >> 1;
    rotation.vz = angleSinTable[(tick << 4) & 0x3FFF] >> 1;
    gte_ctc2(rotation.vx, 5);
    gte_ctc2(rotation.vy, 6);
    gte_ctc2(rotation.vz, 7);
    distance = (rcos(tick << 4) >> 6) + 300;
    gte_ctc2(distance, 26);
    SetGeomOffset(160, 120);
    return drawProjectedDotField(ot, cursor);
}
