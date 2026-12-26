#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"
#include "ace3/hud_tables.h"

s32 emitRadarBlip(RadarBlip *blip);
s32 drawSpecialRadarPoint(RadarPoint *pose);

void drawSmallRadarBlips(void)
{
    s32 i;
    RadarPoint tbl;

    for (i = 2; i < 0x40; i++) {
        if (!(~objectSlotFlags[i] & 0x2000) && radarBlips[i].color == 0)
            emitRadarBlip(&radarBlips[i]);
    }
    for (i = 2; i < 0x40; i++) {
        if (!(~objectSlotFlags[i] & 0x2000) && radarBlips[i].color != 0)
            emitRadarBlip(&radarBlips[i]);
    }
    if (sharedHudState.radarRange <= 0x8000) {
        for (i = 0; i < 0x20; i++)
            emitRadarBlip(&particleRadarBlips[i]);
    }
    if ((gameDisplayState->missionSlot == 0x12 || gameDisplayState->missionSlot == 0x25) && stageScene->sceneArgument == 1) {
        tbl = specialRadarPoint;
        drawSpecialRadarPoint(&tbl);
    }
}
