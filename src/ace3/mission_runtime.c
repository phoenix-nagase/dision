#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"
#include "psyq/libpress.h"
#include "psyq/libetc.h"
#include "psyq/libgpu.h"
#include "psyq/stdio.h"

/* The streams use the same links and timings. The Japanese and US IDs
 * have exceptions to the usual offset, notably entries 12 and 15.
 * Every European ID in both tables is seven below its US counterpart. */
#if defined(REGION_EUR)
#define MISSION_STREAM(jp, us) ((us) - 7)
#elif defined(REGION_USA)
#define MISSION_STREAM(jp, us) (us)
#else
#define MISSION_STREAM(jp, us) (jp)
#endif

Track missionTracks[43] = {
    {MISSION_STREAM(0x831, 0x817), 0, 0, 0, &missionTracks[0]},
    {MISSION_STREAM(0x832, 0x818), 0, 0, 0, &missionTracks[1]},
    {MISSION_STREAM(0x833, 0x819), 0, 0, 0, &missionTracks[2]},
    {MISSION_STREAM(0x834, 0x81A), 0, 0, 0, &missionTracks[3]},
    {MISSION_STREAM(0x831, 0x817), 0, 0, 0, &missionTracks[4]},
    {MISSION_STREAM(0x835, 0x81B), 0, 0, 0, &missionTracks[5]},
    {MISSION_STREAM(0x831, 0x817), 0, 0, 0, &missionTracks[6]},
    {MISSION_STREAM(0x836, 0x81C), 0, 0, 0, &missionTracks[7]},
    {MISSION_STREAM(0x837, 0x81D), 0, 0, 0, &missionTracks[8]},
    {MISSION_STREAM(0x838, 0x81E), 0, 0, 0, &missionTracks[9]},
    {MISSION_STREAM(0x839, 0x81F), 0, 0, 0, &missionTracks[10]},
    {MISSION_STREAM(0x831, 0x817), 0, 0, 0, &missionTracks[11]},
    {MISSION_STREAM(0x83A, 0x84E), 0, 0, 0, &missionTracks[12]},
    {MISSION_STREAM(0x83B, 0x821), 0, 0, 0, &missionTracks[13]},
    {MISSION_STREAM(0x831, 0x817), 0, 0, 0, &missionTracks[14]},
    {MISSION_STREAM(0x831, 0x822), 0, 0, 0, &missionTracks[15]},
    {MISSION_STREAM(0x83D, 0x823), 0, 0, 0, &missionTracks[16]},
    {MISSION_STREAM(0x83E, 0x824), 0, 0, 0, &missionTracks[17]},
    {MISSION_STREAM(0x83F, 0x825), 0, 0, 0, &missionTracks[18]},
    {MISSION_STREAM(0x840, 0x826), 0, 0, 0, &missionTracks[20]},
    {MISSION_STREAM(0x828, 0x80E), 0, 0, 0, &missionTracks[20]},
    {MISSION_STREAM(0x841, 0x827), 0, 0, 0, &missionTracks[21]},
    {MISSION_STREAM(0x831, 0x817), 0, 0, 0, &missionTracks[22]},
    {MISSION_STREAM(0x827, 0x80D), 0, 0, 0, &missionTracks[23]},
    {MISSION_STREAM(0x828, 0x80E), 0, 0, 0, &missionTracks[24]},
    {MISSION_STREAM(0x829, 0x80F), 0, 0, 0, &missionTracks[25]},
    {MISSION_STREAM(0x827, 0x80D), 0, 0, 0, &missionTracks[26]},
    {MISSION_STREAM(0x827, 0x80D), 0, 0, 0, &missionTracks[27]},
    {MISSION_STREAM(0x82A, 0x810), 0, 0, 0, &missionTracks[28]},
    {MISSION_STREAM(0x82B, 0x811), 0, 0, 0, &missionTracks[29]},
    {MISSION_STREAM(0x82C, 0x812), 0, 0, 0, &missionTracks[30]},
    {MISSION_STREAM(0x82D, 0x813), 0, 0, 0, &missionTracks[31]},
    {MISSION_STREAM(0x82E, 0x814), 0, 0, 0, &missionTracks[32]},
    {MISSION_STREAM(0x82F, 0x815), 0, 0, 0, &missionTracks[33]},
    {MISSION_STREAM(0x830, 0x816), 0, 0, 0, &missionTracks[34]},
    {MISSION_STREAM(0x824, 0x80A), 0, 0, 0, &missionTracks[35]},
    {MISSION_STREAM(0x825, 0x80B), 0, 0, 0, &missionTracks[36]},
    {MISSION_STREAM(0x826, 0x80C), 0, 0, 0, &missionTracks[38]},
    {MISSION_STREAM(0x826, 0x80C), 1, 90, 360, &missionTracks[38]},
    {MISSION_STREAM(0x846, 0x82C), 0, 0, 0, &missionTracks[39]},
    {MISSION_STREAM(0x844, 0x82A), 0, 0, 0, &missionTracks[40]},
    {MISSION_STREAM(0x845, 0x82B), 0, 0, 0, &missionTracks[41]},
    {MISSION_STREAM(0x842, 0x828), 0, 0, 0, &missionTracks[42]},
};

Track singlePlayTrack = {MISSION_STREAM(0x8E7, 0x82F), 0, 0, 0, 0};

#undef MISSION_STREAM

Track *missionTrackLists[41] = {
    &missionTracks[0], &missionTracks[1], &missionTracks[2],
    &missionTracks[3], &missionTracks[4], &missionTracks[5],
    &missionTracks[6], &missionTracks[7], &missionTracks[8],
    &missionTracks[9], &missionTracks[10], &missionTracks[11],
    &missionTracks[12], &missionTracks[13], &missionTracks[14],
    &missionTracks[15], &missionTracks[16], &missionTracks[17],
    &missionTracks[18], &missionTracks[19], &missionTracks[21],
    &missionTracks[22], &missionTracks[23], &missionTracks[24],
    &missionTracks[25], &missionTracks[26], &missionTracks[27],
    &missionTracks[28], &missionTracks[29], &missionTracks[30],
    &missionTracks[31], &missionTracks[32], &missionTracks[33],
    &missionTracks[34], &missionTracks[35], &missionTracks[36],
    &missionTracks[37], &missionTracks[39], &missionTracks[40],
    &missionTracks[41], &missionTracks[42],
};

u8 missionTrackIndices[64] = {
    0, 9, 7, 5, 38, 13, 31, 36, 20, 0, 10, 24, 3, 30, 7, 1,
    31, 39, 18, 0, 13, 30, 8, 2, 0, 10, 9, 24, 15, 38, 40, 20,
    32, 27, 23, 5, 31, 20, 34, 27, 10, 9, 22, 3, 30, 35, 18, 29,
    19, 0, 1, 31, 39, 33, 23, 32, 22, 40, 37, 0, 0, 0, 0, 0,
};

/* The mission runtime uses a GP-relative ID. The preceding object
 * controller code addresses the same byte through its external symbol. */
#ifdef REGION_INTERNATIONAL
u8 activeMissionId;
#endif
s32 radioCueState;
s32 radioStreamPhase;
ObjectController *objectControllers;
RadioScriptState *radioScriptState;
RadioCueQueue *radioCueQueue;
PrimaryObjectBinding *primaryObjectBindings;
SecondaryObjectBinding *secondaryObjectBindings;
extern Track *missionCueLists[61];
RadioCueEntry *radioCueDirectory;
s32 radioCueCount;
RadioCueStep *radioCueSteps;
extern u8 inputPortraitCode;
extern InputSpriteCodes inputSpriteCodes;
MissionOffsets *missionOffsets;
PrimaryObjectDef *primaryObjectDefs;

