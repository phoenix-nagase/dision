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
int func_800357C0(void);
s32 unpackStageBlock(void);
int loadSecondStageFile(void);
int unpackSecondaryStageBlock(void);
int func_80032754(void);
int stepMissionFlightScene(void);
int func_80034000(void);
int func_80034040(void);
int func_80034160(void);
int func_8003423C(void);
int func_80034274(void);
int func_800342AC(void);
int func_800342EC(void);
int loadStageEntry(void);
int func_8003623C(void);

SceneStep stageSceneHandlers[18] = {
    loadFirstStageFile, func_800357C0, unpackStageBlock,
    loadSecondStageFile, func_800357C0, unpackSecondaryStageBlock,
    func_80032754, stepMissionFlightScene, func_80034000,
    func_80034040, func_80034160, func_8003423C,
    func_80034274, func_800342AC, func_800342EC,
    loadStageEntry, func_800357C0, func_8003623C
};
