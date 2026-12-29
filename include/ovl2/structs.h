#ifndef OVL2_STRUCTS_H
#define OVL2_STRUCTS_H

#ifdef REGION_JPN
#define MENU_STREAM_COUNTDOWN 600
#else
#define MENU_STREAM_COUNTDOWN 180
#endif

/* Structures of overlay 2 (ACE.BPB entry 2) only;
   shared ones are in include/structs.h. */

#include "../structs.h"
#include "../psyq/libspu.h"

typedef struct {
    u8 step, result;
    s16 action;
    u8 row, page;
    u8 entries[60];
    s16 count;
} RecordPage;

#if defined(__clang__)
_Static_assert(sizeof(RecordPage) == 0x44, "record page allocation");
_Static_assert(__builtin_offsetof(RecordPage, entries) == 6, "record indices");
_Static_assert(__builtin_offsetof(RecordPage, count) == 0x42, "record count");
#endif

typedef struct {
    char pad_[0x10];
    int frameCounter;
    void *commandCursor;
} PictureViewer;

typedef struct {
    short unk0;
    unsigned short unk2;
    unsigned short unk4;
    unsigned short unk6;
    unsigned short unk8;
    unsigned short unkA;
    unsigned short unkC;
    unsigned short unkE;
} PanelExpansionCommand;

typedef struct {
    s16 frame;
    u8 opcode;
    u8 slot;
    u16 opcodeArgument;
    s16 mapX;
    s16 mapY;
    s16 mapZ;
    s16 yawDegreesOrRows;
    s16 fE;
} GroundCommand;

/* The view uses the same slots for shrinking and moving ground markers. */
typedef struct {
    u16 iconIndex;
    s16 state;
    s16 left;
    s16 life;
    s16 speed;
    char padA[2];
    s16 x, y, z;
    char pad12[2];
    SVECTOR angles;
    s16 sx, sy;
} GroundMarker;

typedef struct {
    SVECTOR viewAngles;  /* view angles */
    VECTOR eye;   /* eye */
    SVECTOR orbitAngles; /* orbit angles */
    int targetX;     /* target, as a VECTOR with targetY and targetZ */
    int targetY;
    int targetZ;
    int pad2C;
    MATRIX cameraMatrix;
    MATRIX viewMatrix;
    int orbitDistance;     /* orbit distance */
    int targetSpeed, targetTicks;
    u8 pad7C[2];
    s16 targetHeading;
    u8 pad80[4];
    s16 rowCount, firstRow;
    int f88, f8C;
    u8 pad90[0x9BC - 0x90];
    SVECTOR timer;
    int seconds;
    GroundCommand *groundCommand;
    u16 selectionMask;
    u8 selectionCount;
    u8 pad9CF;
    int markerMask;
    u8 phase;
    u8 phaseStep;
    u8 hide;
    char pad9D7;
    u8 introDrawSelection;
    char pad9D9[3];
    GroundMarker *markers[32];
    u8 *sel[8];
} GroundView;

typedef struct {
    char pad0[0x38];
    char *mapQuadBuffers[2];
    char pad40[0x10];
    int mapFrame;
    char pad54[0x30];
    short viewerBank;
    short menuStep;
} MenuMapGraphics;

typedef struct {
    short f0;
    short f2;
    short offsetX;
    unsigned short offsetY;
    unsigned short velocity;
    short phase;
} MenuDrawMotion;

/* Record the pointers at MenuCardState + 0x2EC point to (a halfword at 0x14 and a bit mask at 0x16). */
typedef struct {
    int checksum;
    int saveId;
    char name[12];
    short selectedSaveSlot;
    u16 saveMask;
} Ovl2McRec;

#if defined(__clang__) && defined(__mips__)
_Static_assert(__builtin_offsetof(Ovl2McRec, name) == 8, "card record name");
_Static_assert(__builtin_offsetof(Ovl2McRec, selectedSaveSlot) == 0x14, "card record header");
#endif

