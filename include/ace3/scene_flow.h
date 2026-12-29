#ifndef ACE3_SCENE_FLOW_H
#define ACE3_SCENE_FLOW_H

#include "common.h"
#include "ace3/game_frame.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"
#include "ace3/packets.h"
#include "ace3/chase_view.h"
#include "psyq/string.h"
#include "psyq/inline_c.h"
#include "ace3/viewport.h"

/* The stage header the stage block starts with, as far as the camera setup reads it. */
typedef struct {
    char pad0[0xC];
    s16 depthCueNear;
    s16 depthCueFar;
    char pad10[0x2C];
    s16 light0AngleX;
    s16 light0AngleY;
    s16 light0R;
    s16 light0G;
    s16 light0B;
    s16 backR;
    s16 backG;
    s16 backB;
    s16 light1AngleX;
    s16 light1AngleY;
    s16 light1R;
    s16 light1G;
    s16 light1B;
} StageLightingHeader;

/* The 0x44-byte stage block displayScene holds at +0x18 and stageScene at +0x244. */
typedef struct {
    StageLightingHeader *stageHeader;
    char pad4[8];
    u16 **nearModels;
    char pad10[4];
    s16 **farModels;
    char pad18[0x2C];
} StageModelResources;

typedef struct {
    char pad0[8];
    s32 secondaryRecords;
    char *secondaryEffects;
    char pad10[8];
    StageModelResources stageResources;
    u32 secondaryEnd;
    char pad60[0x10];
    s32 pendingState;
    s32 pendingArgument;
} StageSetupResources;

typedef struct {
    s32 flags;
    s32 sceneState;
    s32 sceneArgument;
    s32 sceneTicks;
    char pad10[0x18];
    StageCamera *activeCamera;
    char pad2C[0x14];
    s32 cameraTranslationX;
    s32 cameraTranslationY;
    s32 cameraTranslationZ;
    char pad4C[0x14];
    s32 viewTranslationX;
    s32 viewTranslationY;
    s32 viewTranslationZ;
    s16 lightDirections[3][3];
    char pad7E[0xE];
    s16 lightColorMatrix[3][3];
    char pad9E[0xE];
    s32 backColor[3];
    StageCamera camera;
    StageModelResources stageResources;
    s16 *rangeThresholds;
    char pad28C[0x10];
    StageMenuRows menuRows;
    WorldBounds bounds;
    s32 savedArenaCursor;
} StageSetupView;

#define CAM ((StageSetupView *)stageScene)

extern ParticlePools *particlePools;
extern u8 stageMovieIndices[60][4];
extern u8 stageStreamIndices[60][2];
extern short secondStageFiles[];
extern const char stageLabel55[], stageLabel53[], stageLabel51[];
extern const char stageLabel50[], stageLabel49[], stageLabel48[];
extern const char stageLabel46[], stageLabel45[], stageLabel44[];
extern const char stageLabel43[], stageLabel42[], stageLabel41[];
extern const char stageLabel40[], stageLabel39[], stageLabel38[];
extern const char stageLabel37[], stageLabel36[], stageLabel35[];
extern const char stageLabel34[], stageLabel33[], stageLabel32[];
extern const char stageLabel31[], stageLabel30[], stageLabel28[];
extern const char stageLabel27[], stageLabel26[], stageLabel25[];
extern const char stageLabel24[], stageLabel23[], stageLabel22[];
extern const char stageLabel21[], stageLabel20[], stageLabel19[];
extern const char stageLabel18[], stageLabel16[], stageLabel15[];
extern const char stageLabel14[], stageLabel13[], stageLabel12[];
extern const char stageLabel11[], stageLabel10[], stageLabel9[];
extern const char stageLabel8[], stageLabel7[], stageLabel6[];
extern const char stageLabel5[], stageLabel4[], stageLabel3[];
extern const char stageLabel1[], stageLabel0[];
extern const char levelLabel0[];
extern const char levelLabel1[];
extern const char levelLabel2[];
extern const char levelLabel3[];
s32 handleMissionSceneChange(s32 next, s32 arg);
void resetPlayerFlightAtPose(ObjectPose *);

u_long *drawLocalizedLabelPair(u_long *ot, u_long *p, int x, int y, int difficulty);
void clearStageReadPending(s32 result);
int stepStageLoading(void);

#endif
