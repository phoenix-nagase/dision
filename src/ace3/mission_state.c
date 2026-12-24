#include "common.h"
#include "ace3/structs.h"

/* missionActorGroups index and the pointers set up by initMissionScriptState and resolveMissionScripts. */
s32 missionActorGroupIndex;
MissionScriptState *missionScriptState;
MissionParameters *missionParameters;
MissionPhaseState *missionPhaseState;
MissionOffsets *missionOffsets;