typedef struct {
    char pad0[4];
    int events[8];
    char pad24[4];
    int pollingEnabled;
    s16 infoOrClearResult[2];
    s16 loadResult[2];
    char pad34[0x3C - 0x34];
    int fileDescriptor;
    char pad40[0xC];
    s16 f4C, f4E, readSlot, f52;
    unsigned short freeBlocks[2];
    unsigned short directoryEntryCount[2];
    char directoryNames[2][15][0x14];
    char saveFilePaths[2][26];
    McAccountIndex *accountIndex;
    Ovl2McRec *accounts[3];
    Ovl2McRec *workingAccount;
    McSaveRecord *saveRecords[6];
    McSaveRecord *workingSave;
    s32 infoPollCountdown;
    char pad31C[4];
    s32 f320;
    char pad324[0x10];
    u8 f334;
    char pad335;
    u8 transferPending;
    char pad337;
    char f338[14];
    char pad346[2];
    u8 statusReady[2], fileOpenSucceeded[2];
    u8 pollStep[2];
    u8 pollEventResult[2];
    u8 pollRetryCount[2];
    char pad352[0x354 - 0x352];
    int pollingPort;
    s16 retryCount;
    s16 retryCountInitialized;
    s16 f35C;
} MenuCardState;

#if defined(__clang__) && defined(__mips__)
_Static_assert(__builtin_offsetof(MenuCardState, events[7]) == 0x20, "last card event polled");
_Static_assert(__builtin_offsetof(MenuCardState, pollingEnabled) == 0x28, "card polling enabled");
_Static_assert(__builtin_offsetof(MenuCardState, infoPollCountdown) == 0x318, "card countdown");
_Static_assert(__builtin_offsetof(MenuCardState, statusReady) == 0x348, "card port flags");
_Static_assert(__builtin_offsetof(MenuCardState, pollStep[1]) == 0x34D, "card port 1 step");
_Static_assert(__builtin_offsetof(MenuCardState, pollEventResult[1]) == 0x34F, "card port 1 event");
_Static_assert(__builtin_offsetof(MenuCardState, pollingPort) == 0x354, "card polling port");
_Static_assert(sizeof(MenuCardState) == 0x360, "card allocation");
#endif
/* 0x18-byte record the command stream at PictureViewer.f14 steps over. */
typedef struct {
    s16 panelIndex, abr;
    u16 textureX, textureY;
    s16 textureWidth;
    u16 textureHeight, clutX, clutY;
    s16 frameIndex;
    s16 pad12;
    u8 red, green, blue, textureMode;
} PanelFrameCommand;

typedef struct {
    char pad0[8];
    char *activeOrderingTable;
    int effectFrame;
    char pad10[4];
    int ringState;
    int spriteState;
    int saveTrailState;
    int ringTransitionSteps;
    int spriteTransitionSteps;
    int saveTrailStopFrames;
    MATRIX viewMatrix;
    MATRIX cameraMatrix;
    short pathWavePhase;
    char pad6E[2];
    short pathIncrement;
    short pathRemainder;
    short pathSteps;
    char pad76[0x7C - 0x76];
    int ringScrollPhase;
    SVECTOR *pathAngles;
    VECTOR *pathPositions;
    int viewAnglesXY, viewAngleZAndPad;
    VECTOR eye;
    VECTOR viewTranslation;
    char padB0[0xDC - 0xB0];
    short *spritePathIndices;
    VECTOR *spriteOffsets;
    char padE4[0xF0 - 0xE4];
    SVECTOR **trailAngles; /* three trails of 15 angles */
    VECTOR **trailPositions;  /* three trails of 15 positions */
    SVECTOR *trailVertices; /* centre followed by four corners */
    SVECTOR trailStep;
#ifdef REGION_INTERNATIONAL
    char pad104[0xC];
    int menuVoiceIndices[5];
#endif
} MenuEffectState;

#if defined(REGION_INTERNATIONAL) && defined(__clang__) && defined(__mips__)
_Static_assert(__builtin_offsetof(MenuEffectState, menuVoiceIndices) == 0x110, "trail voices");
_Static_assert(sizeof(MenuEffectState) == 0x124, "International menu effects");
#endif

/* Scratch block the trail functions share. */
typedef struct {
    MATRIX sectionMatrix;
    char pad20[0x20];
    MATRIX sectionViewMatrix;
    int currentSectionSxy[5];
    int previousSectionSxy[5];
    char pad88[0xD8 - 0x88];
    VECTOR negativeEye;
    char padE8[0x194 - 0xE8];
    SVECTOR viewAngles;
    char pad19C[0x1AC - 0x19C];
    VECTOR viewTranslation;
    MATRIX pathRotation;
} MenuTrailWork;

