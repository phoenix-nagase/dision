#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"
#include "ace3/hud_tables.h"

int *radarPacketLists;
int radarPacketBase;
#define PKT ((RadarDrawPage *)radarPacketBase)

void prepareSmallRadarOverlay(void)
{
    RadarDrawPage *base = PKT;
    LINE_F2 *q = &base->smallLines[radarPacketLists[4]];
    SharedHudState *p = &sharedHudState;
    SPRT *r;
    s32 v;

    q->r0 = p->brightRed >> 1;
    q->g0 = p->brightGreen >> 1;
    q->b0 = p->brightBlue >> 1;
    q->x0 = 0;
    q->y0 = 0x2D;
    q->x1 = 5;
    q->y1 = 0x2D;
    radarPacketLists[4]++;
    q++;
    q->r0 = p->brightRed >> 1;
    q->g0 = p->brightGreen >> 1;
    q->b0 = p->brightBlue >> 1;
    q->x0 = 0x56;
    q->y0 = 0xE;
    q->x1 = 0x140;
    q->y1 = 0xE;
    radarPacketLists[4]++;
    r = &PKT->smallOverlaySprites[0];
    r->r0 = p->dimRed;
    r->g0 = p->dimGreen;
    r->b0 = p->dimBlue;
    r = &PKT->smallOverlaySprites[1];
    r->r0 = p->dimRed >> 1;
    r->g0 = p->dimGreen >> 1;
    r->b0 = p->dimBlue >> 1;
    v = p->radarRange;
    if (v < 0x4001)
        r->u0 = 0x18;
    else if (v <= 0x8000)
        r->u0 = 0xC;
    else
        r->u0 = 0;
}
