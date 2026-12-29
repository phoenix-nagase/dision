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

void moveFreeCameraFromPad(Unk800B3B94 *cam, Unk800B3B94 *step, VECTOR *move, s32 buttons);
void queueCameraDebugValues(char *arg);
void adjustCameraOrbitFromPad(Unk800BCE54_28 *p, int flags);
void updateCameraLookRotation(Unk800BCE54_28 *arg0);
void updateCameraBoomAndRotation(Unk800BCE54_28 *arg0);
void updateTargetTrackingCamera(Unk800BCE54_28 *arg0, s32 arg1);
void applyCameraInput(Unk800BCE54_28 *arg0);
void updateOscillatingCameraBoom(Unk800BCE54_28 *arg0);
void stepReverseYawCrashOrbit(Unk800BCE54_28 *p);
void stepRollDampedCrashOrbit(Unk800BCE54_28 *p);
void stepCrashPullback(Unk800BCE54_28 *p);
void stepSiteCameraSweep(Unk800BCE54_28 *p);
void setReplayPlayerPoseAndDelta(T_796B8 *p, T2_796B8 *q);
void setReplayTarget(T_796B8 *p, T2_796B8 *q, int mode);

#endif
