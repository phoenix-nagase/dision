#include "common.h"
#include "ovl2/variables.h"
#include "ovl2/international_menu.h"
#include "ovl2/international_controls.h"

#define PAGE menuControls
#define DISPLAY ((GameDisplayState *)gameDisplayState)

extern u8 menuControlActions[21], menuControlBindings[21];
extern short menuControlMasks[15];
extern MenuControlIcon *menuControlIcons;
extern u_long *getMenuDrawTable(void);

int drawMenuControlIcon(int packet, int index, int icon, int blend)
{
    MenuControlCell *cell = &PAGE->layouts[PAGE->profile][index];
    MenuControlIcon *image = &menuControlIcons[icon];
    int abr = blend * 2;
    u_long *ot = getMenuDrawTable();
    SPRT *sprite = (SPRT *)packet;
    DR_MODE *mode;

    ot += 2;
    packet += sizeof(SPRT);
    setSprt(sprite);
    setSemiTrans(sprite, blend);
    sprite->x0 = cell->x;
    sprite->y0 = cell->y;
    sprite->w = image->w * 4;
    sprite->h = image->h;
    sprite->u0 = image->u % 64 * 4;
    sprite->v0 = image->v % 256;
    sprite->r0 = 128;
    sprite->g0 = 128;
    sprite->b0 = 128;
    sprite->clut = getClut(image->cx, image->cy);
    addPrim(ot, sprite);
    mode = (DR_MODE *)packet;
    packet += sizeof(DR_MODE);
    SetDrawMode(mode, 0, 0, getTPage(0, abr, image->u, image->v), 0);
    addPrim(ot, mode);
    return packet;
}

void resetMenuControlProfile0(void)
{
    u8 *row = PAGE->buttons;

    row[0] = 4;
    row[1] = 7;
    row[2] = 8;
    row[3] = 11;
    row[4] = 10;
    row[5] = 9;
    row[6] = 20;
    row[7] = 5;
    row[8] = 6;
    row[9] = 14;
    row[11] = 12;
    row[10] = 16;
    row[12] = 13;
    row[13] = 18;
    row[14] = 19;
    row = PAGE->axes;
    row[0] = 0;
    row[1] = 2;
    row[2] = 8;
    row[3] = 10;
    row = PAGE->reversed;
    row[0] = 1;
    row[1] = 0;
    row[2] = 0;
    row[3] = 0;
    PAGE->options |= 6;
}

void resetMenuControlProfile1(void)
{
    u8 *row = PAGE->buttons;

    row[0] = 20;
    row[1] = 14;
    row[2] = 1;
    row[3] = 5;
    row[4] = 4;
    row[5] = 0;
    row[6] = 20;
    row[7] = 20;
    row[8] = 13;
    row[9] = 16;
    row[11] = 12;
    row[10] = 7;
    row[12] = 6;
    row[13] = 20;
    row[14] = 20;
    row = PAGE->axes;
    row[0] = 12;
    row[1] = 12;
    row[2] = 12;
    row[3] = 2;
    row = PAGE->reversed;
    row[0] = 0;
    row[1] = 0;
    row[2] = 0;
    row[3] = 0;
    PAGE->options |= 6;
}

void resetMenuControlProfile2(void)
{
    u8 *row = PAGE->buttons;

    row[0] = 4;
    row[1] = 7;
    row[2] = 1;
    row[3] = 3;
    row[4] = 2;
    row[5] = 0;
    row[6] = 20;
    row[7] = 5;
    row[8] = 6;
    row[9] = 14;
    row[11] = 12;
    row[10] = 16;
    row[12] = 13;
    row[13] = 20;
    row[14] = 19;
    PAGE->options |= 6;
}

void resetMenuControlProfile3(void)
{
    u8 *row = PAGE->buttons;

    row[0] = 20;
    row[1] = 20;
    row[2] = 8;
    row[3] = 11;
    row[4] = 10;
    row[5] = 9;
    row[6] = 20;
    row[7] = 20;
    row[8] = 20;
    row[9] = 16;
    row[11] = 14;
    row[10] = 13;
    row[12] = 12;
    row[13] = 20;
    row[14] = 19;
    row = PAGE->axes;
    row[0] = 6;
    row[1] = 4;
    row[2] = 0;
    row[3] = 2;
    row = PAGE->reversed;
    row[0] = 0;
    row[1] = 0;
    row[2] = 1;
    row[3] = 0;
    PAGE->options |= 6;
}

