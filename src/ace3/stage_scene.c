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
int func_80032754(void);
int stepMissionFlightScene(void);
int func_80034000(void);
int func_80034040(void);
int func_80034160(void);
int func_8003423C(void);
int stepStageStreamScene(void);
int stepMissionRadioScene(void);
int stepMissionConfirmScene(void);
int loadStageEntry(void);
int startStageEntryReplay(void);

SceneStep stageSceneHandlers[18] = {
    loadFirstStageFile, stepStageLoading, unpackStageBlock,
    loadSecondStageFile, stepStageLoading, unpackSecondaryStageBlock,
    func_80032754, stepMissionFlightScene, func_80034000,
    func_80034040, func_80034160, func_8003423C,
    stepStageStreamScene, stepMissionRadioScene, stepMissionConfirmScene,
    loadStageEntry, stepStageLoading, startStageEntryReplay
};