typedef struct {
    short previewFile;
    short objectIndex;
    short selectionFile;
    short f6;
} PreviewEntry;

typedef struct {
    u8 modelIndex, modelFlags;
    u16 modelFrameQ12;
    u8 drawFlags, isSelected;
    s16 f6;
    VECTOR *position;
    int markId;
} PreviewDrawEntry;

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(PreviewDrawEntry) == 0x10, "draw list stride");
_Static_assert(__builtin_offsetof(PreviewDrawEntry, position) == 8, "draw list position");
#endif

/* Source of a LINE_F4 vertex set: four points, a colour and the abe flag. */
typedef struct {
    short x0, y0, x1, y1, x2, y2, x3, y3;
    u8 r, g, b, abe;
} Ovl2LineSrc4;

/* Source of a LINE_F3 vertex set: three points, a colour and the abe flag. */
typedef struct {
    short x0, y0, x1, y1, x2, y2;
    u8 r, g, b, abe;
} Ovl2LineSrc3;

/* Source of a LINE_F2 or TILE: two points (or position and size), a colour and the abe flag. */
typedef struct {
    short x0, y0, x1, y1;
    u8 r, g, b, abe;
} Ovl2PrimSrc2;

typedef struct { u8 dfe, dtd, tp, abr; u16 x, y; } DrawModeSrc;

/* Source of a POLY_G3: three points, then a colour per vertex at 0x10/0x14/0x18. */
typedef struct {
    short x0, y0, x1, y1, x2, y2;
    short pad[2];
    u8 r0, g0, b0, abe;
    u8 r1, g1, b1, p1;
    u8 r2, g2, b2, p2;
} Ovl2PolySrcG3;

/* Source of a POLY_G4: four points, then a colour per vertex at 0x10/0x14/0x18/0x1C (abe flag in the first). */
typedef struct {
    short x0, y0, x1, y1, x2, y2, x3, y3;
    u8 r0, g0, b0, abe;
    u8 r1, g1, b1, p1;
    u8 r2, g2, b2, p2;
    u8 r3, g3, b3, p3;
} Ovl2PolySrcG4;



/* A 12-byte GPU packet (DR_MODE-sized): the ordering-table link word, then two words. */
typedef struct {
    unsigned tag;
    unsigned code[2];
} Ovl2Tag12;

typedef struct {
    char pad0[4];
    int f4;
    char pad8[8];
    int activeOrderingTable;
    int packetCursor;
    int orderingTables[2];
    int packetBuffers[2];
    StageCamera *activeCamera;
    MATRIX cameraMatrix;
    MATRIX viewMatrix;
    char pad6C[0xB8 - 0x6C];
    StageCamera camera;
    char drawTablesPrefix[0x250 - 0x244];
    int *nearModels;
    char pad254[0x294 - 0x254];
    short drawX, drawY, centerX, centerY;
} Ovl2Cam;

/* Two-halfword-pair entry of the block menuMovieDecoder points to. */
typedef struct {
    short a, b, c, d;
} MenuMoviePhase;

/* The block menuMovieDecoder points to (two inputs, ten output buffers, two phases at f38). */
typedef struct {
    u8 inputIndex;
    u8 outputIndex;
    u8 writePage;
    u8 outputDone;
    u8 stopRequested;
    u8 rgb24;
    char pad6[2];
    u_int *input[2];
    u_int *output[10];
    MenuMoviePhase pageRects[2];
    u16 sliceX;
    u16 sliceY;
    s16 sliceWidth;
    s16 sliceHeight;
    u_short vlcTable[(0x11050 - 0x50) / 2];
    s16 frameWidth;
    s16 frameHeight;
    u16 chunkKey;
    s16 sliceWords;
    int streamId;
    int streamRingBytes;
    int streamRingAddress;
    int decodeStopLatched;
    int timeout;
} MenuMovieDecoder;

typedef struct {
    u8 countA, countB, defaultA, defaultB;
    u8 listA[4], listB[4];
} StageEntryOptions;
/* What the entries of the pointer table sceneObjectSlots point to (ace3's SceneObject, head only). */
typedef struct {
    s32 flags;
    u8 modelIndex;
    u8 modelFlags;
    u16 modelFrameQ12;
    VECTOR position;
    SVECTOR rotation;
    VECTOR f20;
    SVECTOR f30;
    VECTOR f38;
    s16 drawListSelector;
} Ovl2Obj;

