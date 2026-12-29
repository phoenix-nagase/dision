#ifndef STRUCTS_H
#define STRUCTS_H

/* Structures several programs share. */

#include "region.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"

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
    char pad54[0x48];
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

/* Scene drawing scratch at 0x1F800000. The packet writers also use a PartDraw view. */
typedef struct {
    u_long *orderingTable;
    u_long *outputCursor;
    s32 polygonList;
    void *lodShift;
    void *blendScratchStart;
    VECTOR f14;
    char pad24[0x3D0];
    s16 sceneTicksLow;
} SceneDrawScratch;

#if defined(__clang__) && defined(__mips__)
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
_Static_assert(sizeof(SVECTOR) == 8, "rotation");
_Static_assert(__builtin_offsetof(SceneDrawScratch, sceneTicksLow) == 0x3F4, "part animation clock");
#endif
/* One entry of a background-music list. */
typedef struct Track {
    s16 id;
    s16 fade;
    s16 time;
    s16 skip;
    struct Track *next;
} Track;

/* Resident menu streams. Overlay 3 always selects record 30. */
typedef struct {
    s16 streamId;
    s16 inputMode, inputSpriteStreamId;
    char pad6[2];
} MenuStreamRecord;

/* The header acquireStreamChunk hands expandMovieFrameVlc with a frame's data. */
typedef struct {
    u8 sectorState;
    u8 sectorIndex;
    u8 sectorCount;
    char pad3[3];
    u16 chunkKey;
    s16 widthOrFrameCount, frameHeight;
    u8 pictureStateAndType, frameMode, fE, imageBlockIndex;
    u8 entrySlotAndCommand, entryKindFlags, f12;
    /* High nibble gives CLUT flags. Add the low nibble to 15 for
     * picture streams or 7 for credits to find the final block. */
    u8 tileClutAndEndOffset;
    u16 entryStartTick, entryEndTick, entryParams[4];
} StreamSectorHeader;

/* The extra record follows the card icon frames. Europe reserves one frame. */
typedef struct {
    char magic[2];
    u8 iconMode;
    u8 blocks;
    char title[0x40];
    s32 f44[3];
    s16 f50;
    char marker[5];
    u8 f57;
    s32 f58;
    s32 f5C;
    s32 palette[8];
#ifdef REGION_EUR
    s32 frames[1][32];
#else
    s32 frames[3][32];
#endif
    s32 extra[32];
} CardHeader;

typedef struct { u8 id, color; s16 time; u8 x, y, slot, pad; } ReplayEvent;

typedef struct {
    u8 f0, f1;
    union { u16 ticks; s16 signedTicks; } frames;
    u8 mission, nextMissionSlot;
    char pad6[2];
    s16 samples;
    u8 count, rank;
    u8 path[450][2];
    ReplayEvent events[64];
} ReplayData;

/* Six memory card slots and the working copy each hold 0x180 bytes. */
typedef struct {
    int checksum;
    u16 lastFrames[60];
    u8 packedLastRank[30]; /* Two four-bit values per byte. */
    u8 lastDebriefEventCount[60];
    u8 missionCrashes[60];
    u8 difficulty, missionSlot;
    int frames;
    u8 stageEntryId, gunId, primaryWeaponId, alternateWeaponId;
    u8 f11C[100];
} McSaveRecord;

/* The part at 0x95C of what 0x800BCE60 points to. */
typedef struct {
    u8 f0;
    u8 selectedSaveSlot;
    u8 pictureListIndex;
    u8 recordConfirmed;
    char pad4[4];
    s32 reopenFlags;
    s32 saveId;
    s32 menuModeFlags;
    char pad14[1];
    u8 f15;
    char pad16[2];
    u8 stageEntryFlags[0x40];
    u8 stageOptionFlags[0x10];
    u16 bestFrames[4][60];
    u16 lastFrames[60];
    u8 bestRank[4][60];
    u8 lastRank[60];
    u8 detailStatus[80]; /* Two bits per entry on the card. */
    u8 pictureStatus[0xB4];
    s32 lastDebriefEventCount[0x3C];
    s32 missionCrashes[0x3C];
    s32 totalMissionFrames;
    s32 totalDebriefEvents;
    s32 totalCrashes;
} MenuRecordBlock;

/* One decoded controller slot, including the actuator bytes bound to the SDK. */
typedef struct {
    u8 setupDevice, motors, output[6];
    u16 f8, mode;
    u8 device, status;
    u16 held, pressed;
    s16 axes[4];
} PadSample;

