#ifndef ACE3_MISSION_OBJECTS_H
#define ACE3_MISSION_OBJECTS_H

#include "common.h"
#include "ace3/object_groups.h"
#include "ace3/variables.h"
#include "ace3/functions.h"
#include "ace3/mission_tables.h"

u8 objectGroupCount;
GroupState *objectGroupStates;
ObjectGroupDef *objectGroupDefs;
void resetPlayerFlightAtPose(ObjectPose *arg0);
s32 initMissionTerrainTiles(void);

void buildAndStepMessageGlyphs(void);
void appendMessageLine(MessageLine *line);
s32 messageGlyphIndex(u8 c);

/* GCC needs tentative definitions here for GP-relative accesses. */
PrimaryObjectBinding *primaryObjectBindings;

#endif
