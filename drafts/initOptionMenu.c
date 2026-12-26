/* Settings step 0 at 800DBAEC. The final selection store still differs. */
#include "types.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"

#define OVL2_DC0 ((MenuGridPrefix *)menuGridState)

int initOptionMenu(unsigned char *p)
{
    int flags;
    int t;

    if (((GameDisplayState *)gameDisplayState)->f39C == 1) {
        p[0] = 0;
    } else {
        p[0] = 1;
    }
    flags = ((GameDisplayState *)gameDisplayState)->input.flags;
    if (flags & 1) {
        if (flags & 2) {
            p[1] = 0;
        } else {
            p[1] = 1;
        }
    } else {
        p[1] = 2;
    }

    /* Other stored values leave the previous choice in place. */
    t = ((GameDisplayState *)gameDisplayState)->f95A;
    if (t == 0) {
        p[2] = 0;
    } else if (t == 1) {
        p[2] = t;
    }
    p[3] = 0;
    resetDrawSlotOffset(2, 0x10);
    setActiveDrawSlotMask(2, 0x10000);

    t = p[3];
    if (t == 0) {
        OVL2_DC0->selection->view.options.highlight = p[0];
    } else if (t == 1) {
        OVL2_DC0->selection->view.options.highlight = p[1] + 2;
    } else if (t == 2) {
        OVL2_DC0->selection->view.options.highlight = p[2] + 5;
    }
    OVL2_DC0->selection->view.options.direction = 0;
    OVL2_DC0->selection->view.options.inputPanel = p[0];
    OVL2_DC0->selection->view.options.padEffect = p[1];
    OVL2_DC0->selection->view.options.radarMap = p[2];
    t = p[3];
    OVL2_DC0->selection->view.options.row = t;
    return 1;
}
