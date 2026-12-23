#ifndef ACE3_CHASE_VIEW_H
#define ACE3_CHASE_VIEW_H

#include "ace3/structs.h"

/* The HUD keeps a pointer to the leading pose. Mode changes can reset
 * that pose independently of the distance, relative pose and result. */
typedef struct {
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
_Static_assert(__builtin_offsetof(ChaseView, result) == 0x34, "chase result");
#endif

#endif
