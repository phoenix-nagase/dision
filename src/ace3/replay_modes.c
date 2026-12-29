#include "common.h"
#include "ace3/structs.h"

s32 stepReplayFixedPose(ReplayCameraSubject *, ReplayCameraStepState *, s32);
s32 stepReplayFixedPositionTracking(ReplayCameraSubject *, ReplayCameraStepState *, s32);
s32 stepReplayOverhead(ReplayCameraSubject *, ReplayCameraStepState *, s32);
s32 stepReplayOrbit(ReplayCameraSubject *, ReplayCameraStepState *, s32);
s32 stepReplaySweep(ReplayCameraSubject *, ReplayCameraStepState *, s32);
s32 stepReplayFrontOrRearView(ReplayCameraSubject *, ReplayCameraStepState *, s32);
s32 stepReplayBankOffset(ReplayCameraSubject *, ReplayCameraStepState *, s32);
s32 stepReplayOffset(ReplayCameraSubject *, ReplayCameraStepState *, s32);

CamMode replayModes[6] = {
    {stepReplayFixedPose, 90, 0},
    {stepReplayFixedPositionTracking, 150, 0},
    {stepReplayOverhead, 210, 0},
    {stepReplayOrbit, 270, 0},
    {stepReplaySweep, 270, 1},
    {stepReplayFrontOrRearView, 450, 1}
};

CamMode replayTargetModes[2] = {
    {stepReplayBankOffset, 390, 1},
    {stepReplayOffset, 390, 1}
};

CamMode replayAltModes[3] = {
    {stepReplayOrbit, 450, 0},
    {stepReplaySweep, 450, 1},
    {stepReplayFrontOrRearView, 450, 1}
};

u8 replayModeOrder[32] = {
    5, 2, 4, 1, 0, 2, 3, 0, 3, 5, 1, 2, 4, 3, 0, 4,
    4, 1, 0, 3, 4, 2, 1, 5, 0, 3, 5, 2, 1, 4, 3, 2
};
