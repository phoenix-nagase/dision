#ifndef ACE3_VARIABLES_H
#define ACE3_VARIABLES_H

/* Globals of the game program (ACE3.BIN in jpn1), by address. */

#include "structs.h"

extern Track *missionTrackLists[41];
extern MissionBlock *missionBlock;

/* game_pad and pad_cd_state own these initialized pointers. Only the
 * GP-relative users need tentative definitions for maspsx. */
extern GamePadState *gamePadState;
extern CdDriveState *cdDriveStatePtr;
extern CdReadRequest *cdReadRequestPtr;
extern StreamChannels *streamChannelsPtr;

extern TargetSite targetSites[13];
extern TargetObjectOffset targetObjectOffsets[4];
extern TargetAircraftOffset targetAircraftOffsets[31];

extern ChannelMap slotChannels;
extern TrackedSlot trackedSlots[4];
extern ObjectPose leadPoseHistory[64];
extern u8 leadPoseFlags[64];
extern FlightAudio flightAudio;

/* One full turn and one unit of amplitude both use 0x4000. */
extern const s16 angleSinTable[];
extern const s16 angleAtanTable[];
extern const s16 angleAsinTable[];

extern s16 sqrtMantissas[192];
/* Packed trigonometric table. The second label starts at the high halfword. */
extern u16 anglePairs[];
extern s16 anglePairCos[];

/* GCC 2.8 uses GP-relative access to these commons. */
SceneObject **extendedSceneObjects;
StageScene *stageScene;
SceneObject **sceneObjectSlots;
GameDisplayState *gameDisplayState;
MissionScriptState *missionScriptState;
MissionParameters *missionParameters;
MissionPhaseState *missionPhaseState;
ObjectController *objectControllers;
StageEffects *stageEffects;
s32 missionActorGroupIndex;

/* object_records.c supplies storage. Keep tentative definitions only in units
 * that need GP-relative access through maspsx. */
extern PrimaryObjectBinding *primaryObjectBindings;
extern SecondaryObjectBinding *secondaryObjectBindings;

extern GameVoice gameVoices[24];
extern SoundTimer soundTimers[8];
extern ObjectViewState objectViewState;
extern ObjectPathPoint *objectPaths[4];
extern SteeringStep *objectSteps[16];
extern VoiceSourceMotion objectAudio;
extern PortraitState panelState;
extern PanelMessageSelection panelSelection;
extern PanelCue panelCue;
extern TargetMarkerSlot *targetMarkerSlots[64];
extern RadarBlip particleRadarBlips[32];
extern RadarBlip radarBlips[64];
extern SharedHudState sharedHudState;
extern ObjectLinks objectLinks[64];
extern u8 objectCountdowns[64];
extern s32 objectSlotFlags[64];
extern ObjectSlotState *objectSlotState[64];
extern MissionActorGroup missionActorGroups[24];

#endif /* ACE3_VARIABLES_H */