#if defined(__clang__)
_Static_assert(sizeof(PadSample) == 26, "input stride");
_Static_assert(__builtin_offsetof(PadSample, output) == 2, "actuator output");
_Static_assert(__builtin_offsetof(PadSample, axes) == 0x12, "input axes");
#endif

typedef struct {
    s32 flags, deviceKind, held;
    s32 pressed, pressedOrRepeat, released;
    u32 analog;
    s32 axis[6]; /* Flight axes, then camera pitch and yaw. */
    u8 motors[2];
    u16 status;
    u8 repeat, holdA, holdB, holdC;
} AxisInput;

enum { PAD_CAMERA_PITCH = 4, PAD_CAMERA_YAW = 5 };

typedef struct { u8 pad[3], sensitivity; } PadValue;
typedef struct {
    PadValue values[4];
    u16 flags;
    u8 axis[6];
} PadOptions;
typedef struct { u16 buttons[32]; PadOptions options; int flags; } PadProfile;

/* Frame positions and command buffers shared by the two movie players. */
typedef struct {
    s32 state;
    u_long *packets[2];
    u_long ot[2][2];
    u_long *cursor;
    u_long *activeOt;
    struct { s16 x, y; } pos[2];
    s16 width;
    s16 height;
    s16 offsetX;
    s16 offsetY;
    s32 streamId;
    s32 rgb24;
    u_long *vramBackup;
    s32 timeout;
} MovieRequest;

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(MovieRequest) == 0x44, "movie allocation");
_Static_assert(__builtin_offsetof(MovieRequest, pos) == 0x24, "movie buffers");
_Static_assert(__builtin_offsetof(MovieRequest, rgb24) == 0x38, "movie format");
#endif

/* What the game program's 0x800BCE60 points to; the overlays read it too. */
typedef struct {
    s32 flags;
    s32 displayBufferIndex;
    /* beginGameFrame selects one buffer and its three ordering table slots. */
    u_long *sceneOrderingTableSlot;  /* slot 1 links the scene or menu */
    u_long *frameOrderingTable;      /* slot 0, drawn last */
    s32 frameOrderingTableTail;      /* address of slot 2, submitted first */
    u_long *framePacketCursor;
    s32 residentArenaBase;
    s32 residentArenaCursor;
    s32 vsyncTick;
    s32 presentationCount;
    s32 frameCounter;
    s32 sceneIndex;
    s32 sceneStep;
    s32 overlay;
    s32 loadedOverlay;
    s32 loadAddress;
    s32 heapStart;
    s32 assetReadPending; /* shared by overlays 1 and 2 */
    u32 beforeDrawSync;
    u32 afterDrawSync;
    PadSample padInput[8];
    AxisInput input;
    PadProfile profiles[6];
    char pad384[8];
#ifdef REGION_INTERNATIONAL
    u32 languageId; /* Stored language ID, remapped from the menu row. */
#endif
    s16 missionSlot;
    s16 stageEntryId;
    s16 savedMissionSlot;
    s16 savedStageEntryId;
    s32 difficulty;
    u8 voiceVolume;
    u8 cdVolume;
    u8 audioFlags;
    char pad39B;
    u8 inputPanelEnabled;
    u8 targetTrackingEnabled;
    u8 hideHud;
    u8 playerCameraChoice;
    s32 returnSceneIndex;
    u8 movieInputReadCount;
    u8 replayCycleMode;
    u8 stageCycleIndex;
    u8 streamInputEnabled;
    u8 menuStreamIndex;
    u8 gunId;
    u8 primaryWeaponId;
    u8 alternateWeaponId;
    s16 f3AC;
    s16 screenEffectFlags;
    s32 pendingState, pendingArgument;
#ifdef REGION_INTERNATIONAL
    /* The menu and replay storage differs from Japan. Only the offsets
     * confirmed by the resident code are named here. */
    ReplayData replay;
    char playerName[12];
    s16 menuEntryMode;
    u8 resultTextGroup;
    u8 transitionFlag; /* Transition flag at 0x95B on International discs. */
    u16 stageCrashCount;
    u8 radarMapDisabled;
    u8 pad95F[3];
    u8 pictureListIndex;
    u8 pad963;
    int menuReopenFlags;
    u8 pad968[8];
    s32 menuModeFlags;
    u8 pad974[0xD50 - 0x974];
    u8 missionRanks[60]; /* The rank-set branch checks slots 1 through 34. */
    int lastDebriefEventCount[60];
    int missionCrashes[60];
    int totalMissionFrames;
    u32 totalDebriefEvents;
    u32 menuCrashTotal;
    u32 savedMissionFrames;
#else
    ReplayData replay;
    char playerName[12];
    s16 menuEntryMode;
    char pad956;
    u8 transitionFlag;
    u16 stageCrashCount;
    u8 radarMapDisabled;
    char pad95B;
    MenuRecordBlock menuRecordBlock;
#endif
    s32 stageIndex;
    s32 stageCountA;
    s32 secondaryRecordCount;
    s32 stageCountB;
    s32 startupWords[12];
} GameDisplayState;