#if defined(__clang__) && defined(__mips__)
_Static_assert(__builtin_offsetof(Ovl2Obj, rotation) == 0x18, "preview rotation");
_Static_assert(__builtin_offsetof(Ovl2Obj, drawListSelector) == 0x48, "draw list selector");
_Static_assert(__builtin_offsetof(Ovl2Cam, activeCamera) == 0x28, "camera pointer");
_Static_assert(__builtin_offsetof(Ovl2Cam, camera) == 0xB8, "embedded camera");
_Static_assert(__builtin_offsetof(Ovl2Cam, drawTablesPrefix) == 0x244, "renderer input");
_Static_assert(__builtin_offsetof(Ovl2Cam, drawX) == 0x294 &&
               __builtin_offsetof(Ovl2Cam, centerY) == 0x29A, "drawing offsets");
_Static_assert(__builtin_offsetof(Ovl2Cam, nearModels) == 0x250, "preview table");
#endif

/* The first word after a primitive's tag word: colour and GPU command. */
typedef struct {
    u8 pad0[3];
    u8 len;
    u8 r, g, b, code;
} Ovl2PrimHead;

/* A sprite primitive as the menus build them (a SPRT, 0x14 bytes). */
typedef struct {
    Ovl2PrimHead hd;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 w, h;
} Ovl2Sprt;

/* The tpage word of the textured quads at MenuMapGraphics.mapQuadBuffers[]. */
typedef struct {
    char pad0[0xB9A];
    u16 fB9A;
    char padB9C[6];
    u16 tpage;
} Ovl2QuadTail;
/* The block gameDisplayState points to (the game's context record); fields as far as typed. */
typedef struct {
    char pad0[4];
    int displayBufferIndex;
    int sceneOrderingTableSlot;
    char pad0C[0x18 - 0xC];
    int residentArenaBase;
    int residentArenaCursor;
    int vsyncTick;
    char pad24[0x44 - 0x24];
    int assetReadPending;
    int beforeDrawSync;
    int afterDrawSync;
    char pad50[0x62 - 0x50];
    short rawAxes[4];
    char pad6A[0x124 - 0x6A];
    int deviceKind;
    int held;
    int pressed;
    int pressedOrRepeat;
    char pad134[0x38C - 0x134];
    short missionSlot;
    short stageEntryId;
    short savedMissionSlot, savedStageEntryId;
    char pad394[0x3A0 - 0x394];
    int returnSceneIndex;
    char pad3A4[4];
    u8 menuStreamIndex;
    char pad3A9[0x954 - 0x3A9];
    short menuEntryMode;
    u8 debriefMediaVariant;
    u8 transitionFlag;
    char pad958[0x95D - 0x958];
    u8 selectedSaveSlot;
    u8 pictureListIndex;
    u8 recordConfirmed;
    char pad960[0x964 - 0x960];
    int reopenFlags;
    char pad968[4];
    int menuModeFlags;
    char pad970[4];
    u8 pageOpen[64];
    char pad9B4[0x103C - 0x9B4];
    int f103C;
} Ovl2Ctx;

typedef struct {
    int result;
    int retry;
    int entry;
} DiscCheck;

