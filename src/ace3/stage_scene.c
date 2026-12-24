#include "common.h"
#include "ace3/scenes.h"
#include "psyq/libgte.h"

MATRIX stageIdentityMatrix = {
    {{4096, 0, 0}, {0, 4096, 0}, {0, 0, 4096}},
    {0, 0, 0}
};

s32 stateSceneResults[15] = {
    0x60000001, 0x10000007, 0x10000008, 0x10000009, 0x1000000A,
    0x1000000B, 0x1000000C, 0x1000000D, 0x1000000E, 0x60000004,
    0x60000003, 0x10000006, 0x60000005, 0x50000000, 0x1000000F
};

int loadFirstStageFile(void);
int stepStageLoading(void);
s32 unpackStageBlock(void);
int loadSecondStageFile(void);
int unpackSecondaryStageBlock(void);
int initStageScene(void);
int stepMissionFlightScene(void);
int stepMovieCommandScene(void);
int stepMissionReplayScene(void);
int stepMissionGuidanceScene(void);
int stepMissionVideoScene(void);
int stepStageStreamScene(void);
int stepMissionRadioScene(void);
int stepMissionConfirmScene(void);
int loadStageEntry(void);
int startStageEntryReplay(void);

SceneStep stageSceneHandlers[18] = {
    loadFirstStageFile, stepStageLoading, unpackStageBlock,
    loadSecondStageFile, stepStageLoading, unpackSecondaryStageBlock,
    initStageScene, stepMissionFlightScene, stepMovieCommandScene,
    stepMissionReplayScene, stepMissionGuidanceScene, stepMissionVideoScene,
    stepStageStreamScene, stepMissionRadioScene, stepMissionConfirmScene,
    loadStageEntry, stepStageLoading, startStageEntryReplay
};