#if defined(__clang__) && defined(__mips__)
_Static_assert(__builtin_offsetof(GameDisplayState, sceneOrderingTableSlot) == 0x8, "sceneOrderingTableSlot");
_Static_assert(__builtin_offsetof(GameDisplayState, frameOrderingTable) == 0xC, "frameOrderingTable");
_Static_assert(__builtin_offsetof(GameDisplayState, frameOrderingTableTail) == 0x10, "frameOrderingTableTail");
_Static_assert(__builtin_offsetof(GameDisplayState, framePacketCursor) == 0x14, "framePacketCursor");
_Static_assert(__builtin_offsetof(GameDisplayState, vsyncTick) == 0x20, "vertical blank clock");
#endif

#if defined(__clang__) && defined(__mips__)
_Static_assert(__builtin_offsetof(McSaveRecord, packedLastRank) == 0x7C, "packed last ranks");
_Static_assert(__builtin_offsetof(McSaveRecord, lastDebriefEventCount) == 0x9A, "bytes after packed ranks");
_Static_assert(__builtin_offsetof(McSaveRecord, difficulty) == 0x112, "saved difficulty");
_Static_assert(sizeof(PadProfile) == 0x5C, "controller profile");
_Static_assert(__builtin_offsetof(GameDisplayState, assetReadPending) == 0x44, "asset read");
_Static_assert(__builtin_offsetof(GameDisplayState, profiles) == 0x15C, "controller profiles");
#ifdef REGION_INTERNATIONAL
_Static_assert(__builtin_offsetof(GameDisplayState, languageId) == 0x38C, "stored language");
_Static_assert(__builtin_offsetof(GameDisplayState, missionSlot) == 0x390, "mission slot");
_Static_assert(__builtin_offsetof(GameDisplayState, gunId) == 0x3AD, "gun");
_Static_assert(__builtin_offsetof(GameDisplayState, primaryWeaponId) == 0x3AE, "primary weapon");
_Static_assert(__builtin_offsetof(GameDisplayState, alternateWeaponId) == 0x3AF, "alternate weapon");
_Static_assert(__builtin_offsetof(GameDisplayState, difficulty) == 0x398, "active difficulty");
_Static_assert(__builtin_offsetof(GameDisplayState, playerName) == 0x94C, "HUD name");
_Static_assert(__builtin_offsetof(GameDisplayState, radarMapDisabled) == 0x95E, "radar map setting");
_Static_assert(__builtin_offsetof(GameDisplayState, menuEntryMode) == 0x958, "menu entry");
_Static_assert(__builtin_offsetof(GameDisplayState, replay) == 0x3BC, "mission result");
_Static_assert(__builtin_offsetof(GameDisplayState, transitionFlag) == 0x95B, "transition flag");
_Static_assert(__builtin_offsetof(GameDisplayState, missionRanks) == 0xD50, "mission ranks");
_Static_assert(__builtin_offsetof(GameDisplayState, stageCrashCount) == 0x95C, "stage crash counter");
_Static_assert(__builtin_offsetof(GameDisplayState, pictureListIndex) == 0x962, "picture list");
_Static_assert(__builtin_offsetof(GameDisplayState, menuModeFlags) == 0x970, "menu mode flags");
_Static_assert(__builtin_offsetof(GameDisplayState, stageIndex) == 0xF7C, "stage index");
_Static_assert(__builtin_offsetof(GameDisplayState, secondaryRecordCount) == 0xF84, "secondary count");
_Static_assert(__builtin_offsetof(GameDisplayState, startupWords) == 0xF8C, "startup words");
_Static_assert(sizeof(GameDisplayState) == 0xFBC, "display state extent");
#else
_Static_assert(__builtin_offsetof(GameDisplayState, missionSlot) == 0x38C, "mission slot");
_Static_assert(__builtin_offsetof(GameDisplayState, gunId) == 0x3A9, "gun");
_Static_assert(__builtin_offsetof(GameDisplayState, primaryWeaponId) == 0x3AA, "primary weapon");
_Static_assert(__builtin_offsetof(GameDisplayState, alternateWeaponId) == 0x3AB, "alternate weapon");
_Static_assert(__builtin_offsetof(GameDisplayState, stageIndex) == 0x1038, "stage index");
_Static_assert(__builtin_offsetof(GameDisplayState, startupWords) == 0x1048, "startup words");
_Static_assert(__builtin_offsetof(GameDisplayState, difficulty) == 0x394, "active difficulty");
_Static_assert(__builtin_offsetof(GameDisplayState, replay) == 0x3B8, "mission result");
_Static_assert(__builtin_offsetof(GameDisplayState, playerName) == 0x948, "player name");
_Static_assert(__builtin_offsetof(GameDisplayState, stageCrashCount) == 0x958, "stage crash counter");
_Static_assert(__builtin_offsetof(GameDisplayState, menuRecordBlock.lastDebriefEventCount) == 0xE4C, "last event counts");
_Static_assert(__builtin_offsetof(GameDisplayState, menuRecordBlock.missionCrashes) == 0xF3C, "mission crash counts");
_Static_assert(__builtin_offsetof(GameDisplayState, menuRecordBlock.totalMissionFrames) == 0x102C, "total mission frames");
_Static_assert(__builtin_offsetof(GameDisplayState, menuRecordBlock.totalDebriefEvents) == 0x1030, "total events");
_Static_assert(__builtin_offsetof(GameDisplayState, menuRecordBlock.totalCrashes) == 0x1034, "total crashes");
_Static_assert(__builtin_offsetof(GameDisplayState, menuRecordBlock.saveId) == 0x968, "save identifier");
_Static_assert(__builtin_offsetof(GameDisplayState, menuRecordBlock) == 0x95C, "menu record block");
_Static_assert(__builtin_offsetof(GameDisplayState, menuRecordBlock.detailStatus) == 0xD48, "detail status in game state");
_Static_assert(__builtin_offsetof(GameDisplayState, secondaryRecordCount) == 0x1040, "secondary count");
#endif
_Static_assert(sizeof(ReplayEvent) == 8, "event stride");
_Static_assert(__builtin_offsetof(ReplayData, path) == 0xC, "sample path");
_Static_assert(__builtin_offsetof(ReplayData, events) == 0x390, "events");
_Static_assert(sizeof(ReplayData) == 0x590, "mission replay");
_Static_assert(sizeof(AxisInput) == 0x3C, "controller state");
_Static_assert(__builtin_offsetof(GameDisplayState, input.motors) == 0x154, "effect output");
_Static_assert(__builtin_offsetof(GameDisplayState, input.repeat) == 0x158, "direction repeat");
_Static_assert(__builtin_offsetof(GameDisplayState, input.axis[4]) == 0x14C, "camera pitch");
_Static_assert(__builtin_offsetof(GameDisplayState, input.axis[5]) == 0x150, "camera yaw");
_Static_assert(__builtin_offsetof(MenuRecordBlock, bestFrames[3]) == 0x1D0, "fourth time row");
_Static_assert(__builtin_offsetof(MenuRecordBlock, lastFrames) == 0x248, "last times");
_Static_assert(__builtin_offsetof(MenuRecordBlock, bestRank) == 0x2C0, "best ranks");
_Static_assert(__builtin_offsetof(MenuRecordBlock, lastRank) == 0x3B0, "last ranks");
_Static_assert(__builtin_offsetof(MenuRecordBlock, detailStatus) == 0x3EC, "detail status");
_Static_assert(__builtin_offsetof(MenuRecordBlock, pictureStatus) == 0x43C, "save bytes");
#endif

