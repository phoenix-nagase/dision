#ifndef ACE3_CHASE_VIEW_H
#define ACE3_CHASE_VIEW_H

#include "ace3/structs.h"

/* Mode changes can reset the pose independently of the distance,
 * relative pose and result read by the guidance HUD. */
typedef struct ChaseView {
    Unk80071770 pose;
    s32 distance;
    CamPose delta;
    s32 result;
} ChaseView;

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(ChaseView) == 0x38, "chase allocation");
_Static_assert(__builtin_offsetof(ChaseView, pose) == 0, "HUD pose");
_Static_assert(__builtin_offsetof(ChaseView, distance) == 0x18, "chase distance");
_Static_assert(__builtin_offsetof(ChaseView, delta) == 0x1C, "relative pose");
_Static_assert(__builtin_offsetof(ChaseView, delta.rot.vy) == 0x2E, "relative yaw");
_Static_assert(__builtin_offsetof(ChaseView, result) == 0x34, "chase result");
#endif

#endif
