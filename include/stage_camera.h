#ifndef STAGE_CAMERA_H
#define STAGE_CAMERA_H

#include "types.h"
#include "psyq/libgte.h"

/* flagsAndSlot holds the source slot and per-frame requests. The mode
 * field selects the camera routine and has a separate set of values. */
enum {
    CAMERA_SLOT_MASK = 0x3F,
    CAMERA_USE_SOURCE_POSE = 0x100,
    CAMERA_LOOK_OFFSET = 0x200,
    CAMERA_RESET_DELTA = 0x400,
    CAMERA_CORRECT_POSITION = 0x800,
    CAMERA_DEFER_CORRECTION = 0x1000
};

typedef struct {
    VECTOR pos;
    SVECTOR rot;
} CamPose;

typedef struct {
    s32 flagsAndSlot;
    s32 positionX;
    s32 positionY;
    s32 positionZ;
    char pad10[4];
    s16 angleX;
    s16 angleY;
    s16 angleZ;
    char pad1A[2];
    s16 viewportLeft;
    s16 viewportTop;
    s16 screenWidth;
    s16 screenHeight;
    s16 projectionScale;
    char pad26[2];
    s16 depthCueNear;
    s16 depthCueFar;
    s16 boomX;
    s16 boomY;
    s16 boomZ;
    char pad32[2];
    void *sourcePose;
    s32 positionOffsetX;
    s32 positionOffsetY;
    s32 positionOffsetZ;
    char pad44[4];
    s16 angleOffsetX;
    s16 angleOffsetY;
    s16 angleOffsetZ;
    char pad4E[2];
    s32 mode;
    char pad54[0x28];
    s32 positionMin[3];
    char pad88[4];
    s32 positionMax[3];
    char pad98[4];
    CamPose delta;
    /* Smoothed local rotation, composed with the source pose. */
    s16 lookAngleX;
    s16 lookAngleY;
    s16 lookAngleZ;
    char padBA[2];
    s32 cameraTargetSlot;
    s32 trackingSlot;
    s32 hiddenObjectSlot;
    s32 sourceObjectSlot;
    s32 replayPhase;
    s32 modeFrame;
    s16 orbitAngleX;
    s16 orbitAngleY;
    s16 orbitAngleZ;
    char padDA[2];
    s32 fDC;
    s32 fE0;
    s32 orbitDistance;
    char padE8[4];
    s32 replayModeIndex;
    s32 replayOrderCursor;
    CamPose replayPose;
    /* Each replay input stores a pose followed by its position delta. */
    s32 replayPlayerX;
    s32 replayPlayerY;
    s32 replayPlayerZ;
    char pad118[4];
    s16 replayPlayerAngleX;
    s16 replayPlayerAngleY;
    s16 replayPlayerAngleZ;
    char pad122[2];
    s32 replayPlayerDeltaX;
    s32 replayPlayerDeltaY;
    s32 replayPlayerDeltaZ;
    char pad130[4];
    s32 replayTargetX;
    s32 replayTargetY;
    s32 replayTargetZ;
    char pad140[4];
    s16 replayTargetAngleX;
    s16 replayTargetAngleY;
    s16 replayTargetAngleZ;
    char pad14A[2];
    s32 replayTargetDeltaX;
    s32 replayTargetDeltaY;
    s32 replayTargetDeltaZ;
    char pad158[4];
    s16 replayTargetMode;
    s16 restartReplayShot;
    s32 f160;
    CamPose smoothedReplayPose;
    s32 f17C, f180, f184, f188;
} StageCamera;

#if defined(__clang__) && defined(__mips__)
_Static_assert(__builtin_offsetof(StageCamera, positionMin) == 0x7C &&
               __builtin_offsetof(StageCamera, positionMax) == 0x8C, "camera position limits");
_Static_assert(__builtin_offsetof(StageCamera, angleX) == 0x14 &&
               __builtin_offsetof(StageCamera, projectionScale) == 0x24 &&
               __builtin_offsetof(StageCamera, delta) == 0x9C &&
               __builtin_offsetof(StageCamera, delta.rot) == 0xAC &&
               __builtin_offsetof(StageCamera, lookAngleX) == 0xB4 &&
               __builtin_offsetof(StageCamera, hiddenObjectSlot) == 0xC4, "camera fields");
_Static_assert(__builtin_offsetof(StageCamera, replayPlayerX) == 0x10C &&
               __builtin_offsetof(StageCamera, replayPlayerDeltaX) == 0x124 &&
               __builtin_offsetof(StageCamera, replayTargetX) == 0x134 &&
               __builtin_offsetof(StageCamera, replayTargetDeltaX) == 0x14C, "replay inputs");
_Static_assert(sizeof(StageCamera) == 0x18C, "camera");
#endif

#endif