/* What the game program's 0x800BCE48 and 0x800BCE50 point to. */
typedef struct {
    s32 requestFlags;
    s32 displayMode;
    s32 screenX;
    s32 screenY;
    u8 clearR;
    u8 clearG;
    u8 clearB;
    s32 vsyncMode;
    DISPENV movieDisplay;
    DRAWENV movieDraw;
} DisplayControl;

#if defined(__clang__) && defined(__mips__)
_Static_assert(__builtin_offsetof(DisplayControl, screenX) == 8, "screen X offset");
_Static_assert(__builtin_offsetof(DisplayControl, screenY) == 12, "screen Y offset");
_Static_assert(__builtin_offsetof(DisplayControl, clearR) == 0x10, "fade color");
_Static_assert(__builtin_offsetof(DisplayControl, movieDisplay) == 0x18, "movie display");
_Static_assert(__builtin_offsetof(DisplayControl, movieDraw) == 0x2C, "movie draw");
_Static_assert(__builtin_offsetof(DisplayControl, movieDraw.isbg) == 0x44, "movie clear enable");
_Static_assert(sizeof(DisplayControl) == 0x88, "display control extent");
#endif
typedef struct {
    char pad0[0x90];
    SVECTOR gunParticleOffset;
    SVECTOR weaponLaunchOffsets[2];
} WeaponMountOffsets;
typedef struct {
    s32 **records;
    WeaponMountOffsets *effects;
} SecondaryStageTables;
typedef struct {
    char pad0[8];
    SecondaryStageTables secondary;
    char pad10[8];
    s32 *stageTables[11];
    char pad44[0x18];
    u32 secondaryEnd;
    s32 streamReadSlot;
    char pad64[0xC];
    s32 pendingState, pendingArgument;
} DisplayScene;
#if defined(__clang__) && defined(__mips__)
_Static_assert(__builtin_offsetof(DisplayScene, secondary.records) == 8, "secondary records");
_Static_assert(__builtin_offsetof(DisplayScene, secondaryEnd) == 0x5C, "secondary end");
_Static_assert(__builtin_offsetof(DisplayScene, stageTables) == 0x18, "stage tables");
_Static_assert(__builtin_offsetof(DisplayScene, streamReadSlot) == 0x60, "stream request slot");
#endif