/* The block menuGraphics points to (graphics state: the ordering table, the frame counters). */
typedef struct {
    u_long *ot[2];
    u_long *activeOrderingTable;
    int sub[2];
    int cur_sub;
    char pad18[4];
    int *panelResources;
    int *groundBundle;
    int *stageGroupResources;
    int listBundleBase;
    char pad2C[0x30 - 0x2C];
    short f30;
    short f32;
    short f34;
    char pad36[2];
    int graphicsBuffers[2];
    int activeGraphicsBuffer;
    char pad44[8];
    int menuFrame;
    int animationTick;
    char pad54[0x7C - 0x54];
    u8 menuBank;
    u8 menuPhase;
    u8 menuChoice;
    u8 returnToTitle;
    int stageGroup;
    short viewerBank;
    short menuStep;
    short f88;
    short sceneEntryStep;
    char pad8C[4];
    int panelConfirmGuard;
    int sceneResult;
    int f98;
    char pad9C[0xA0 - 0x9C];
    int fA0;
    int fA4;
    int fA8;
    char padAC[4];
    int fB0, fB4;
    int statRecords;
    char padBC[0xC0 - 0xBC];
    int stageEntryIndex;
    int stageEntryGroup;
    char padC8[0xD0 - 0xC8];
    int paletteTo;
    int paletteFrom;
    RECT paletteRect;
    int saveMenuReturnMode;
    int stageEntryCount;
    char padE8[0xF4 - 0xE8];
    int previewResources;
    char padF8[4];
    s32 previewZoom;
    SVECTOR previewRotation;
    int savedArenaCursor;
    char pad10C[0x114 - 0x10C];
    int pictureMovieState;
    int needsMovieChunk;
    int pictureListFinished;
    int *f120;
    short singlePictureId;
    char pad126[2];
    int pictureComplete;
    int pictureStreamId;
    /* Samples 0x5D through 0x61 in order. Ground loading reuses slot 0 for its cue. */
    int menuVoiceIndices[5];
    int f144;
    int f148;
    char pad14C[0x160 - 0x14C];
    int **scripts[3];
    MenuDrawMotion *records[3];
    u32 activeSlots[3];
    struct { short x, y; } pointerOrigins[4];
    short pointerAngles[4];
    short pointerAngularSpeeds[4];
    int transitionTick;
    char pad1A8[4];
    short *f1AC;
    u8 f1B0;
    u8 f1B1;
    u8 f1B2;
    char pad1B3;
    u16 fontTimer;
    short fontCost;
    int f1B8;
    char pad1BC[4];
    GroundCommand *viewCommands;
    short choiceStep;
    short loadStep;
    int loadTotalBytes;
    int loadCompletedBytes;
    int lastReadCursor;
    int *listLabelImages;
    int *pictureIcons;
    int *selectionImages;
    short pageIds[64];
    short initialPage;
    short pageCount;
    int discStep;
    int debriefStreamPhase;
    int unlockMask;
#ifdef REGION_JPN
    /* Map input latch. Confirm sets 1 and cancel sets 2. */
    int mapInput;
#endif
    int menuInitTicks;
    int packetCursor;
    int packetBuffers[2];
    char pad280[4];
} Ovl2Gs;

#if defined(__clang__) && defined(__mips__)
_Static_assert(__builtin_offsetof(Ovl2Gs, panelConfirmGuard) == 0x90, "panel confirm guard");
_Static_assert(__builtin_offsetof(Ovl2Gs, paletteTo) == 0xD0, "target palette");
_Static_assert(__builtin_offsetof(Ovl2Gs, paletteFrom) == 0xD4, "source palette");
_Static_assert(__builtin_offsetof(Ovl2Gs, paletteRect) == 0xD8, "palette upload");
_Static_assert(__builtin_offsetof(Ovl2Gs, activeOrderingTable) == 8, "active ordering table");
#ifdef REGION_JPN
_Static_assert(__builtin_offsetof(Ovl2Gs, mapInput) == 0x270, "map input latch");
_Static_assert(__builtin_offsetof(Ovl2Gs, packetCursor) == 0x278, "packet cursor");
_Static_assert(__builtin_offsetof(Ovl2Gs, packetBuffers) == 0x27C, "packet buffers");
_Static_assert(sizeof(Ovl2Gs) == 0x288, "graphics state allocation");
#else
_Static_assert(__builtin_offsetof(Ovl2Gs, packetCursor) == 0x274, "packet cursor");
_Static_assert(__builtin_offsetof(Ovl2Gs, packetBuffers) == 0x278, "packet buffers");
_Static_assert(sizeof(Ovl2Gs) == 0x284, "graphics state allocation");
#endif
_Static_assert(__builtin_offsetof(Ovl2Gs, loadCompletedBytes) == 0x1CC &&
               __builtin_offsetof(Ovl2Gs, lastReadCursor) == 0x1D0, "stream counters");
_Static_assert(__builtin_offsetof(Ovl2Gs, pictureStreamId) == 0x12C &&
               __builtin_offsetof(Ovl2Gs, menuVoiceIndices) == 0x130 &&
               sizeof(((Ovl2Gs *)0)->menuVoiceIndices) == 0x14, "menu audio state");