void initMissionScriptState(void)
{
    missionParameters = (MissionParameters *)((char *)missionBlock + missionBlock->missionParametersOffset);
    missionPhaseState = allocResidentBytes(0x40);
    missionPhaseState->eventFlags = 0;
    missionPhaseState->points = 0;
    missionPhaseState->guidanceCounter = 0;
    missionPhaseState->guidanceCounterUp = 0;
    missionPhaseState->color3PenaltyCount = 0;
    missionPhaseState->frames.word = 0;
    missionPhaseState->phaseFrame = 0;
    missionPhaseState->timerFrames = 0;
    missionPhaseState->timerMode = 0;
    missionPhaseState->eventIntervalFrame = 0;
    missionPhaseState->blendFrame = 0;
    missionPhaseState->f1D = 0;
    missionPhaseState->firstGoalTarget = 0;
    missionPhaseState->secondGoalTarget = 0;
    missionPhaseState->firstGoalCount = 0;
    missionPhaseState->secondGoalCount = 0;
    missionPhaseState->scriptCounter = 0;
    missionPhaseState->nextPhase = 0;
    missionPhaseState->currentPhase = 0;
    missionPhaseState->movieSlot = 0;
    missionPhaseState->guidanceVariant = 0;
    missionPhaseState->streamSlot = 0;
    missionPhaseState->interludeArg = 0;
    missionPhaseState->savedGuidanceVariant = 0;
    missionPhaseState->route = 0;
    missionPhaseState->pendingFlags = 0;
    missionPhaseState->messageId = 0xFF;
    missionPhaseState->trackListIndex = missionTrackIndex(CURRENT_MISSION);
    missionPhaseState->opponentScore = 0;
    missionPhaseState->playerScore = 0;
    missionPhaseState->mode7Result = 0;
    missionPhaseState->blendActive = 0;
    missionPhaseState->blendMode = 0;
    missionPhaseState->blendDuration = 0;
    missionPhaseState->rankMode = 0;
    missionPhaseState->rankOneScore = 0;
    missionPhaseState->rankTwoScore = 0;
    missionPhaseState->rankPenaltyLimit = 0;
    missionPhaseState->rankOneThreshold = 0;
    missionPhaseState->rankTwoThreshold = 0;
    missionPhaseState->type2DEventCount = 0;
    missionPhaseState->transitionCue = 0;
    missionPhaseState->dispatchCount = 0;
    runMissionScript(missionScriptState->initScript);
}

void resetMissionPhaseClock(void)
{
    missionPhaseState->phaseFrame = 0;
    missionPhaseState->timerMode = missionParameters->phaseTimerModes[stageScene->sceneArgument];
    if (missionParameters->phaseTimerModes[stageScene->sceneArgument] == 1) {
        missionPhaseState->timerFrames = missionParameters->phaseCountdownFrames[stageScene->sceneArgument];
    }
}

void resolveMissionScripts(void)
{
    MissionScriptState *p;
    MissionOffsets *b;
    ObjectScriptBinding *e;
    ObjectScriptBinding *tbl;
    s32 i;
    s32 j;
    u8 k;
    u8 *ptr;
    missionOffsets = (MissionOffsets *)((char *)missionBlock + missionBlock->scriptDirectoryOffset);
    p = allocResidentBytes(0x258);
    b = missionOffsets;
    missionScriptState = p;
    p->initScript = (u8 *)b + missionOffsets->initScriptOffset;
    p->f4 = (u8 *)b + missionOffsets->f6;
    for (i = 0; i < 4; i++) {
        p->phaseEntryScripts[i] = (u8 *)b + missionOffsets->phaseEntryOffsets[i];
        p->phaseExitScripts[i] = (u8 *)b + missionOffsets->phaseExitOffsets[i];
        p->firstGoalScripts[i] = (u8 *)b + missionOffsets->firstGoalOffsets[i];
        p->secondGoalScripts[i] = (u8 *)b + missionOffsets->secondGoalOffsets[i];
        p->eventScripts[i] = (u8 *)b + missionOffsets->eventScriptOffsets[i];
        for (j = 0; j < 16; j++) {
            p->timedScripts[i][j] = (u8 *)b + missionOffsets->timedScriptOffsets[i][j];
            p->timedFrames[i][j] = missionOffsets->timedFrames[i][j];
        }
    }
    for (i = 0; i < 8; i++) {
        missionScriptState->movieCommandEntryScripts[i] = (u8 *)b + missionOffsets->movieCommandEntryOffsets[i];
        missionScriptState->movieCommandExitScripts[i] = (u8 *)b + missionOffsets->movieCommandExitOffsets[i];
    }
    for (i = 0; i < 4; i++) {
        missionScriptState->stageMovieEntryScripts[i] = (u8 *)b + missionOffsets->stageMovieEntryOffsets[i];
        missionScriptState->stageMovieOrStreamExitScripts[i] = (u8 *)b + missionOffsets->stageMovieOrStreamExitOffsets[i];
    }
    for (i = 0; i < 4; i++) {
        missionScriptState->guidanceEntryScripts[i] = (u8 *)b + missionOffsets->guidanceEntryOffsets[i];
        missionScriptState->guidanceExitScripts[i] = (u8 *)b + missionOffsets->guidanceExitOffsets[i];
    }
    tbl = missionOffsets->objectScripts;
    for (i = 0; i < missionOffsets->objectScriptCount; i++) {
        e = &tbl[i];
        k = e->objectSlot;
        ptr = (u8 *)b + e->scriptOffset;
        if (e->triggerKind == 1) {
            if (k < 0x20) {
                primaryObjectBindings[k].destructionScript = ptr;
            } else {
                secondaryObjectBindings[k - 0x20].destructionScript = (s32)ptr;
            }
        } else if (e->triggerKind == 2) {
            if (k < 0x20) {
                primaryObjectBindings[e->objectSlot].onScreenScript = (s32)ptr;
            } else {
                secondaryObjectBindings[e->objectSlot - 0x20].onScreenScript = (s32)ptr;
            }
        } else if (e->triggerKind == 4) {
            if (k < 0x20) {
                primaryObjectBindings[e->objectSlot].positiveArgOnScreenScript = (s32)ptr;
            } else {
                secondaryObjectBindings[e->objectSlot - 0x20].positiveArgOnScreenScript = (s32)ptr;
            }
        }
    }
}

static s32 mission13EventTicks;
#ifndef REGION_INTERNATIONAL
static s32 screenNoiseLevel;
#endif
void selectPanelMessagePair(s32 choiceIndex);
void updateRadioCueQueue(void);
void queueSinglePlayTrack(void);

/* The two frame counts of what missionParameters points to that updateMissionEvents reads. */
typedef struct { char pad0[0x20]; s16 eventWaitFrames; s16 eventCountdownFrames; } MissionEventTiming;