typedef struct {
    s16 z, x, y, throttle, brake, fA;
    s32 fC;
} AxisFilter;

/* Object lists shared by the game and overlay 2. */
typedef struct {
    s16 f0;
    s16 radius;
    void *mesh[3];
} DrawModel;

typedef struct {
    char pad0[0xC];
    DrawModel **near;
    char pad10[4];
    DrawModel **far;
} DrawTables;

typedef struct {
    u8 modelFlags;
    u16 modelFrameQ12;
    DrawModel **slot;
    s32 lod;
    void *mesh;
    DrawModel *model;
    MATRIX m;
    void (*setup)(void *);
} DrawPlain;

typedef struct {
    s32 lod;
    void *vertices[5];
    DrawModel *models[5];
    void *blendSources[10];
    s32 depth;
    MATRIX m;
    MATRIX m2;
    AxisFilter *filter;
    void (*setup)(void *);
} DrawParts;

typedef struct {
    u8 modelFlags;
    u16 modelFrameQ12;
    DrawModel **slot;
    s16 x, y, z;
    DrawModel *model;
} DrawFar;
#if defined(__clang__) && defined(__mips__)
_Static_assert(__builtin_offsetof(DrawParts, blendSources) == 0x2C, "part blend sources");
_Static_assert(sizeof(DrawParts) == 0xA0 &&
               sizeof(DrawPlain) == 0x38 &&
               sizeof(DrawFar) == 0x14, "draw strides");
_Static_assert(__builtin_offsetof(DrawPlain, lod) == 8 &&
               __builtin_offsetof(DrawFar, model) == 16, "sentinels");
#endif

typedef struct {
    s32 id;
    s16 x, y;
} DrawMark;

typedef struct {
    s32 count;
    DrawMark marks[1];
} DrawMarks;

/* File offset 0x280. The checksum pass visits words 1 through 31. */
typedef union {
    struct {
        int checksum;
        int tag;
        u8 occupied;
        u8 unk09;
        u8 unk0A[2];
        int writeCount;
        u8 unk10[0x70];
    } fields;
    int words[32];
} McAccountIndex;

#ifdef __clang__
_Static_assert(sizeof(McAccountIndex) == 0x80, "account index size");
_Static_assert(__builtin_offsetof(McAccountIndex, fields.occupied) == 8, "occupied accounts");
_Static_assert(__builtin_offsetof(McAccountIndex, fields.writeCount) == 12, "index counter");
#endif

#endif /* STRUCTS_H */