_Static_assert(__builtin_offsetof(Ovl2Gs, pictureMovieState) == 0x114, "picture movie state");
_Static_assert(__builtin_offsetof(Ovl2Ctx, assetReadPending) == 0x44, "asset read");
_Static_assert(__builtin_offsetof(Ovl2Ctx, pageOpen) == 0x974, "pageOpen");
_Static_assert(__builtin_offsetof(Ovl2Gs, records) == 0x16C, "records");
_Static_assert(__builtin_offsetof(Ovl2Gs, f1AC) == 0x1AC, "f1AC");
_Static_assert(__builtin_offsetof(Ovl2Gs, pageIds) == 0x1E0, "pageIds");
_Static_assert(__builtin_offsetof(Ovl2Gs, initialPage) == 0x260, "initialPage");
_Static_assert(__builtin_offsetof(Ovl2Gs, pageCount) == 0x262, "pageCount");
_Static_assert(__builtin_offsetof(Ovl2Gs, unlockMask) == 0x26C, "unlockMask");
_Static_assert(__builtin_offsetof(Ovl2Gs, menuStep) == 0x86, "overlay menu step");
#endif

/* The record menuPicker points to (menu state: mode and step halfwords, flags at 0x10, a 0x18-byte block copy at 0x124). */
typedef struct {
    short panelStep;
    short transitionChoice;
    int previewBuffer;
    int shownStats;
    int previousStats;
    int chartFlags;
    char pad14[0x120 - 0x14];
    int statsCopyPendingUse;
    int statsCopy[6];
} Ovl2Menu;

/* The record menuSoundState points to (sound/BGM request state: flags, current and requested index, table at 0x1018). */
typedef struct {
    int streamFlags;
    int queuedStreamIndex;
    int requestedStreamIndex;
    int fC;
    int f10;
    int f14;
    SpuDecodedData capture;
    int streamRequestTable;
} Ovl2Snd;

/* Record detailPageState points to (a menu list: index bytes at 2 and 3, a count byte at 4, the primitive buffer at 0x200, a byte table at 0x204, counts at 0x254). */
typedef struct {
    u8 step, listChoice, listPage, listRow, detailPage;
    char pad5[0x200 - 5];
    char *stripBuffer;
    u8 detailIds[0x50];
    int listCount;
    int f258;
    int scriptIndicator;
} DetailPageState;

/* Page-specific bytes indexed by the draw commands. */
typedef struct {
    u8 f0, f1, f2, f3, f4, f5;
    char pad6[0x2F - 6];
    u8 recordPageVisible, f30, recordPageArrows;
    union {
        struct {
            u8 isPictureList;
            u8 pageArrow; /* 1 for previous, 2 for next */
            u8 selectedRow;
            u8 rowStatus[4];
        } list;
        struct {
            u8 lastRank, difficulty, movement, selectedSaveSlot;
        } results;
        struct {
            u8 f32, pageArrow, difficulty;
        } recordDifficulty;
        struct {
            u8 highlight, direction;
            u8 inputPanel, padEffect, radarMap, row;
        } options;
    } view;
    u8 listRowKinds[4];
    u8 pad3D[3];
} MenuDrawSelection;

/* The grid points to the active segment at +0x3C. The two-stage
   transform uses secondPhaseEnd - firstPhaseEnd for its second span. */
typedef struct { short transformX, transformY, firstPhaseStart, firstPhaseEnd, secondPhaseEnd, transformIndex, rampIndex, orderingTableIndex; } MenuDrawSegment;

typedef struct { s16 f0, f2; char pad4[8]; } MenuGridEntry;

/* Prefix of the 0x5718-byte menu block at menuGridState. */
typedef struct {
    char pad0[0x14];
    void *f14[2];
    int f1C;
    MenuGridEntry *entries[3];
    void *f2C[3];
    char pad38[4];
    MenuDrawSegment *segment;
    MenuDrawSegment initial;
    s16 *ramps[3]; /* value, limit, state. Each has 16 entries. */
    MenuDrawSelection *selection;
    int scrollTick;
} MenuGridPrefix;

/* Record pictureMenuState points to (a page selector: two index bytes at 2 and 3, a byte table at 4, a count at 0xB8). */
typedef struct {
    u8 f0, f1, pageIndex, selectedRow;
    u8 pictureIds[0xB4];
    int pictureCount;
} PictureMenuState;