void updateMissionEvents(void)
{
    s32 mode = stageScene->sceneState;
    s32 k = stageScene->sceneArgument;
    s32 i;

    if (mode == 2) {
#if defined(REGION_JPN) || defined(REGION_INTERNATIONAL)
        if (missionPhaseState->timerMode == 0) {
            missionPhaseState->timerFrames = missionPhaseState->frames.word;
        } else if (missionPhaseState->timerFrames < 0) {
            missionPhaseState->timerFrames = 0;
        }
        if (CURRENT_MISSION == 0xF && stageScene->sceneArgument == 0 && stageScene->sceneTicks == 0) {
#else
        if (CURRENT_MISSION == 0xF && k == 0 && stageScene->sceneTicks == 0) {
#endif
            schedulePositionEffectGroup(3);
        }
        if (CURRENT_MISSION == 0x23 && stageScene->sceneArgument == 0 && stageScene->sceneTicks == 0) {
            schedulePositionEffectGroup(4);
        }
        if (CURRENT_MISSION == 0x2E && stageScene->sceneTicks == 0) {
            if (stageScene->sceneArgument == 0) {
                schedulePositionEffectGroup(1);
            }
            if (stageScene->sceneArgument == 1) {
                schedulePositionEffectGroup(2);
            }
        }
    }
    if (mode == 4) {
        if (~gameDisplayState->flags & 0x20000000) {
            for (i = 0; i < 16; i++) {
                if (missionPhaseState->phaseFrame == (u16)missionScriptState->timedFrames[k][i]) {
                    runMissionScript(missionScriptState->timedScripts[k][i]);
                }
            }
            if (missionPhaseState->firstGoalTarget != 0 && missionPhaseState->firstGoalTarget == missionPhaseState->firstGoalCount) {
                runMissionScript(missionScriptState->firstGoalScripts[k]);
            }
            if (missionPhaseState->secondGoalTarget != 0 && missionPhaseState->secondGoalTarget == missionPhaseState->secondGoalCount) {
                runMissionScript(missionScriptState->secondGoalScripts[k]);
            }
            if (CURRENT_MISSION != 9 || stageScene->sceneArgument == 0) {
                missionPhaseState->frames.word++;
            }
            missionPhaseState->phaseFrame++;
            if (missionPhaseState->timerMode == 0) {
                missionPhaseState->timerFrames = missionPhaseState->frames.word;
            } else if (missionPhaseState->timerMode == 1) {
                if (missionPhaseState->timerFrames > 0) {
                    missionPhaseState->timerFrames--;
                } else {
                    missionPhaseState->timerFrames = 0;
                }
            }
        }
        missionPhaseState->eventFlags &= ~0x10;
        if (CURRENT_MISSION == 3 && stageScene->sceneArgument == 0) {
            ObjectSlotState *e = objectSlotState[2];
            if ((~gameDisplayState->flags & 0x20000000) && e->playerDistance < 0x1000) {
                s32 d = e->playerDistance;
                if (d < 0x100) {
                    missionPhaseState->points += 3;
                } else if (d < 0x400) {
                    missionPhaseState->points += 2;
                } else {
                    missionPhaseState->points += 1;
                }
                missionPhaseState->eventFlags |= 0x10;
            }
        }
        if (~gameDisplayState->flags & 0x20000000) {
            if ((CURRENT_MISSION == 0xE || CURRENT_MISSION == 0x35) && stageScene->sceneArgument == 0) {
                if (stageScene->sceneTicks == 0x3C) {
                    if (CURRENT_MISSION == 0xE) {
                        missionPhaseState->eventIntervalFrame = ((MissionEventTiming *)missionParameters)->eventWaitFrames - 0x97;
                    }
                    if (CURRENT_MISSION == 0x35) {
                        missionPhaseState->eventIntervalFrame = ((MissionEventTiming *)missionParameters)->eventWaitFrames - 0x79;
                    }
                    missionPhaseState->eventFlags &= ~2;
                }
                missionPhaseState->eventIntervalFrame++;
                if (missionPhaseState->eventFlags & 2) {
                    missionPhaseState->timerMode = 1;
                    missionPhaseState->timerFrames = ((MissionEventTiming *)missionParameters)->eventCountdownFrames - missionPhaseState->eventIntervalFrame;
                    if (CURRENT_MISSION == 0xE) {
                        if (missionPhaseState->eventIntervalFrame == ((MissionEventTiming *)missionParameters)->eventCountdownFrames - 0x258) {
                            runMissionScript(missionScriptState->eventScripts[2]);
                        }
                        if (missionPhaseState->eventIntervalFrame >= ((MissionEventTiming *)missionParameters)->eventCountdownFrames - 0x258 && sceneObjectSlots[0]->position.vy > -0x4E20000) {
                            selectPanelMessagePair(6);
                        }
                    }
                    if (missionPhaseState->eventIntervalFrame == ((MissionEventTiming *)missionParameters)->eventCountdownFrames) {
                        if (CURRENT_MISSION == 0x35) {
                            runMissionScript(missionScriptState->eventScripts[2]);
                        }
                        missionPhaseState->eventIntervalFrame = 0;
                        missionPhaseState->eventFlags &= ~2;
                    }
                } else {
                    missionPhaseState->timerMode = 0;
                    if (missionPhaseState->eventIntervalFrame == ((MissionEventTiming *)missionParameters)->eventWaitFrames - 0x96) {
                        runMissionScript(missionScriptState->eventScripts[0]);
                    }
                    if (missionPhaseState->eventIntervalFrame == ((MissionEventTiming *)missionParameters)->eventWaitFrames) {
                        s32 n;
                        runMissionScript(missionScriptState->eventScripts[1]);
                        missionPhaseState->eventIntervalFrame = 0;
                        missionPhaseState->eventFlags |= 2;
                        n = 0x11;
                        if (CURRENT_MISSION == 0x35) {
                            n = 0x20;
                        }
                        selectDisplayMessage(n);
                    }
                }
            }
            if (CURRENT_MISSION == 0xE && stageScene->sceneArgument == 0 && (~missionPhaseState->eventFlags & 1)) {
                if (!(missionPhaseState->eventFlags & 2) && sceneObjectSlots[0]->position.vy > -0x4E20000) {
                    missionPhaseState->eventFlags |= 1;
                    runMissionScript(missionScriptState->eventScripts[3]);
                }
                if ((missionPhaseState->eventFlags & 2) && sceneObjectSlots[0]->position.vy > -0x4E20000) {
                    stageScene->packetCursor = drawScreenNoise(stageScene->activeOrderingTable + 1, stageScene->packetCursor, 0x2FD);
                }
            }
            if (CURRENT_MISSION == 6 && sceneObjectSlots[0]->position.vy < -0xA00000) {
                cancelRadioCues();
                runMissionScript(missionScriptState->eventScripts[0]);
            }
            if (CURRENT_MISSION == 0xD) {
                if (missionPhaseState->eventFlags & 0x20) {
                    mission13EventTicks++;
                } else {
                    mission13EventTicks = 0;
                }
                if (mission13EventTicks == 0x4650) {
                    runMissionScript(missionScriptState->eventScripts[0]);
                }
            }
            if (CURRENT_MISSION == 0x2C && stageScene->sceneArgument == 0 && (~missionPhaseState->eventFlags & 1)) {
                SceneObject *o = sceneObjectSlots[0];
                VECTOR *pos = &o->position;
                if (pos->vy < -0x600000) {
                    selectPanelMessagePair(4);
                }
                if (pos->vy < -0x800000) {
                    missionPhaseState->eventFlags |= 1;
                    runMissionScript(missionScriptState->eventScripts[0]);
                }
                if (o->position.vx > -0x1F40000 && o->position.vx < 0x5208000 && pos->vz > -0x4650000 && pos->vz < 0x1388000) {
                    missionPhaseState->eventFlags |= 1;
                    runMissionScript(missionScriptState->eventScripts[1]);
                }
            }
#ifndef REGION_INTERNATIONAL
            if (CURRENT_MISSION == 0x1E && stageScene->sceneArgument == 0 && (stageScene->sceneTicks >= 0x4B0 && stageScene->sceneTicks <= 0xF3C)) {
                s32 r = rand();
                s32 t;
                gameDisplayState->flags |= 0x10000000;
                t = stageScene->sceneTicks;
                if (t == 0x4B0) {
                    queueSinglePlayTrack();
                    screenNoiseLevel = 0;
                } else if (t < 0x528) {
                    if (screenNoiseLevel < 0x800) {
                        screenNoiseLevel += 0x12;
                    }
                } else if (t < 0x5A0) {
                    screenNoiseLevel = 0x800;
                } else if (t < 0xC4E) {
                    screenNoiseLevel = (r & 0xFF) + 0x300;
                } else if (t < 0xD7A) {
                    if (screenNoiseLevel < 0x800) {
                        screenNoiseLevel += 8;
                    }
                } else if (t < 0xDD4) {
                    if (screenNoiseLevel < 0x800) {
                        screenNoiseLevel += 0x10;
                    }
                } else if (t < 0xE88) {
                    screenNoiseLevel = -0x800;
                } else if (t < 0xF3C) {
                    if (screenNoiseLevel < 0) {
                        screenNoiseLevel += 0x10;
                    }
                }
                stageScene->packetCursor = drawScreenNoise(stageScene->activeOrderingTable + 1, stageScene->packetCursor, screenNoiseLevel);
            }
#endif
            if (CURRENT_MISSION == 0x2A) {
                s32 y = sceneObjectSlots[0]->position.vy;
                s32 t = stageScene->sceneTicks & 0x1F;
                if (y >= 0 && t == 0) {
                    applyPlayerHazardDamage();
                }
                if (y > 0x1387FFF && t == 0x10) {
                    applyPlayerHazardDamage();
                }
                if (y > 0x1F3FFFF && (t == 8 || t == 0x18)) {
                    applyPlayerHazardDamage();
                }
            }
            missionPhaseState->eventFlags &= ~4;
            if (CURRENT_MISSION == 0x17 && stageScene->sceneArgument == 0) {
                SceneObject *o = sceneObjectSlots[0];
                VECTOR *pos = &o->position;
                if (abs(o->position.vx) <= 0x946FFFF && abs(pos->vz) <= 0x946FFFF && pos->vy > -0x3C00000) {
                    missionPhaseState->eventFlags |= 4;
                }
            }
            if (CURRENT_MISSION == 0x37) {
                if (gameDisplayState->difficulty == 0) {
                    if (sceneObjectSlots[0]->position.vz > 0x11D28000) {
                        runMissionScript(missionScriptState->eventScripts[1]);
                    }
                } else {
                    if (sceneObjectSlots[0]->position.vz > 0x343F0000) {
                        runMissionScript(missionScriptState->eventScripts[0]);
                    }
                }
            }
        }
    }
    if (mode == 0x800) {
        if (~gameDisplayState->flags & 0x20000000) {
            if (missionPhaseState->timerMode == 0) {
                missionPhaseState->timerFrames = missionPhaseState->frames.word;
            } else if (missionPhaseState->timerMode == 1) {
                if (missionPhaseState->timerFrames > 0) {
                    missionPhaseState->timerFrames--;
                } else {
                    missionPhaseState->timerFrames = 0;
                }
            } else {
                missionPhaseState->timerFrames = 0;
            }
        }
    }
    if (stageScene->sceneState & 0x102C0E) {
        updateRadioCueQueue();
    }
}

s32 calculateMissionRank(void)
{
    MissionPhaseState *p = missionPhaseState;
    s32 k = p->rankMode;
    s32 a;
    if (k == 0xFF) {
        return 5;
    }
    if (k == 0) {
        return 4;
    }
    if (k == 1) {
        if (p->rankPenaltyLimit < p->color3PenaltyCount + p->secondGoalCount) {
            return 3;
        }
        a = p->playerScore + p->opponentScore;
        if (a < p->rankTwoScore) {
            return 3;
        }
        if (a < p->rankOneScore) {
            return 2;
        }
        return 1;
    }
    if (k == 2) {
        a = p->frames.word;
        if (a < p->rankOneThreshold) {
            return 1;
        }
        if (a < p->rankTwoThreshold) {
            return 2;
        }
        return 3;
    }
    if (k == 4) {
        a = p->points;
        if (a >= p->rankOneThreshold) {
            return 1;
        }
        if (a >= p->rankTwoThreshold) {
            return 2;
        }
        return 3;
    }
    /* Other modes branch to the shared return with v0 still holding 4.
       The C path falls through. A host must handle these modes explicitly. */
}

PrimaryObjectDef *primaryObjectDefs;
PrimaryFlightProfile *primaryFlightProfiles;
SecondaryMotionProfile *secondaryMotionProfiles;
s16 scriptSavedHitPoints;
extern PrimaryFlightProfile scriptActorPreset1;
extern PrimaryFlightProfile scriptActorPreset2;
void queueDelayedSound(s32, s32);
void setStripMovesEnabled(int);
void resetPlayerFlightAtPose(ObjectPose *);
void enableMissionObjectLink(s32);
void disableMissionObjectLink(s32);
short readMissionScriptS16(char *p);
void queueRadioCue(s32 cueId, s32 delay);
u8 *runMissionClockBranch(u8 *cursor, s32 currentFrame);
u8 *runMissionPointsBranch(u8 *cursor);
u8 *runMissionCounterBranch(u8 *cursor);
u8 *runMissionSecondGoalAtMostBranch(u8 *cursor);
u8 *runMissionFirstGoalAtLeastBranch(u8 *cursor);
u8 *runMissionMode7ResultBranch(u8 *cursor);
u8 *runMissionPlayerLeadBranch(u8 *cursor);
u8 *runMissionLastRankBranch(u8 *cursor);
u8 *runMissionRandomBitBranch(u8 *cursor);
u8 *runMissionObjectHpBranch(u8 *cursor);
u8 *runMissionSceneArgBranch(u8 *cursor);
u8 *runMissionDifficultyBranch(u8 *cursor);

#ifndef REGION_INTERNATIONAL
/* The two Japanese display bytes written by the mission interpreter. */
typedef struct { char pad0[0x3BD]; u8 nextMissionSlot; char pad3BE[0x598]; u8 debriefMediaVariant; } MissionBranchView;
#endif

#ifdef REGION_INTERNATIONAL
u8 *runMissionRankSetBranch(u8 *);
u8 *runMissionMenuFlagBranch(u8 *);
#endif

u8 *runMissionScript(u8 *p)
{
    u8 op;
    s32 a;
    s32 i;
    SceneObject *o;
    s16 v;
    u8 n;
    u8 b;
    ObjectPose pose;

    while ((op = *p) != 0) {
        p++;
        switch (op) {
        case 0x00:
            return p;
        case 0x01:
            missionPhaseState->route = *p++;
            if (stageScene->sceneState == 4) {
                requestSceneChange(8, missionPhaseState->interludeArg);
                gameDisplayState->flags |= 0x10000000;
                if (missionPhaseState->route != 0) {
                    requestStreamFadeOut(0);
                }
            } else if (stageScene->sceneState == 0) {
                dispatchNextMissionScene();
                stageScene->flags &= 0xDFFFFFFF;
            }
            break;
        case 0x02:
            missionPhaseState->movieSlot = *p++;
            break;
        case 0x03:
            missionPhaseState->nextPhase = *p++;
            break;
        case 0x04:
            missionPhaseState->guidanceVariant = *p++;
            break;
        case 0x05:
            missionPhaseState->streamSlot = *p++;
            break;
        case 0x06:
            if (*p == 0) {
                missionPhaseState->interludeArg = 0;
            } else if (*p == 1) {
                missionPhaseState->interludeArg = 1;
            } else if (*p == 2) {
                missionPhaseState->interludeArg = 2;
            } else if (*p == 3) {
                missionPhaseState->interludeArg = 8;
            } else if (*p == 4) {
                missionPhaseState->interludeArg = 4;
            } else if (*p == 5) {
                missionPhaseState->interludeArg = 0x10;
            } else if (*p == 6) {
                missionPhaseState->interludeArg = 0x20;
            } else if (*p == 7) {
                missionPhaseState->interludeArg = 0x40;
            }
            p++;
            break;
        case 0x07:
            missionPhaseState->pendingFlags |= 4;
            missionPhaseState->route = 9;
            break;
        case 0x08:
            missionPhaseState->route = 9;
#ifdef REGION_INTERNATIONAL
            gameDisplayState->replay.nextMissionSlot = *p++;
#else
            ((MissionBranchView *)gameDisplayState)->nextMissionSlot = *p++;
#endif
            break;
        case 0x09:
            missionPhaseState->pendingFlags |= 1;
            break;
        case 0x0A:
#ifdef REGION_INTERNATIONAL
            gameDisplayState->resultTextGroup = *p++;
#else
            ((MissionBranchView *)gameDisplayState)->debriefMediaVariant = *p++;
#endif
            break;
        case 0x0B:
            p = runMissionClockBranch(p, missionPhaseState->phaseFrame);
            break;
        case 0x0C:
            p = runMissionPointsBranch(p);
            break;
        case 0x0D:
            p = runMissionCounterBranch(p);
            break;
        case 0x0E:
            p = runMissionSecondGoalAtMostBranch(p);
            break;
        case 0x0F:
            p = runMissionFirstGoalAtLeastBranch(p);
            break;
        case 0x10:
            p = runMissionMode7ResultBranch(p);
            break;
        case 0x11:
            p = runMissionPlayerLeadBranch(p);
            break;
        case 0x12:
            p = runMissionLastRankBranch(p);
            break;
        case 0x13:
            p = runMissionRandomBitBranch(p);
            break;
        case 0x14:
            p = runMissionObjectHpBranch(p);
            break;
        case 0x15:
            a = *p++;
            if ((u8)a < 0x20) {
                enablePrimaryObjectModel((u8)a);
                activatePrimaryObject((u8)a);
            } else {
                enableSecondaryObjectModel((u8)a - 0x20);
                activateSecondaryObject((u8)a - 0x20);
            }
            break;
        case 0x16:
            a = *p++;
            sceneObjectSlots[(u8)a]->flags &= ~0x4000;
            if ((u8)a < 0x20) {
                sceneObjectSlots[(u8)a]->flags &= 0xFFFEFFFF;
            }
            break;
        case 0x17:
        case 0x19:
            p++;
            break;
        case 0x18:
            a = *p++;
            o = sceneObjectSlots[(u8)a];
            {
            s16 w = readMissionScriptS16((char *)p);
            if (w == -1) {
                if ((u8)a < 0x20) {
                    o->hitPoints = primaryObjectBindings[(u8)a].kindParams->initialHitPoints;
                } else {
                    o->hitPoints = secondaryObjectBindings[(u8)a - 0x20].kindParams->initialHitPoints;
                }
            } else if (w == -2) {
                o->hitPoints = scriptSavedHitPoints;
            } else if (w == -3) {
                scriptSavedHitPoints = o->hitPoints;
                p += 2;
                break;
            } else {
                o->hitPoints = w;
            }
            }
            p += 2;
            break;
        case 0x1A:
            objectSlotFlags[*p++] |= 0x20000;
            break;
        case 0x1B:
            a = *p++;
            if (*p == 1) {
                objectSlotFlags[(u8)a] |= 0x100;
                sceneObjectSlots[(u8)a]->flags &= ~0x1C0;
                sceneObjectSlots[(u8)a]->flags |= 0x80;
                targetMarkerSlots[(u8)a]->iconKind = 1;
                radarBlips[(u8)a].color = 1;
                objectSlotFlags[(u8)a] &= ~0x200;
            } else if (*p == 0) {
                objectSlotFlags[(u8)a] &= ~0x100;
                targetMarkerSlots[(u8)a]->iconKind = 0;
                radarBlips[(u8)a].color = 0;
            }
            p++;
            break;
        case 0x1C:
            a = *p++;
            if (*p == 1) {
                objectSlotFlags[(u8)a] |= 0x200;
                sceneObjectSlots[(u8)a]->flags &= ~0x1C0;
                sceneObjectSlots[(u8)a]->flags |= 0x40;
                targetMarkerSlots[(u8)a]->iconKind = 3;
                radarBlips[(u8)a].color = 2;
                objectSlotFlags[(u8)a] &= ~0x100;
                if ((u8)a == sharedHudState.targetSlot) {
                    sharedHudState.targetSlot = detachObjectLink(0);
                }
            } else if (*p == 0) {
                objectSlotFlags[(u8)a] &= ~0x200;
                targetMarkerSlots[(u8)a]->iconKind = 0;
                radarBlips[(u8)a].color = 0;
            }
            p++;
            break;
        case 0x1D:
            a = *p++;
            if (*p & 2) {
                objectSlotFlags[a] |= 0x4000;
            } else {
                objectSlotFlags[a] &= ~0x4000;
            }
            if (*p & 1) {
                objectSlotFlags[a] |= 0x8000;
            } else {
                objectSlotFlags[a] &= ~0x8000;
            }
            p++;
            if (sharedHudState.targetSlot == a) {
                sharedHudState.targetSlot = 0xFF;
                detachObjectLink(0);
                attachObjectLink(0, 0xFF);
            }
            break;
        case 0x1E:
            p += 2;
            break;
        case 0x1F:
            a = *p++;
            objectControllers[(u8)a].taskId = 0xFF;
            primaryObjectBindings[(u8)a].stepIndex = *p++ - 1;
            break;
        case 0x20:
            {
                s32 j = *p++;
                s32 k = *p++;
                secondaryObjectBindings[j].movementParams = &secondaryMotionProfiles[k];
            }
            break;
        case 0x21:
            a = *p++;
            if (*p == 1) {
                primaryObjectBindings[a].flightParams = &scriptActorPreset1;
            } else if (*p == 2) {
                primaryObjectBindings[a].flightParams = &scriptActorPreset2;
            } else {
                primaryObjectBindings[(u8)a].flightParams = &primaryFlightProfiles[primaryObjectDefs[(u8)a].flightProfileIndex];
            }
            p++;
            break;
        case 0x22:
            a = *p++;
            if (*p == 1) {
                objectSlotFlags[a] |= 0x1000;
            } else {
                objectSlotFlags[a] &= ~0x1000;
            }
            p++;
            break;
        case 0x23:
            a = *p++;
            if (*p == 1) {
                objectSlotFlags[a] |= 0x2000;
            } else {
                objectSlotFlags[a] &= ~0x2000;
            }
            p++;
            break;
        case 0x24:
            {
                s32 b = *p++;
                if (*p == 1) {
                    p++;
                    enableMissionObjectLink(b);
                } else {
                    p++;
                    disableMissionObjectLink(b);
                }
            }
            break;
        case 0x25:
            a = *p++;
            pose.position.vx = readMissionScriptS32(p) << 12;
            p += 4;
            pose.position.vy = readMissionScriptS32(p) << 12;
            p += 4;
            pose.position.vz = readMissionScriptS32(p) << 12;
            p += 4;
            pose.rotation.vx = readMissionScriptS16((char *)p);
            p += 2;
            pose.rotation.vy = readMissionScriptS16((char *)p);
            p += 2;
            pose.rotation.vz = readMissionScriptS16((char *)p);
            p += 2;
            if ((u8)a == 0) {
                resetPlayerFlightAtPose(&pose);
            } else {
                *(ObjectPose *)&sceneObjectSlots[(u8)a]->position = pose;
            }
            break;
        case 0x29:
            n = *p++;
            v = readMissionScriptS16((char *)p);
            p += 2;
            queueRadioCue(n, v);
            break;
        case 0x2A:
            {
                u8 c;
                b = *p++;
                c = *p++;
                queueDelayedSound(b, c);
            }
            break;
        case 0x2B:
            b = *p++;
            for (i = 0; i < b; i++) {
                u8 c;
                u8 d;
                c = *p++;
                d = *p++;
                queueDelayedSound(c, d);
            }
            break;
        case 0x2D:
            missionPhaseState->firstGoalTarget = *p++;
            break;
        case 0x2E:
            missionPhaseState->firstGoalCount = 0;
            break;
        case 0x2F:
            missionPhaseState->secondGoalTarget = *p++;
            break;
        case 0x30:
            missionPhaseState->secondGoalCount = 0;
            break;
        case 0x31:
            missionPhaseState->scriptCounter++;
            break;
        case 0x32:
            missionPhaseState->scriptCounter = 0;
            break;
        case 0x33:
            selectDisplayMessage(missionPhaseState->messageId);
            break;
        case 0x34:
            missionPhaseState->messageId = *p++;
            break;
        case 0x35:
            missionPhaseState->firstGoalCount <<= 1;
            break;
        case 0x36:
            missionPhaseState->trackListIndex = *p++;
            break;
        case 0x37:
            selectMissionTrackList(missionPhaseState->trackListIndex);
            break;
        case 0x38:
            selectMissionTrackList(*p);
            p++;
            break;
        case 0x39:
            missionPhaseState->timerMode = *p++;
            break;
        case 0x3A:
            missionPhaseState->timerFrames = readMissionScriptS16((char *)p);
            p += 2;
            break;
        case 0x3B:
            setStripMovesEnabled(1);
            break;
        case 0x3C:
            p = runMissionClockBranch(p, missionPhaseState->frames.word);
            break;
        case 0x3D:
            p = runMissionSceneArgBranch(p);
            break;
        case 0x3E:
            p = runMissionDifficultyBranch(p);
            break;
        case 0x46:
            missionPhaseState->pendingFlags |= 2;
            missionPhaseState->transitionCue = *p++;
            break;
        case 0x47:
            p++;
            missionPhaseState->pendingFlags |= 4;
            break;
        case 0x48:
            missionPhaseState->blendMode = *p++;
            missionPhaseState->blendDuration = readMissionScriptS16((char *)p);
            p += 2;
            break;
        case 0x49:
            missionPhaseState->blendActive = 1;
            missionPhaseState->blendFrame = 0;
            break;
        case 0x4A:
            missionPhaseState->rankMode = *p++;
            missionPhaseState->rankOneScore = *p++;
            missionPhaseState->rankTwoScore = *p++;
            missionPhaseState->rankPenaltyLimit = *p++;
            break;
        case 0x4B:
            v = readMissionScriptS16((char *)p);
            p += 2;
            missionPhaseState->points += v;
            break;
        case 0x4C:
            missionPhaseState->rankMode = *p++;
            missionPhaseState->rankOneThreshold = readMissionScriptS16((char *)p);
            p += 2;
            missionPhaseState->rankTwoThreshold = readMissionScriptS16((char *)p);
            p += 2;
            break;
#ifdef REGION_INTERNATIONAL
        case 0x4D:
            p = runMissionRankSetBranch(p);
            break;
        case 0x4E:
            if (~gameDisplayState->menuModeFlags & 0x10)
                gameDisplayState->menuModeFlags |= 8;
            break;
        case 0x4F:
            p = runMissionMenuFlagBranch(p);
            break;
#endif
        }
    }
    return p;
}

u8 *runMissionClockBranch(u8 *cursor, s32 currentFrame)
{
    s32 v = readMissionScriptS32(cursor);
    u8 *end;
    cursor += 4;
    end = cursor + *cursor;
    cursor++;
    if (v >= currentFrame) {
        runMissionScript(cursor + 1);
    } else {
        runMissionScript(cursor + *cursor);
    }
    return end;
}

u8 *runMissionPointsBranch(u8 *cursor)
{
    s32 v = readMissionScriptS32(cursor);
    u8 *end;
    cursor += 4;
    end = cursor + *cursor;
    cursor++;
    if (missionPhaseState->points >= v) {
        runMissionScript(cursor + 1);
    } else {
        runMissionScript(cursor + *cursor);
    }
    return end;
}

u8 *runMissionCounterBranch(u8 *cursor)
{
    s32 a = *cursor++;
    u8 *end = cursor + *cursor;
    cursor++;
    if (missionPhaseState->scriptCounter >= a) {
        runMissionScript(cursor + 1);
    } else {
        runMissionScript(cursor + *cursor);
    }
    return end;
}

u8 *runMissionSecondGoalAtMostBranch(u8 *cursor)
{
    s32 a = *cursor++;
    u8 *end = cursor + *cursor;
    cursor++;
    if (a >= missionPhaseState->secondGoalCount) {
        runMissionScript(cursor + 1);
    } else {
        runMissionScript(cursor + *cursor);
    }
    return end;
}

u8 *runMissionFirstGoalAtLeastBranch(u8 *cursor)
{
    s32 a = *cursor++;
    u8 *end = cursor + *cursor;
    cursor++;
    if (missionPhaseState->firstGoalCount >= a) {
        runMissionScript(cursor + 1);
    } else {
        runMissionScript(cursor + *cursor);
    }
    return end;
}

u8 *runMissionMode7ResultBranch(u8 *cursor)
{
    u8 *end;
    readMissionScriptS32(cursor);
    cursor += 4;
    end = cursor + *cursor;
    cursor++;
    if (missionPhaseState->mode7Result == 1) {
        runMissionScript(cursor + 1);
    } else {
        runMissionScript(cursor + *cursor);
    }
    return end;
}

u8 *runMissionPlayerLeadBranch(u8 *cursor)
{
    u8 *end = cursor + *cursor;
    cursor++;
    if (missionPhaseState->playerScore > missionPhaseState->opponentScore) {
        runMissionScript(cursor + 1);
    } else {
        runMissionScript(cursor + *cursor);
    }
    return end;
}

u8 *runMissionLastRankBranch(u8 *cursor)
{
    u8 a = *cursor++;
    u8 *end = cursor + *cursor;
    cursor++;
#ifdef REGION_INTERNATIONAL
    if (gameDisplayState->missionRanks[a] != 0) {
#else
    if (gameDisplayState->menuRecordBlock.lastRank[a] != 0) {
#endif
        runMissionScript(cursor + 1);
    } else {
        runMissionScript(cursor + *cursor);
    }
    return end;
}

u8 *runMissionRandomBitBranch(u8 *cursor)
{
    u8 *end = cursor + *cursor;
    cursor++;
    if (rand() & 1) {
        runMissionScript(cursor + 1);
    } else {
        runMissionScript(cursor + *cursor);
    }
    return end;
}

u8 *runMissionObjectHpBranch(u8 *cursor)
{
    s32 a = *cursor++; s32 b = *cursor++;
    u8 *end = cursor + *cursor;
    cursor++;
    if (sceneObjectSlots[a]->hitPoints >= b) {
        runMissionScript(cursor + 1);
    } else {
        runMissionScript(cursor + *cursor);
    }
    return end;
}

u8 *runMissionSceneArgBranch(u8 *cursor)
{
    s32 a = *cursor++;
    u8 *end = cursor + *cursor;
    cursor++;
    if (a == (u8)stageScene->sceneArgument) {
        runMissionScript(cursor + 1);
    } else {
        runMissionScript(cursor + *cursor);
    }
    return end;
}

u8 *runMissionDifficultyBranch(u8 *cursor)
{
    s32 a = *cursor++;
    u8 *end = cursor + *cursor;
    cursor++;
    if (a == (u8)gameDisplayState->difficulty) {
        runMissionScript(cursor + 1);
    } else {
        runMissionScript(cursor + *cursor);
    }
    return end;
}

#ifdef REGION_INTERNATIONAL
u8 *runMissionRankSetBranch(u8 *p)
{
    u8 *end = p + *p;
    u8 ok = 1;
    int i;
    p++;
    for (i = 1; i < 35; i++) {
        if ((u32)(gameDisplayState->missionRanks[i] - 1) >= 2) {
            ok = 0;
            break;
        }
    }
    if ((u8)(calculateMissionRank() - 1) >= 2)
        ok = 0;
    if (ok)
        runMissionScript(p + 1);
    else
        runMissionScript(p + *p);
    return end;
}

u8 *runMissionMenuFlagBranch(u8 *p)
{
    u8 *end = p + *p;
    p++;
    if (gameDisplayState->menuModeFlags & 0x10)
        runMissionScript(p + 1);
    else
        runMissionScript(p + *p);
    return end;
}
#endif

short readMissionScriptS16(char *p)
{
    return (short)((unsigned char)p[0] | ((unsigned char)p[1] << 8));
}

s32 readMissionScriptS32(u8 *p)
{
    s32 v;
    v = *p++;
    v |= *p++ << 8;
    v |= *p++ << 16;
    v |= *p << 24;
    return v;
}

#ifndef REGION_INTERNATIONAL
void initRadioCueQueue(void)
{
    s32 i;
    s32 *q = (s32 *)((char *)missionBlock + missionBlock->radioCuesOffset);
    radioCueCount = *q;
    radioCueDirectory = (RadioCueEntry *)(q + 1);
    radioCueSteps = (RadioCueStep *)(radioCueDirectory + radioCueCount);
    radioCueQueue = allocResidentBytes(0x18);
    radioCueQueue->activeCue = 0xFF;
    for (i = 0; i < 4; i++) {
        radioCueQueue->queuedCue[i] = 0xFF;
        radioCueQueue->delay[i] = 0;
        radioCueQueue->elapsed[i] = 0;
    }
    initRadioScriptState();
    radioCueState = RADIO_IDLE;
}
#else
#include "ace3/caption_types.h"
CaptionRange *captionRanges;
CaptionStep *captionSteps;
u8 *captionText;
int activeCaption, captionIndex, captionElapsed, captionStep;

void initRadioCueQueue(void)
{
    s32 i;
    s32 *base = (s32 *)((u8 *)missionBlock + missionBlock->radioCuesOffset);
    s32 *q = (s32 *)((u8 *)base + base[gameDisplayState->languageId]);
    s32 *offsets;
    int rangeOffset;

    /* Skip the language block header. All three offsets use this origin. */
    offsets = q + 1;
    rangeOffset = offsets[0];
    activeCaption = -1;
    captionStep = 0;
    captionIndex = 0;
    captionElapsed = 0;
    captionRanges = (CaptionRange *)((u8 *)offsets + rangeOffset);
    captionSteps = (CaptionStep *)((u8 *)offsets + offsets[1]);
    captionText = (u8 *)offsets + offsets[2];
    radioCueQueue = allocResidentBytes(0x18);
    radioCueQueue->activeCue = 0xFF;
    for (i = 0; i < 4; i++) {
        radioCueQueue->queuedCue[i] = 0xFF;
        radioCueQueue->delay[i] = 0;
        radioCueQueue->elapsed[i] = 0;
    }
    radioCueState = RADIO_IDLE;
}
#endif

void queueRadioCue(s32 cueId, s32 delay)
{
    s32 i;
    for (i = 0; i < 4; i++) {
        if (radioCueQueue->queuedCue[i] == 0xFF) {
            radioCueQueue->queuedCue[i] = cueId;
            radioCueQueue->delay[i] = delay;
            radioCueQueue->elapsed[i] = 0;
            return;
        }
    }
}

#ifdef REGION_INTERNATIONAL
void selectRadioCaption(int id)
{
    activeCaption = id;
    captionIndex = 0;
    captionElapsed = 0;
}

int advanceRadioCaption(void)
{
    CaptionRange *r;
    int id = activeCaption;
    unsigned long address;

    if (id == -1)
        return 0;
    /* On PSX the byte offset is the first operand of the address add. */
    address = id * sizeof(*r);
    address += (unsigned long)captionRanges;
    r = (CaptionRange *)address;
    captionStep = r->first + captionIndex;
    if (captionElapsed == captionSteps[captionStep].ticks) {
        captionElapsed = 0;
        if (++captionIndex >= r->count) {
            captionStep = 0;
            captionIndex = 0;
            activeCaption = -1;
        }
    } else {
        captionElapsed++;
    }
    return 0;
}

u_long *drawRadioCaption(u_long *ot, u_long *p)
{
    if (activeCaption == -1)
        return p;
    captionStep = captionRanges[activeCaption].first + captionIndex;
    setCaptionColor(0, 115, 0);
    setCaptionPosition(132, 18);
    return emitCaptionText(ot, p, captionText + captionSteps[captionStep].offset);
}

u_long *stepRadioCaption(u_long *ot, u_long *p)
{
    advanceRadioCaption();
    return drawRadioCaption(ot, p);
}

int isRadioCaptionActive(void)
{
    return activeCaption != -1;
}
#endif

#ifndef REGION_INTERNATIONAL
void updateRadioCueQueue(void)
{
    s32 i;
    s32 k;
    s32 a;
    s32 b;
    if (~gameDisplayState->flags & 0x20000000) {
        for (i = 0; i < 4; i++) {
            k = radioCueQueue->queuedCue[i];
            if (k != 0xFF) {
                if (radioCueQueue->elapsed[i] == radioCueQueue->delay[i]) {
                    if (radioCueQueue->activeCue == 0xFF) {
                        if (gameDisplayState->inputPanelEnabled == 1) {
                            requestPanelOpen();
                            if (getPanelTransitionState() != 2) {
                                radioCueState = RADIO_WAIT_PANEL;
                                continue;
                            }
                        }
                        if (radioCueDirectory[k].kind == 0) {
                            startRadioStream(radioCueDirectory[k].streamIndex);
                        } else {
                            setRadioScript(&radioCueSteps[radioCueDirectory[k].firstStepIndex]);
                        }
                        gameDisplayState->flags |= 0x10000000;
                        radioCueQueue->activeCue = k;
                        radioCueQueue->queuedCue[i] = 0xFF;
                    }
                } else if (~gameDisplayState->flags & 0x20000000) {
                    radioCueQueue->elapsed[i]++;
                }
            }
        }
    }
    a = updateRadioStream();
    b = updateRadioScript();
    if (a == 0 && b == 0 && hasHeldInputSprites() == 0 && radioCueState != RADIO_WAIT_PANEL) {
        if (radioCueState != RADIO_IDLE && (stageScene->sceneState & 4)) {
            gameDisplayState->flags &= ~0x10000000;
        }
        radioCueState = RADIO_IDLE;
        radioCueQueue->activeCue = 0xFF;
    }
    if (radioCueQueue->activeCue == 0xFF && inputPortraitCode != 0) {
        inputPortraitCode = 0;
        hidePanelPortrait(1);
    }
    if (gameDisplayState->inputPanelEnabled == 1) {
        if (radioCueQueue->activeCue != 0xFF) {
            requestPanelOpen();
        } else {
            requestPanelClose();
        }
    }
}
#else
void updateRadioCueQueue(void)
{
    s32 i;
    s32 k;
    if (~gameDisplayState->flags & 0x20000000) {
        for (i = 0; i < 4; i++) {
            k = radioCueQueue->queuedCue[i];
            if (k != 0xFF) {
                if (radioCueQueue->elapsed[i] == radioCueQueue->delay[i]) {
                    if (radioCueQueue->activeCue == 0xFF) {
                        if (gameDisplayState->inputPanelEnabled == 1) {
                            requestPanelOpen();
                            if (getPanelTransitionState() != 2) {
                                radioCueState = RADIO_WAIT_PANEL;
                                continue;
                            }
                            /* International shows the selected caption in the panel. */
                            selectRadioCaption(k);
                            radioCueState = RADIO_STREAM;
                            gameDisplayState->flags |= 0x10000000;
                            radioCueQueue->activeCue = k;
                        }
                        radioCueQueue->queuedCue[i] = 0xFF;
                    }
                } else if (~gameDisplayState->flags & 0x20000000) {
                    radioCueQueue->elapsed[i]++;
                }
            }
        }
    }
    advanceRadioCaption();
    if (!isRadioCaptionActive() && radioCueState != RADIO_WAIT_PANEL) {
        if (radioCueState != RADIO_IDLE && (stageScene->sceneState & 4)) {
            gameDisplayState->flags &= ~0x10000000;
        }
        radioCueState = RADIO_IDLE;
        radioCueQueue->activeCue = 0xFF;
    }
    if (radioCueQueue->activeCue == 0xFF) {
        hidePanelPortrait(1);
    }
    if (gameDisplayState->inputPanelEnabled == 1) {
        if (radioCueQueue->activeCue != 0xFF) {
            requestPanelOpen();
        } else {
            requestPanelClose();
        }
    }
}
#endif

s32 getRadioCueState(void)
{
    return radioCueState;
}

s32 cancelRadioCues(void)
{
    s32 i;
#ifdef REGION_INTERNATIONAL
    activeCaption = -1;
    captionStep = 0;
    captionIndex = 0;
    captionElapsed = 0;
#else
    if (radioCueState == RADIO_STREAM) {
        requestStreamFadeOut(0);
    } else if (radioCueState == RADIO_SCRIPT) {
        if (radioScriptState->voiceSlot != 0xFF) {
            requestGameVoiceKeyOff(radioScriptState->voiceSlot);
        }
        setRadioScript(0);
    } else
#endif
    if (radioCueState == RADIO_WAIT_PANEL) {
        radioCueState = RADIO_IDLE;
        requestPanelClose();
    }
    hidePanelPortrait(0);
    radioCueQueue->activeCue = 0xFF;
    for (i = 0; i < 4; i++) {
        radioCueQueue->queuedCue[i] = 0xFF;
        radioCueQueue->delay[i] = 0;
        radioCueQueue->elapsed[i] = 0;
    }
    return 0;
}

#ifndef REGION_INTERNATIONAL
void startRadioStream(s32 cueId)
{
    radioCueState = RADIO_STREAM;
    radioStreamPhase = 2;
    queueMissionCueStream(gameDisplayState->missionSlot, cueId);
    setInputSpriteLayout(0, 0, 0);
}

s32 updateRadioStream(void)
{
    if (radioStreamPhase == 2) {
        if (gameDisplayState->inputPanelEnabled == 1) {
            setPanelPortrait(inputPortraitCode, 0x52, 0x1E);
        } else {
            setPanelPortrait(inputPortraitCode, 0x10C, 0x1E);
        }
        return 1;
    }
    if (radioStreamPhase == 1) {
        radioStreamPhase = 0;
        setInputSpriteLayout(0xFF, 0, 0);
        if (stageScene->sceneState == 4) {
            selectMissionTrackList(missionPhaseState->trackListIndex);
        }
        hidePanelPortrait(1);
    }
    return 0;
}

void initRadioScriptState(void)
{
    radioScriptState = allocResidentBytes(0x10);
    setRadioScript(0);
}

void setRadioScript(RadioCueStep *nextStep)
{
    radioScriptState->nextStep = nextStep;
    radioScriptState->frame = 0;
    radioScriptState->sampleId = radioScriptState->voiceSlot = 0xFF;
    radioScriptState->firstSpriteCode = radioScriptState->secondSpriteCode = 0;
    radioCueState = RADIO_SCRIPT;
    radioScriptState->portraitCode = 0;
    setInputSpriteLayout(0, 0, 0);
}

s32 updateRadioScript(void)
{
    RadioCueStep *r = radioScriptState->nextStep;
    if (r == 0) {
        if (radioScriptState->voiceSlot != 0xFF && getGameVoiceState(radioScriptState->voiceSlot) == 0) {
            setInputSpriteLayout(0xFF, 0, 0);
            radioScriptState->voiceSlot = 0xFF;
            hidePanelPortrait(1);
        }
        return 0;
    }
    if (r->frame == radioScriptState->frame) {
        do {
            u8 op = r->opcode;
            if (op == 0) {
                radioScriptState->sampleId = r->operand;
                radioScriptState->voiceSlot = playGameSample(r->operand);
            } else if (op == 1 || op == 2) {
                RadioScriptState *d = radioScriptState; /* FAKE(var): loads the pointer ahead of the index */
                (&d->voiceSlot)[r->opcode] = r->operand;
            } else if (op == 4) {
                inputPortraitCode = r->operand;
                if (gameDisplayState->inputPanelEnabled == 1) {
                    setPanelPortrait(inputPortraitCode, 0x52, 0x1E);
                } else {
                    setPanelPortrait(inputPortraitCode, 0x10C, 0x1E);
                }
                radioScriptState->portraitCode = r->operand;
            }
            r++;
            radioScriptState->nextStep = r;
            if (r->frame == -1) {
                radioScriptState->nextStep = 0;
                break;
            }
        } while (r->frame == radioScriptState->frame);
    }
    inputSpriteCodes.firstSpriteCode = radioScriptState->firstSpriteCode;
    inputSpriteCodes.secondSpriteCode = radioScriptState->secondSpriteCode;
    inputSpriteCodes.f2 = 0;
    if (radioScriptState->nextStep != 0) {
        radioScriptState->frame++;
        if (r->frame < radioScriptState->frame) {
            radioScriptState->nextStep = 0;
        }
    }
    return 1;
}
#endif

int missionTrackIndex(int mission)
{
    return missionTrackIndices[mission];
}

s32 selectMissionTrackList(s32 listIndex)
{
    if (listIndex == 0xFF) {
        requestStreamFadeOut(0);
        return 0xFF;
    }
    if ((missionTrackLists[listIndex]->id & 0x7FF) != (getActiveStreamId() & 0x7FF)) {
        requestStreamFadeOut(0);
        enqueueStreamTrackList(missionTrackLists[listIndex], 0, 0);
    }
    return listIndex;
}

#ifndef REGION_USA
void queueSinglePlayTrack(void)
{
    requestStreamFadeOut(0);
    enqueueStreamTrackList(&singlePlayTrack, 0, 0);
}
#endif

void onRadioStreamComplete(s32 result)
{
    radioStreamPhase = 1;
}

s32 queueMissionCueStream(s32 missionSlot, s32 cueIndex)
{
#ifdef REGION_INTERNATIONAL
    return 0xFF;
#else
    requestStreamFadeOut(0);
    if (cueIndex != 0xFF) {
        Track *p = missionCueLists[missionSlot];
        enqueueStreamTrackList(&p[cueIndex], 1, onRadioStreamComplete);
        return cueIndex;
    }
#endif
}