int menuDeviceProfile(int mask)
{
    if (mask & 1)
        return 0;
    if (mask & 2)
        return 1;
    if (mask & 4)
        return 2;
    if (mask & 8)
        return 3;
    if (mask & 16)
        return 4;
    if (mask & 32)
        return 5;
    return -1;
}

/* PROTO: The caller ignores the result. Keeping v0 live through the exit
 * preserves two empty branch delay slots in both PSX builds. */
int readMenuBindings(void)
{
    int device = menuDeviceProfile(DISPLAY->input.deviceKind);
    u8 *row = PAGE->buttons;
    int i, j, flags;
    u8 *reversed;
    PadOptions *opts;

    for (i = 0; i < 15; i++)
        row[i] = 20;
    for (i = 11; i < 31; i++) {
        for (j = 0; j < 15; j++) {
            if (menuControlMasks[j] & DISPLAY->profiles[device].buttons[i])
                row[j] = menuControlActions[i - 11];
        }
    }
    opts = &DISPLAY->profiles[device].options;
    row = PAGE->axes;
    reversed = PAGE->reversed;
    for (i = 0; i < 4; i++)
        row[i] = 12;
    for (i = 0; i < 6; i++) {
        for (j = 0; j < 4; j++) {
            if (menuControlAxes[j] == opts->axis[i]) {
                row[j] = i * 2;
                switch (i * 2) {
                case 0:
                    if (opts->flags & 4)
                        reversed[j] = 0;
                    else
                        reversed[j] = 1;
                    break;
                case 6:
                    if (opts->flags & 8)
                        reversed[j] = 0;
                    else
                        reversed[j] = 1;
                    break;
                case 8:
                    if (opts->flags & 16)
                        reversed[j] = 1;
                    else
                        reversed[j] = 0;
                    break;
                }
            }
        }
    }
    if (opts->flags & 2)
        PAGE->mode = 0;
    else if (opts->flags & 1)
        PAGE->mode = 2;
    else
        PAGE->mode = 1;
    if (DISPLAY->input.flags & 4)
        PAGE->options |= 1;
    if (device >= 0) {
        opts = &DISPLAY->profiles[device].options;
        if (DISPLAY->input.deviceKind == 4)
            PAGE->sensitivity = opts->values[0].sensitivity / 38U - 1;
        else
            PAGE->sensitivity = opts->values[0].sensitivity / 16U - 1;
        flags = DISPLAY->profiles[device].flags;
        if (flags & 8)
            PAGE->options |= 2;
        if (flags & 16)
            PAGE->options |= 4;
    }
}