/* Source rectangle of a textured quad: texture page position, then size. */
typedef struct {
    short x, y;
    u16 w, h;
} Ovl2TexRect;
/* The record panelMenuState points to (mode state: byte flags at 0..0x23, current index at 0xC, the table pointers at 0xB8..0xD4). */
/* Gated line lists drawn by stepControlBindingEditor: a gate index, then the points as words; the drawn copy adds the colour bytes. */
typedef struct { int gate; int p0, p1, p2; } Ovl2GLine3;
typedef struct { int gate; int p0, p1, p2, p3; } Ovl2GLine4;

/* The duplicate-binding scan crosses rows and can reach the reversal flags. */
typedef struct {
    u8 bindings[6][4];
    u8 reversed[6][4];
} MenuAxisRows;

typedef struct {
    u8 f0, optionsDone;
    char pad2[6];
    void *packetCursor;
    short controlPage, controlRow;
    int bindingEditorActive;
    char pad14[8];
    u8 buttonView, resetSelected;
    u8 axisRow, buttonRow, axisAction, buttonAction;
    u8 axisEditStep, buttonEditStep;
    u8 buttonBindings[6][16];
    MenuAxisRows axes;
    u8 tapHold19, tapHold14And15;
    char padB6[2];
    Ovl2GLine3 *buttonLines[4];
    u8 *buttonRowOrder[4];
    char padD8[8];
    int deviceCheckPending;
    int pageReloadPending;
    int lastDeviceKind;
    u8 axisHigh[4], axisLow[4];
    char padF4[8];
    int calibrationStep;
    char pad100[6];
    short savedScreenX, savedScreenY;
    Ovl2PolySrcG4 gradient;
    char pad12A[0x13A - 0x12A];
    u8 options[6];
    int optionMenuStep;
} Ovl2Dd;

#if defined(__clang__) && defined(__mips__)
_Static_assert(__builtin_offsetof(Ovl2Ctx, rawAxes) == 0x62, "axis samples");
_Static_assert(__builtin_offsetof(Ovl2Dd, axisHigh) == 0xEC, "high endpoints");
_Static_assert(__builtin_offsetof(Ovl2Dd, axisLow) == 0xF0, "low endpoints");
_Static_assert(__builtin_offsetof(Ovl2Dd, calibrationStep) == 0xFC, "calibration step");
/* The triangle builder consumes the first three points of the same
   halfword-aligned scratch record as the quad builder. */
_Static_assert(__alignof__(Ovl2PolySrcG3) == 2, "triangle source alignment");
_Static_assert(__builtin_offsetof(Ovl2PolySrcG3, r0) == 0x10, "triangle colours");
_Static_assert(__builtin_offsetof(Ovl2Dd, gradient) == 0x10A, "ramp origin");
_Static_assert(__builtin_offsetof(Ovl2Dd, gradient.abe) == 0x11D, "ramp blending");
_Static_assert(__builtin_offsetof(Ovl2Dd, buttonView) == 0x1C, "binding view");
_Static_assert(__builtin_offsetof(Ovl2Dd, axisRow) == 0x1E, "axis cursor");
_Static_assert(__builtin_offsetof(Ovl2Dd, buttonAction) == 0x21, "button action");
_Static_assert(__builtin_offsetof(Ovl2Dd, tapHold19) == 0xB4, "tap and hold options");
_Static_assert(__builtin_offsetof(Ovl2Dd, buttonBindings) == 0x24, "button rows");
_Static_assert(__builtin_offsetof(Ovl2Dd, axes) == 0x84, "axis rows");
_Static_assert(__builtin_offsetof(Ovl2Dd, axes.bindings[3]) == 0x90, "fourth axis row");
_Static_assert(__builtin_offsetof(Ovl2Dd, axes.reversed) == 0x9C, "axis directions");
_Static_assert(__builtin_offsetof(Ovl2Dd, axes.reversed[3]) == 0xA8, "fourth axis direction row");
_Static_assert(__builtin_offsetof(Ovl2Dd, deviceCheckPending) == 0xE0, "device check");
_Static_assert(__builtin_offsetof(Ovl2Dd, savedScreenX) == 0x106, "saved position");
_Static_assert(__builtin_offsetof(Ovl2Dd, options) == 0x13A, "options input");
_Static_assert(__builtin_offsetof(Ovl2Dd, optionMenuStep) == 0x140, "mode tail");
#endif

/* The draw command determines how to interpret the second pair. */
typedef union {
    RECT rect;
    struct { short x0, y0, x1, y1; } line;
} Ovl2Cur;

