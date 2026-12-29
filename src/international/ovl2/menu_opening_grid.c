#include "common.h"
#include "psyq/libgpu.h"
#include "ovl2/variables.h"
#include "ovl2/international_menu.h"

extern int drawMenuTile(int, u_long *, int, int, int, int, int, int, int);

int drawMenuPage0Grid(int packet, u_long *ot, int frame)
{
    int offset, i, length, scroll;
    scroll = menuPage0->scrollX;

    if (frame <= 0)
        return packet;

    if (frame < 120) {
        for (i = 0; i < 17; i++) {
            if (frame < i)
                break;
            length = (frame - i) * 7;
            if (length > 140)
                length = 140;
            packet = drawMenuTile(packet, ot, scroll + 168, 258 + i * 9, length, 2, 128, 128, 128);
        }
        length = frame * 75 / 17;
        if (length > 75)
            length = 75;
        packet = drawMenuTile(packet, ot, scroll + 232, 160, length, 2, 128, 128, 128);
        for (i = 0; i < 16; i++) {
            if (frame < i)
                break;
            length = (frame - i) * 242 / 20;
            if (length > 242)
                length = 242;
            packet = drawMenuTile(packet, ot, i * 5 + 232 + scroll, 160, 1, length, 128, 128, 128);
        }
        length = frame * 144 / 17;
        if (length > 144)
            length = 144;
        packet = drawMenuTile(packet, ot, scroll + 168, 258, 1, length, 128, 128, 128);
    } else {
        for (i = 0; i < 17; i++)
            packet = drawMenuTile(packet, ot, scroll + 168, 258 + i * 9, 140, 2, 128, 128, 128);
        packet = drawMenuTile(packet, ot, scroll + 232, 160, 75, 2, 128, 128, 128);
        for (i = 0, offset = scroll + 232; i < 16; i++, offset += 5)
            packet = drawMenuTile(packet, ot, offset, 160, 1, 242, 128, 128, 128);
        packet = drawMenuTile(packet, ot, scroll + 168, 258, 1, 144, 128, 128, 128);
    }
    return packet;
}

void spreadMenuPage0Mask(void)
{
    int i, j, rowIdx;
    u32 above, row, below, cells;
    u32 *next, *mask;
    char *neighbors;

    next = menuPage0->spread;
    mask = menuPage0->mask;
    /* The PSX loop reads and writes each adjacent word even at the
     * edges. Row 0 restores revealFrame and row 31 restores mask[0].
     * Keep the word index separate from the parity counter for GCC. */
    neighbors = (char *)menuPage0 + 0x1C;
    for (rowIdx = 0, i = 0; i < 32; i++, rowIdx++, next++, mask++) {
        cells = *mask;
        above = *(u32 *)(neighbors + rowIdx * 4 - 8);
        row = *next;
        below = *(u32 *)(neighbors + rowIdx * 4);
        for (j = 0; j < 32; j++) {
            if (cells & (1U << j)) {
                if (j > 0)
                    row |= 1U << (j - 1);
                if (j < 31)
                    row |= 1U << (j + 1);
                if (i & 1) {
                    if (i < 31)
                        below |= 1U << j;
                    if (i > 0) {
                        if (j == 0)
                            above |= 3;
                        else if (j == 31)
                            above |= 0xC0000000;
                        else
                            above |= (1U << (j - 1)) | (1U << j) | (1U << (j + 1));
                    }
                } else {
                    if (i < 31) {
                        if (j == 0)
                            below |= 3;
                        else if (j == 31)
                            below |= 0xC0000000;
                        else
                            below |= (1U << (j - 1)) | (1U << j) | (1U << (j + 1));
                    }
                    if (i > 0)
                        above |= 1U << j;
                }
            }
        }
        *(u32 *)(neighbors + rowIdx * 4 - 8) = above;
        *next = row;
        *(u32 *)(neighbors + rowIdx * 4) = below;
    }
    next = menuPage0->spread;
    mask = menuPage0->mask;
    for (i = 0; i < 32; i++, next++, mask++) {
        *mask |= *next;
        *next = 0;
    }
}

extern u32 menuStageMap[32];

int drawMenuPage0Map(int packet, u_long *ot, int frame)
{
    int x = menuPage0->scrollX + 150;
    int i, j, brightness, top, offset;
    u32 visible;
    /* FAKE(asm): PSX GCC uses t6 to hold the enabled bits throughout the inner loop. */
    register u32 enabled __asm__("$14");
    int markerY;
    /* FAKE(asm): v1 carries the pulse remainder into the absolute difference. */
    register int light __asm__("$3");
    SPRT *sprite;
    DR_MODE *mode;

    sprite = (SPRT *)packet;
    packet += sizeof(SPRT);
    setSprt(sprite);
    {
        /* FAKE(asm): a0 holds the current stage base for the first coordinate. */
        register MenuPage0 *state __asm__("$4") = menuPage0;
        sprite->x0 = state->stage.row * 5 + x;
        markerY = menuPage0->stage.bit * 10;
        offset = (menuPage0->stage.row + 1) % 2 * 5 + 190;
        markerY += offset;
        sprite->y0 = markerY;
    }
    sprite->w = 8;
    sprite->h = 12;
    sprite->u0 = 248;
    sprite->v0 = 12;
    light = ((GameDisplayState *)gameDisplayState)->vsyncTick % 128;
    brightness = 64 - light;
    if (brightness < 0)
        brightness = -brightness;
    brightness *= 2;
    sprite->r0 = brightness;
    sprite->g0 = brightness;
    sprite->b0 = brightness;
    sprite->clut = 664;
    addPrim(ot, sprite);
    mode = (DR_MODE *)packet;
    packet += sizeof(DR_MODE);
    SetDrawMode(mode, 0, 0, 7, 0);
    addPrim(ot, mode);
    for (i = 0; i < 32; i++) {
        visible = menuStageMap[i];
        enabled = menuPage0->mask[i];
        for (j = 0; j < 32; j++) {
            if ((visible & (1U << j)) && (enabled & (1U << j))) {
                sprite = (SPRT *)packet;
                packet += sizeof(SPRT);
                setSprt(sprite);
                setSemiTrans(sprite, 1);
                sprite->w = 8;
                sprite->h = 12;
                sprite->u0 = 248;
                sprite->x0 = i * 5 + x;
                top = (i + 1) % 2 * 5 + 190;
                sprite->y0 = j * 10 + top;
                sprite->v0 = 0;
                if (frame > 60) {
                    sprite->r0 = 0;
                    sprite->g0 = 0;
                    sprite->b0 = 0;
                } else {
                    if (frame > 30)
                        brightness = 128 - (frame - 30) * 128 / 30;
                    else
                        brightness = 128;
                    sprite->r0 = brightness;
                    sprite->g0 = brightness;
                    sprite->b0 = brightness;
                }
                sprite->clut = 600;
                addPrim(ot, sprite);
            }
        }
    }
    mode = (DR_MODE *)packet;
    packet += sizeof(DR_MODE);
    SetDrawMode(mode, 0, 0, 71, 0);
    addPrim(ot, mode);
    return packet;
}
