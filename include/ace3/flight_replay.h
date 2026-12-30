#ifndef ACE3_FLIGHT_REPLAY_H
#define ACE3_FLIGHT_REPLAY_H

#include "common.h"
#include "psyq/string.h"
#include "ace3/structs.h"
#include "ace3/axes.h"
#include "ace3/chase_view.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

struct BF {
    unsigned a : 4;
    unsigned b : 3;
    unsigned c : 2;
    unsigned d : 8;
    unsigned e : 12;
    unsigned f : 3;
};

extern ParticlePools *particlePools;
extern PlayerFlightState *playerFlightState;
extern char cameraDebugLabel[];
extern u16 *hitNormal;
extern s32 hitSurface;
extern SVECTOR wideChannelOffsets[4];
extern SVECTOR narrowChannelOffsets[TRAIL_OFFSET_COUNT / 2][2];
extern Track replayTracks[7];

void moveFreeCameraFromPad(TargetSite *cam, TargetSite *step, VECTOR *move, s32 buttons);
void queueCameraDebugValues(char *arg);
void adjustCameraOrbitFromPad(StageCamera *p, int flags);
void updateCameraLookRotation(StageCamera *camera);
void updateCameraBoomAndRotation(StageCamera *camera);
void updateTargetTrackingCamera(StageCamera *camera, s32 targetSlot);
void applyCameraInput(StageCamera *camera);
void updateOscillatingCameraBoom(StageCamera *camera);
void stepReverseYawCrashOrbit(StageCamera *p);
void stepRollDampedCrashOrbit(StageCamera *p);
void stepCrashPullback(StageCamera *p);
void stepSiteCameraSweep(StageCamera *p);
void setReplayPlayerPoseAndDelta(T_796B8 *p, T2_796B8 *q);
void setReplayTarget(T_796B8 *p, T2_796B8 *q, int mode);

#endif