/* The transforms pack the three phase bounds into two local words. */
typedef struct { short firstPhaseStart, firstPhaseEnd, secondPhaseEnd, pad6; } MenuDrawPhases;
/* Two packed pairs of halfwords, used for both phase bounds and geometry. */
typedef struct { int firstPair, secondPair; } Ovl2CurW;

/* Source of a gated LINE_F2 or TILE: two points (or position and size), a colour and the abe flag, a gate index at 0xC and its value at 0xE. */
typedef struct {
    short x0, y0, x1, y1;
    u8 r, g, b, abe;
    short selectionIndex, selectionValue;
    int f10;
} Ovl2PrimSrcG;

/* Source of a gated SPRT: position, colour and a semi-transparency byte at 7, a texture word at 8, offsets at 0xA..0xE, a size at 0x10/0x12, then the gate (index at 0x14, value at 0x16). 0x1C bytes. */
typedef struct {
    short x0, y0;
    u8 r, g, b, abe;
    u16 clutX;
    short clutY, textureX, textureY;
    short w, h;
    short selectionIndex, selectionValue;
    int f18;
} Ovl2SprSrcG;

/* Record resultsList points to (a list of entry bytes, then a count at 0x3C, two tallies and the index of the last entry at 0x3F). */
typedef struct {
    u8 missionSlots[0x3C];
    u8 missionCount, stageEntryCount, stageOptionCount, selectedIndex;
} Ovl2List;

/* Scratch block as advanceAndDrawMenuPathSprites lays it out. */
typedef struct {
    int depthBucket;
    MATRIX worldMatrix;
    MATRIX spriteViewMatrix;
    MATRIX spriteOffsetMatrix;
    MATRIX pathMatrix;
    char pad84[0xA0 - 0x84];
    short screenX, screenY;
} MenuPathSpriteView;

typedef struct {
    short f[16];
} Elem_800ED398;

typedef struct {
    char pad0[0x14];
    short *cur;
    char pad1[0x1450 - 0x18];
    Elem_800ED398 e[1];
} Big_800ED398;

typedef struct {
    short x, y, z, w;
} Vec4s_ED7D4;

typedef struct {
    short type;
    short a, b, c;
    Vec4s_ED7D4 prev;   
    Vec4s_ED7D4 cur;    
    char pad[0xA0 - 0x18];
} Obj_ED7D4;

typedef struct {
    char pad0[0x14];
    short *cmd;               
    char pad1[0x52C - 0x18];
    Obj_ED7D4 objs[1];        
} Ctx_ED7D4;

typedef struct {
    short unk00;
    short unk02;
    short unk04;
    short unk06;
    short unk08;
    short unk0A;
    short unk0C;
    short unk0E;
    short unk10;
    short unk12;
    short unk14;
    short unk16;
    char pad[0xA0 - 0x18];
} S2_ED880;

typedef struct {
    char pad0[0x14];
    short *unk14;
    char pad18[0x52C - 0x18];
    S2_ED880 unk52C[1];
} S1_ED880;

typedef struct {
    char labelFirstByte;
    char pad1[0x27];
    char id;
    char eventCount;
    char pad2[2];
} DebriefListRow;

typedef struct {
    char pad[0x110];
    DebriefListRow a[8];
    DebriefListRow b[8];
    char countA;
    char countB;
} DebriefLists;

/* Stack descriptor passed by 800FC764 to the movie decoder initializer. */
typedef struct {
    int mode;
    int stream;
    unsigned size;
    char *buffer;
    char *input[2];
    char *output[10];
    struct { short x, y; } phase[2];
} MovieDecoderInit;

/* The record saveMenuState points to: page and item bytes, state flags and the packet cursor. */
typedef struct {
    u8 page, step, exitRequest, pendingChoice, port, accountIndex, slot, fadeCountdown, hidePortSelection, hideRotatingQuads, suppressStoredDetails, padB;
    int packetCursor;
    int packetBuffers[2];
    short discPromptOffset, accountNameLayout;
} SaveMenuState;

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(SaveMenuState) == 0x1C, "save menu allocation");
_Static_assert(__builtin_offsetof(SaveMenuState, packetCursor) == 0xC, "save menu cursor");
_Static_assert(__builtin_offsetof(SaveMenuState, packetBuffers) == 0x10, "save menu buffers");
#endif

#endif
