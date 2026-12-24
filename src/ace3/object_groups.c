#include "common.h"
#include "ace3/object_groups.h"

/* Record counts and the parallel group tables set up by initMissionObjects. */
u8 primaryObjectCount;
ObjectGroupDef *objectGroupDefs;
u8 secondaryObjectCount;
u8 objectLinkCount;
GroupState *objectGroupStates;
