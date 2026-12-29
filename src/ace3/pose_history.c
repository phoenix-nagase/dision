#include "common.h"
#include "ace3/structs.h"
#ifdef REGION_EUR
#include "ace3/mission_tables.h"
#endif

ObjectPose leadPoseHistory[64];
u8 leadPoseFlags[64];

#ifdef REGION_EUR
/* selectDisplayMessage resolves up to two lines before appending them. */
MessageLine localizedMessageLines[2];
#endif