void storeMenuBindings(int device)
{
    u8 *row = PAGE->buttons;
    int i;
    u8 *reversed;
    PadOptions *opts, *axis;

    for (i = 11; i < 32; i++)
        DISPLAY->profiles[device].buttons[i] = 0;
    for (i = 0; i < 15; i++) {
        if (menuControlBindings[row[i]] != 31)
            DISPLAY->profiles[device].buttons[menuControlBindings[row[i]]] = menuControlMasks[i];
    }
    opts = &DISPLAY->profiles[device].options;
    row = PAGE->axes;
    reversed = PAGE->reversed;
    for (i = 0; i < 6; i++)
        opts->axis[i] = 255;
    for (i = 0; i < 4; i++) {
        int axisIndex = row[i] / 2;
        if (axisIndex < 6) {
            opts->axis[axisIndex] = menuControlAxes[i];
            switch (row[i]) {
            case 0:
                if (!reversed[i])
                    opts->flags |= 4;
                else
                    opts->flags &= ~4;
                break;
            case 6:
                if (!reversed[i])
                    opts->flags |= 8;
                else
                    opts->flags &= ~8;
                break;
            case 8:
                if (reversed[i] == 1)
                    opts->flags |= 16;
                else
                    opts->flags &= ~16;
                break;
            }
        }
    }
    opts->flags &= ~3;
    switch (PAGE->mode) {
    case 0:
        opts->flags |= 2;
        break;
    case 1:
        break;
    case 2:
        opts->flags |= 1;
        break;
    }
    DISPLAY->input.flags &= ~4;
    if (PAGE->options & 1)
        DISPLAY->input.flags |= 4;
    if (device >= 0) {
        int *flags = &DISPLAY->profiles[device].flags;

        if (PAGE->options & 2)
            *flags |= 8;
        else
            *flags &= ~8;
        if (PAGE->options & 4)
            *flags |= 16;
        else
            *flags &= ~16;
        opts = &DISPLAY->profiles[device].options;
        switch (PAGE->sensitivity) {
        case 0:
            if (device == 2) {
                for (i = 0; i < 4; i++)
                    opts->values[i].sensitivity = 38;
            } else {
                for (i = 0; i < 4; i++)
                    opts->values[i].sensitivity = 16;
            }
            break;
        case 1:
            if (device == 2) {
                for (i = 0; i < 4; i++)
                    opts->values[i].sensitivity = 76;
            } else {
                for (i = 0; i < 4; i++)
                    opts->values[i].sensitivity = 32;
            }
            break;
        case 2:
            if (device == 2) {
                for (i = 0; i < 4; i++)
                    opts->values[i].sensitivity = 114;
            } else {
                for (i = 0; i < 4; i++)
                    opts->values[i].sensitivity = 48;
            }
            break;
        }
    }
    if (device == 2 || device == 0)
        return;
    if (device == 4) {
        opts = &DISPLAY->profiles[4].options;
        opts->values[1].pad[0] = PAGE->low[1];
        opts->values[1].pad[1] = (u8)DISPLAY->padInput[0].axes[1];
        opts->values[1].pad[2] = PAGE->high[1];
    } else {
        /* The PSX stores the low byte of each little-endian sample. */
        axis = &DISPLAY->profiles[device].options;
        for (i = 0; i < 4; i++) {
            axis->values[i].pad[0] = PAGE->low[i];
            axis->values[i].pad[1] = ((u8 *)DISPLAY->padInput[0].axes)[i * 2];
            axis->values[i].pad[2] = PAGE->high[i];
        }
    }
}

void applyMenuControlProfile(void)
{
    switch (PAGE->profile) {
    case 0:
        storeMenuBindings(1);
        storeMenuBindings(2);
        break;
    case 1:
        storeMenuBindings(4);
        break;
    case 2:
        storeMenuBindings(0);
        break;
    case 3:
        storeMenuBindings(3);
        break;
    }
}

MenuControlCell menuControlLayout0[] = {
    {0, 22, 1, 21, 7, 0, 6, 40, 150},
    {1, 0, 2, 21, 8, 0, 0, 40, 183},
    {2, 1, 3, 21, 9, 0, 0, 40, 216},
    {3, 2, 4, 21, 10, 0, 0, 40, 249},
    {4, 3, 5, 21, 11, 0, 0, 40, 282},
    {5, 4, 6, 21, 12, 0, 0, 40, 315},
    {6, 5, 23, 21, 13, 0, 6, 40, 348},
    {7, 22, 8, 0, 21, 7, 14, 252, 139},
    {8, 7, 9, 1, 21, 0, 0, 252, 169},
    {9, 8, 10, 2, 21, 0, 0, 252, 199},
    {10, 9, 11, 3, 21, 0, 0, 252, 229},
    {11, 10, 12, 4, 21, 0, 0, 252, 259},
    {12, 11, 13, 5, 21, 0, 0, 252, 289},
    {13, 12, 14, 6, 21, 0, 0, 252, 319},
    {14, 13, 23, 6, 21, 7, 14, 252, 349},
};

MenuControlCell menuControlLayout1[] = {
    {1, 22, 2, 21, 8, 1, 5, 40, 183},
    {2, 1, 3, 21, 9, 0, 0, 40, 216},
    {3, 2, 4, 21, 10, 0, 0, 40, 249},
    {4, 3, 5, 21, 11, 0, 0, 40, 282},
    {5, 4, 23, 21, 12, 1, 5, 40, 315},
    {8, 22, 9, 1, 21, 8, 12, 252, 183},
    {9, 8, 10, 2, 21, 0, 0, 252, 216},
    {10, 9, 11, 3, 21, 0, 0, 252, 249},
    {11, 10, 12, 4, 21, 0, 0, 252, 282},
    {12, 11, 23, 5, 21, 8, 12, 252, 315},
};

