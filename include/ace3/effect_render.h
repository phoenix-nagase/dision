#ifndef ACE3_EFFECT_RENDER_H
#define ACE3_EFFECT_RENDER_H

#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "ace3/variables.h"
#include "psyq/inline_c.h"
#include "psyq/libgpu.h"
#include "ace3/packets.h"

/* 800827E0 copies eleven pairs of words, then selects one by index.
   The mask adds a random offset to the base value at slot offset 0x1A. */
typedef struct {
    u16 base;
    u8 mask;
    s8 kind;
    u16 value18, value16;
} EffectPreset;

typedef struct { EffectPreset items[11]; } EffectPresetSet;

typedef struct {
    u8 kind, threshold;
    u16 clut;
    s16 radius, scale;
} FlareLayer;

/* What drawExpandingPointQuad, drawPointStripFrame and drawPulsingPointQuad prepare for setPointQuadVertices: a quad's size, offset and
   centre, and the angle its rotation was last loaded for. */
typedef struct {
    u_long *orderingTable;
    POLY_FT4 *packetCursor;
    s32 blendSelector;
    s32 drawVariant;
    s32 rotationAngle;
    u16 width;
    u16 height;
    s16 offsetX;
    s16 offsetY;
    s16 centerX;
    s16 centerY;
    s16 ascendingU;
    s16 baseU;
    char pad24[0x34];
    s32 loadedRotationIndex;
    char pad5C[4];
    s32 colorCommand;
} PointEffectDrawState;

/* Shared scratchpad fields prepared before the burst draw pass. */
typedef struct {
    char pad0[0x24];
    u16 ringSamples[0x2A];
    u32 restoreMaskCommand;
    char pad7C[0xC];
    MATRIX savedRotation;
} BurstSetup;

/* Shared projection workspace for burst kinds 0 and 2. */
typedef struct {
    s32 ringColor;
    s16 outerRadius;
    s16 innerRadius;
    char pad8[4];
    u_long *otEntry;
    SVECTOR cameraRelativePosition;
    union {
        s32 packed;
        struct { s16 x, y; } xy;
    } center;
    char pad1C[8];
    s16 ringSamples[0x2A];
    s32 restoreMaskCommand;
} ScreenBurstRingWork;

/* drawOrientedBurstRing's work area. */
typedef struct {
    s32 outerColor;
    char pad4[4];
    s32 projectionFlags;
    u_long *otSlot;
    SVECTOR relativeCenter;
    char pad18[4];
    s32 innerXY;
    s32 outerXY;
    s16 anglePairs[16][2];
    char pad64[0x14];
    s32 restoreMaskCommand;
    s32 firstInnerXY;
    s32 firstOuterXY;
    s32 firstProjectionFlags;
    MATRIX savedRotation;
    MATRIX ringMatrix;
    SVECTOR ringAngles;
    VECTOR ringScale;
} OrientedBurstRingWork;

typedef union {
    BurstSetup setup;
    ScreenBurstRingWork first;
    OrientedBurstRingWork second;
} BurstDrawWork;

/* The mask at +0x33C0 precedes 32 six-word slots. Kind 1 uses both angles. */
typedef struct {
    s16 age, lifetime;
    s32 x, y, z;
    u16 pitch, yaw;
    s16 drawKind, baseSize;
} BurstDrawRecord;

void drawCameraMotionStreaks(void);
void drawFallingStageStreaks(void);
void drawFallingStageQuads(void);
void drawTintedStageStreaks(void);
void drawHorizontalStageQuads(void);
void drawPointFlash(PointEffectDrawState *, SVECTOR *, s32 *);
void drawExpandingPointQuad(PointEffectDrawState *, SVECTOR *, s32 *);
void drawPointStripFrame(PointEffectDrawState *, SVECTOR *, s32 *);
void drawPulsingPointQuad(PointEffectDrawState *, SVECTOR *, s32 *);
void drawScreenBurstRing(BurstDrawRecord *, BurstDrawWork *);
void drawOrientedBurstRing(BurstDrawRecord *, BurstDrawWork *);
void drawBurstFan(BurstDrawRecord *, BurstDrawWork *);

extern const EffectPresetSet effectPresets;
extern const Fns_80081BC8 velocityEffects;
extern const PositionEffectDispatch positionEffects;
extern void (*stageEffectDrawers[5])(void);
extern void (*pointEffectDrawers[4])(PointEffectDrawState *, SVECTOR *, s32 *);
extern u32 particleColorTriples[7][3];
extern void (*burstDrawers[3])(BurstDrawRecord *, BurstDrawWork *);
extern FlareLayer flareLayers[];

extern PlayerFlightOutput *playerFlightOutput;

void recordAndEmitPresetTrailParticle(void *, void *, int);
void composeGteRotation(MATRIX *);

#endif
