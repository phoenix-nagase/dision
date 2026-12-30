#include "ace3/sound_stream.h"

void initMissionPhaseState(void);

void enterMissionPhase(s32 step)
{
    runMissionScript(missionScriptState->phaseEntryScripts[step]);
    initMissionPhaseState();
}

void afterMissionPhaseExitNoOp(void) {
}

void initMissionGuidance(void);

void enterMovieCommandScene(s32 index)
{
    runMissionScript(missionScriptState->movieCommandEntryScripts[index]);
    saveSceneForMovie();
}

void resetCameraAfterMovieCommands(void)
{
    initStageCamera();
}

void requestReplayStreamFadeOut(s32 unused) {
    requestStreamFadeOut(0);
}

void afterMissionReplayExitNoOp(void) {
}

void enterMissionGuidanceScene(s32 index)
{
    runMissionScript(missionScriptState->guidanceEntryScripts[index]);
    initMissionGuidance();
}

void afterMissionGuidanceExitNoOp(void) {
}

void enterStageMovieScene(s32 index)
{
    initStageCamera();
    runMissionScript(missionScriptState->stageMovieEntryScripts[index]);
}

void afterStageMovieExitNoOp(void) {
}

void runMissionPhaseExitScript(s32 index)
{
    runMissionScript(missionScriptState->phaseExitScripts[index]);
}

void runMovieExitScript(s32 index)
{
    runMissionScript(missionScriptState->movieCommandExitScripts[index]);
}

void missionReplayExitNoOp(s32 unused) {
}

void runMissionGuidanceExitScript(s32 index)
{
    runMissionScript(missionScriptState->guidanceExitScripts[index]);
}

void runStageMovieOrStreamExitScript(s32 index)
{
    runMissionScript(missionScriptState->stageMovieOrStreamExitScripts[index]);
}

void missionRadioEntryNoOp(void) {
}

void missionConfirmEntryNoOp(void) {
}

/* Scene command returned when each state ends. */
extern s32 stateSceneResults[15];

s32 handleMissionSceneChange(s32 next, s32 arg)
{
    s32 state = stageScene->sceneState;
    s32 step = stageScene->sceneArgument;
    s32 ret = 0;

    if (next == 8) {
        afterMissionPhaseExitNoOp();
    }
    if (next == 0x40) {
        resetCameraAfterMovieCommands();
    }
    if (next == 0x200) {
        afterMissionReplayExitNoOp();
    }
    if (next == 0x2000) {
        afterMissionGuidanceExitNoOp();
    }
    if (next == 0x10000) {
        afterStageMovieExitNoOp();
    }
    if (state == 2) {
        enterMissionPhase(step);
    }
    if (state == 0x10) {
        enterMovieCommandScene(step);
    }
    if (state == 0x80) {
        requestReplayStreamFadeOut(step);
    }
    if (state == 0x400) {
        enterMissionGuidanceScene(step);
    }
    if (state == 0x4000) {
        enterStageMovieScene(step);
    }
    if (state == 8) {
        runMissionPhaseExitScript(arg);
    }
    if (state == 0x40) {
        runMovieExitScript(arg);
    }
    if (state == 0x200) {
        missionReplayExitNoOp(arg);
    }
    if (state == 0x2000) {
        runMissionGuidanceExitScript(arg);
    }
    if (state == 0x10000) {
        runStageMovieOrStreamExitScript(arg);
    }
    if (state == 0x80000) {
        runStageMovieOrStreamExitScript(arg);
    }
    if (state == 0x100000) {
        missionRadioEntryNoOp();
    }
    if (state == 0x200000) {
        missionConfirmEntryNoOp();
    }
    if (state == 1) {
        ret = stateSceneResults[0];
        requestStreamReset(0, 0);
    }
    if (state == 2) {
        ret = stateSceneResults[1];
    }
    if (state == 0x10) {
        ret = stateSceneResults[2];
    }
    if (state == 0x80) {
        ret = stateSceneResults[3];
    }
    if (state == 0x400) {
        ret = stateSceneResults[4];
    }
    if (state == 0x4000) {
        ret = stateSceneResults[5];
    }
    if (state == 0x20000) {
        ret = stateSceneResults[6];
    }
    if (state == 0x100000) {
        ret = stateSceneResults[7];
    }
    if (state == 0x200000) {
        ret = stateSceneResults[8];
    }
    if (state == 0x4000000) {
        ret = stateSceneResults[14];
    }
    if (state == 0x10000000) {
        ret = stateSceneResults[11];
        gameDisplayState->f3AC++;
        resetFlightSounds();
        requestStreamReset(0, 0);
        DecDCToutCallback(0);
    }
    if (state == 0x400000) {
        ret = stateSceneResults[9];
        resetFlightSounds();
        requestStreamReset(0, 0);
        DecDCToutCallback(0);
    }
    if (state == 0x800000) {
        ret = stateSceneResults[10];
        resetFlightSounds();
        requestStreamReset(0, 0);
        DecDCToutCallback(0);
    }
    if (state == 0x1000000) {
        ret = stateSceneResults[12];
        resetFlightSounds();
        requestStreamReset(0, 0);
        DecDCToutCallback(0);
    }
    if (state == 0x2000000) {
        ret = stateSceneResults[13];
        resetFlightSounds();
        requestStreamReset(0, 0);
        DecDCToutCallback(0);
    }
    return ret;
}

void initStageDrawBuffersAndReplay(s32 arenaCursor)
{
    int i;
    int off;
    SceneObject **p;
    SceneObject *q;
    s32 v;

    setResidentArenaCursor(arenaCursor);
    i = 0;
    do {
        *(void **)((char *)stageScene + (off = i * 4) + 0x18) = allocResidentBytes(0x4000);
        *(void **)((char *)stageScene + off + 0x20) = allocResidentBytes(0x1B800);
        i++;
    } while (i < 2);

    i = 0;
    p = sceneObjectSlots;
    do {
        q = *p;
        v = q->flags;
        if (!(~v & 0x4000))
            q->flags = v | 0x2000;
        i++;
        p++;
    } while (i < 0x40);

    initReplayRing();
}

void allocateStageDrawBuffers(u32 arenaCursor)
{
    int i;

    setResidentArenaCursor(arenaCursor);
    i = 0;
    do {
        int o = i << 2;
        *(void **)((char *)stageScene + o + 0x18) = allocResidentBytes(0x4000);
        *(void **)((char *)stageScene + o + 0x20) = allocResidentBytes(0x1B800);
        i++;
    } while (i < 2);
}