MenuControlCell menuControlLayout2[] = {
    {0, 22, 1, 21, 7, 0, 5, 40, 160},
    {1, 0, 2, 21, 8, 0, 0, 40, 193},
    {2, 1, 3, 21, 9, 0, 0, 40, 226},
    {3, 2, 4, 21, 10, 0, 0, 40, 259},
    {4, 3, 5, 21, 11, 0, 0, 40, 292},
    {5, 4, 23, 21, 12, 0, 5, 40, 325},
    {7, 22, 8, 0, 21, 7, 14, 252, 149},
    {8, 7, 9, 1, 21, 0, 0, 252, 180},
    {9, 8, 10, 2, 21, 0, 0, 252, 211},
    {10, 9, 11, 3, 21, 0, 0, 252, 242},
    {11, 10, 12, 4, 21, 0, 0, 252, 273},
    {12, 11, 14, 5, 21, 0, 0, 252, 304},
    {14, 12, 23, 5, 21, 7, 14, 252, 335},
};

MenuControlCell menuControlLayout3[] = {
    {1, 22, 8, 21, 2, 1, 14, 40, 150},
    {8, 1, 512, 21, 3, 0, 0, 40, 181},
    {0, 264, 7, 21, 260, 0, 0, 40, 238},
    {7, 0, 270, 21, 261, 0, 0, 40, 269},
    {14, 519, 23, 21, 5, 1, 14, 40, 340},
    {2, 22, 3, 1, 11, 2, 5, 146, 145},
    {3, 2, 4, 8, 12, 0, 0, 146, 176},
    {4, 3, 5, 512, 2058, 0, 0, 146, 207},
    {5, 4, 23, 519, 2057, 2, 5, 146, 239},
    {11, 22, 12, 2, 21, 11, 2057, 252, 150},
    {12, 11, 2058, 3, 21, 0, 0, 252, 181},
    {10, 1036, 9, 1028, 21, 0, 0, 252, 238},
    {9, 10, 1047, 1029, 21, 11, 2057, 252, 269},
};

u8 menuControlActions[21] = {
    13, 12, 17, 19, 16, 8, 9, 10, 11, 18, 14, 15, 0, 1, 2, 3, 6, 7, 4, 5, 20,
};
u8 menuControlBindings[21] = {
    23, 24, 25, 26, 29, 30, 27, 28, 16, 17, 18, 19, 12, 11, 21, 22, 15, 13, 20, 14, 31,
};
short menuControlMasks[15] = {
    256, 1024, 16, 32, 128, 64, 2, 512, 2048, 4096, -32768, 8192, 16384, 4, 1,
};
short menuControlAxes[4] = {2, 3, 0, 1};
u8 menuControlCounts[4] = {15, 10, 13, 13};

MenuControlIcon menuControlIconFrames[] = {
    {861, 360, 10, 16, 384, 23},
    {871, 360, 11, 16, 384, 23},
    {832, 376, 11, 16, 384, 23},
    {843, 376, 11, 16, 384, 23},
    {864, 392, 7, 16, 384, 23},
    {871, 392, 7, 16, 384, 23},
    {886, 392, 9, 16, 384, 23},
    {843, 424, 12, 16, 384, 23},
    {866, 408, 9, 16, 384, 23},
    {832, 408, 12, 16, 384, 23},
    {875, 408, 8, 16, 384, 23},
    {878, 392, 8, 16, 384, 23},
    {839, 472, 8, 16, 384, 23},
    {834, 472, 5, 16, 384, 23},
    {832, 344, 11, 16, 384, 23},
    {832, 424, 11, 16, 384, 23},
    {844, 408, 11, 16, 384, 23},
    {855, 408, 11, 16, 384, 23},
    {865, 344, 11, 16, 384, 23},
    {866, 328, 12, 16, 384, 23},
    {883, 408, 10, 16, 384, 23},
    {843, 344, 11, 16, 384, 23},
    {832, 360, 12, 16, 384, 23},
    {832, 440, 12, 16, 384, 23},
};

extern MenuControls menuControlsState;
MenuControlIcon *menuControlIcons = menuControlIconFrames;
MenuControls *menuControls = &menuControlsState;
void (*menuControlDefaults[])(void) = {
    resetMenuControlProfile0, resetMenuControlProfile1, resetMenuControlProfile2, resetMenuControlProfile3,
};
