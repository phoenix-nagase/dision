#ifndef ACE3_STRUCTS_H
#define ACE3_STRUCTS_H

/* Structures of the game program (ACE3.BIN in jpn1) only;
   shared ones are in include/structs.h. */

#include "ace3/viewport.h"
#include "../psyq/libgpu.h"
#include "../structs.h"
#include "../movie_stream.h"

typedef struct {
    s32 xy;
    s32 uvClut;
} TextGlyph;

typedef struct {
    s32 count;
    TextGlyph glyphs[450];
    s32 palettes[3];
    s32 paletteIndex;
} TextQueue;

typedef struct { u8 active; u8 layoutIndex; s16 elapsedTicks; } PanelIndicator;
typedef struct { PanelIndicator cue; s32 f4; } HudCueMessage;

typedef struct {
    u8 opcode, stage;
    s16 entryId;
    void *data;
    s32 f8, playbackFlags;
    void (*complete)(s32);
} StreamCommand;

typedef struct {
    s32 readCount;
    s32 writeCount;
    StreamCommand commands[16];
    s32 priorityActive;
    StreamCommand priority;
    s32 mono;
    s32 volume;
    s32 readDone;
    s32 readResult;
    s32 fadeStartTick;
    s32 activeId;
    s32 requestedMode;
    u32 readBase;
    u32 readEnd;
} StreamQueue;

typedef struct {
    s32 flags;
    s32 (*poll)(s32);
    void (*complete)(s32);
    void (*advance)(int *);
    int startSector;
    s32 remaining;
    u32 readCursor;
    u8 filterByte0;
    u8 channel;
    char pad1E[2];
    s32 state;
    s32 lastSector;
    s32 estimatedSector, endSector;
    s32 timeoutCounter;
    s32 callbackStatus;
    char pad38[4];
    s32 deadlineTick;
    s32 streamTicks, lastSectorTick;
    char pad48[8];
} CdReadRequest;

#ifdef REGION_INTERNATIONAL
enum { PAUSE_CLUT = 0x5754 };
#else
enum { PAUSE_CLUT = 0x5D56 };
#endif

typedef union {
    struct { u8 u, v; u16 clut, w, h; } rect;
    struct { u32 uv, wh; } packet;
} PauseSprite;

typedef struct {
    s16 loadTicks, readProgress;
    u8 loadDisplayMode, f5, readPhase, f7;
    s32 readPending, hudFlags, hudAltitude, hudSpeed, hudDamageGauge, hudAmmoCount, hudAmmoMarks, hudDimMarks;
    u8 hudLineRed, hudLineGreen, hudLineBlue, pad2B, hudSpriteRed, hudSpriteGreen, hudSpriteBlue, pad2F;
    s16 hudDigitColor, hudTimerMode;
    s32 hudTimerFrames, drawFrames;
} FadeState;

typedef struct { s32 **inputSpriteData; s32 showInput; s32 inputReadPending; } StreamRequest;

typedef struct {
    s32 flags;
    u8 phase;
    u8 phase0Index;
    u8 phase1Index;
    u8 phase2Index;
    s16 substate;
    s16 phaseTicks;
    s32 surface;
    SVECTOR normal;
    s16 life;
    s16 effectMask;
    s32 positionX;
    s32 positionY;
    s32 positionZ;
    char pad28[4];
    s16 pitch;
    s16 yaw;
    s16 roll;
    char pad32[2];
    u8 modelSelector;
    u8 renderFlags;
    char pad36[2];
    s32 velocityX;
    s32 velocityY;
    s32 velocityZ;
    char pad44[4];
    s32 localVelocityX;
    s32 localVelocityY;
    s32 localVelocityZ;
    char pad54[4];
    s16 pitchDelta;
    s16 yawDelta;
    s16 rollDelta;
    char pad5E[2];
    s32 speedGain;
    s32 initialSpeed;
    s32 guidanceDistance;
    s32 sourceFlags;
    s32 targetSlotOrFlags;
    VECTOR *targetPosition;
    VECTOR *targetVelocity;
    s16 turnLimit;
    s16 launchDelay;
    s32 speedThreshold;
    s32 launchAcceleration;
    s32 guidanceAcceleration;
    s32 impactVelocityX, impactVelocityY, impactVelocityZ;
    s32 splitDistance;
    s32 effectRange;
    s32 effectDelayDivisor;
} WeaponProjectile;
typedef WeaponProjectile Unk800BD080_C8; /* Earlier header name. */

typedef struct {
    s32 flags;
    s32 life;
    VECTOR start, end, velocity;
    s32 ownerFlags;
} GunShot;
typedef GunShot Unk800BD080_15D0; /* Earlier header name. */

typedef struct {
    s16 delay, effectMask;
    s32 targetFlags, sourceFlags;
} DelayedEffect;

typedef struct { VECTOR position; SVECTOR rotation; } ObjectPose;

typedef struct {
    s16 slot;
    s16 kind;
    s32 ownerFlags;
    ObjectPose *owner;
    VECTOR *velocity;
} ParticleRequest;

typedef struct {
    s32 projectileTargetMaskLo;
    u32 projectileTargetMaskHi;
    u8 slots[64];
    u8 users[64];
    u8 owners[64];
    WeaponProjectile weaponProjectiles[32];
    u32 weaponProjectileMask;
    s32 requestCount;
    ParticleRequest requests[8];
    GunShot gunShots[128];
    u32 gunShotMasks[4];
    u32 delayedEffectMask;
    DelayedEffect delayedEffects[32];
} ParticlePools;


/* sceneObjectSlots points to 64 pointers. Only entries 32..63 (extendedSceneObjects)
 * have the full layout. Entries 0..1 end before movementPhase and 2..31 before movementTicks. */
typedef struct {
    s32 flags;
    u8 modelIndex;
    u8 modelFlags;
    u16 modelFrameQ12;
    VECTOR position;
    SVECTOR rotation;
    VECTOR localVelocity;
    SVECTOR orientationDelta;
    VECTOR velocity;
    s16 objectTypeId;
    s16 weaponHitRadius;
    s16 playerContactRadius;
    s16 hitPoints;
    s32 hitSourceFlags;
    s32 motionAndHitFlags;
    s8 movementPhase;
    s8 sequenceFrame;
    s8 attackPhase;
    u8 attackTargetSlot;
    s32 movementTicks;
    s32 frameTicks;
    s32 attackTicks;
    s32 frameStep;
    ObjectPose aimPose;
    VECTOR predictedTarget;
} SceneObject;

typedef struct { s32 x, z, width, depth; } ViewBounds;

typedef struct {
    VECTOR position;
    SVECTOR rotation;
    ViewBounds preferred, allowed;
} TargetSite;

typedef struct { s32 objectIndex; VECTOR offset; } TargetObjectOffset;

typedef struct { VECTOR offset; } TargetAircraftOffset;

/* Object IDs selecting the same draw setups differ between releases. */
#ifdef REGION_INTERNATIONAL
enum { PLAIN_SETUP_3_ID = 61, PLAIN_SETUP_4_ID = 50, PLAIN_SETUP_5_ID = 51, PART_SETUP_2_ID = 19 };
#else
enum { PLAIN_SETUP_3_ID = 43, PLAIN_SETUP_4_ID = 35, PLAIN_SETUP_5_ID = 36, PART_SETUP_2_ID = 25 };
#endif

/* Japan returns a status on some early exits. The International routines
 * are void. The drawing paths have no result on any disc. */
#ifdef REGION_INTERNATIONAL
typedef void HudMarkerResult;
#define HUD_MARKER_STATUS(value)
#else
typedef s32 HudMarkerResult;
#define HUD_MARKER_STATUS(value) (value)
#endif

#ifdef REGION_EUR
enum { SECONDARY_SAMPLE = 0x5B };
#else
enum { SECONDARY_SAMPLE = 0x5C };
#endif

/* Three secondary object updates have ignored integer results in Japan.
 * International callers still ignore the result and the routines no
 * longer set the return register on early exits. */
#ifdef REGION_INTERNATIONAL
typedef void SecondaryUpdateResult;
#else
typedef s32 SecondaryUpdateResult;
#endif

#ifdef REGION_INTERNATIONAL
enum {
    STEERING_OBJECT = 0x3E, SECONDARY_OBJECT_A = 0x51, SECONDARY_OBJECT_B = 0x4E,
    VOICE_OBJECT_A = 0x32, VOICE_OBJECT_B = 0x33, VOICE_OBJECT_C = 0x3D, ATTACK_OBJECT = 0x46
};
#else
enum {
    STEERING_OBJECT = 0x2C, SECONDARY_OBJECT_A = 0x41, SECONDARY_OBJECT_B = 0x3E,
    VOICE_OBJECT_A = 0x23, VOICE_OBJECT_B = 0x24, VOICE_OBJECT_C = 0x2B, ATTACK_OBJECT = 0x36
};
#endif

#ifdef REGION_INTERNATIONAL
typedef int MotionUpdateResult;
/* Scene setup maps the selected slot to this byte before rendering. */
extern u8 activeMissionId;
#define CURRENT_MISSION activeMissionId
enum { HUD_EXCLUDED_TYPE = 0x64 };
#else
typedef void MotionUpdateResult;
#define CURRENT_MISSION gameDisplayState->missionSlot
enum { HUD_EXCLUDED_TYPE = 0x51 };
#endif

#ifdef REGION_EUR
enum { RADAR_CENTER_Y = 44, PANEL_TOP_Y = 12 };
#else
enum { RADAR_CENTER_Y = 46, PANEL_TOP_Y = 14 };
#endif

#ifdef REGION_EUR
enum { HUD_BOTTOM_OFFSET = 20 };
#else
enum { HUD_BOTTOM_OFFSET = 0 };
#endif

#ifdef REGION_INTERNATIONAL
enum { TRAIL_HALF_WIDTH = 0x60, TRAIL_OFFSET_COUNT = 96 };
#else
enum { TRAIL_HALF_WIDTH = 0xC0, TRAIL_OFFSET_COUNT = 62 };
#endif

typedef struct {
    u8 modelIndex;
    u8 modelFlags;
    u16 modelFrameQ12;
    u8 drawListMask;
    u8 cameraSelected;
    u8 plainSetupIndex;
    u8 partSetupIndex;
    void *pose;
    s32 objectFlags;
} SceneDrawEntry;


#if defined(__clang__) && defined(__mips__)
_Static_assert(__builtin_offsetof(SceneObject, position) == 8, "player pose origin");
_Static_assert(__builtin_offsetof(SceneObject, rotation) - __builtin_offsetof(SceneObject, position)
               == __builtin_offsetof(CamPose, rot), "player pose rotation");
#endif


typedef struct {
    char pad0[2];
    s16 skyFlags;
    s32 outerSkyColor;
    s32 farColor;
    s16 depthCueNear;
    s16 depthCueFar;
    s16 skyEdge2Y;
    char pad12[2];
    s32 skyColor1;
    s32 oppositeSkyColor1;
    s32 skyColor0;
    s16 skyEdge1Y;
    s16 skyEdge0Y;
    s32 skyColor2;
    s32 oppositeSkyColor2;
    char pad2C[0x12];
    s16 skyReferenceYaw;
} StageEnvironment;

typedef struct {
    s32 minX, maxX, minY, maxY, minZ, maxZ;
} WorldBounds;

typedef struct {
    s32 f0;
    s32 *verts;
    s32 f8;
    s32 *ft4;
    s32 *gt4;
    s16 fallbackLimitY, collisionThresholdY;
} TerrainCell;

#if defined(__clang__) && defined(__mips__)
_Static_assert(__builtin_offsetof(TerrainCell, fallbackLimitY) == 0x14, "terrain bounds after faces");
#endif

typedef struct {
    VECTOR position;
    SVECTOR rotation;
    s32 count;
    DVECTOR points[7];
    s32 tileX, tileZ;
    s32 offsetX, offsetZ;
    s32 startX, startZ;
    s32 endX, endZ; /* exclusive local tile bounds */
    s32 width, height;
    u32 masks[32]; /* only the low width bits of the first height rows are consumed */
    SVECTOR vertices[7];
} TerrainGrid;

#if defined(__clang__) && defined(__mips__)
_Static_assert(__builtin_offsetof(TerrainGrid, endX) == 0x50, "terrain end X");
_Static_assert(__builtin_offsetof(TerrainGrid, endZ) == 0x54, "terrain end Z");
_Static_assert(__builtin_offsetof(TerrainGrid, masks) == 0x60, "terrain row masks");
_Static_assert(__builtin_offsetof(TerrainGrid, vertices) == 0xE0, "terrain vertices");
#endif

/* First three pointers of the 0x44-byte stage block. Object drawing
 * also uses model tables beyond this prefix. */
typedef struct {
    StageEnvironment *environment;
    u16 *tileMap;
    TerrainCell **cellModels;
} StageTerrain;

typedef struct {
    s16 pauseRow;
    s16 confirmRow;
} StageMenuRows;

typedef struct {
    char pad0[4];
    s32 *verts;
} FarModelCastView;

typedef struct {
    char pad0[0x1C];
    u8 horizontalQuadAndSkyPointCount;
} StageEffectSettings;

typedef struct {
    s32 flags;
    s32 sceneState;
    s32 sceneArgument;
    s32 sceneTicks;
    u_long *activeOrderingTable;
    u_long *packetCursor;
    u_long *orderingTables[2];
    u_long *packetBuffers[2];
    StageCamera *activeCamera;
    MATRIX cameraMatrix;
    MATRIX viewMatrix;
    MATRIX lightMatrix; /* Third row holds the gun flash direction. */
    MATRIX lightColorMatrix;
    s32 backColor[3];
    StageCamera camera;
    StageTerrain terrain;
    char pad250[8];
    FarModelCastView **farModels;
    char pad25C[4];
    char *missionData;
    u8 *objectIndices;
    StageEffectSettings *effectSettings;
    u32 *movieCommandSlots;
    char pad270[0x18];
    s16 *rangeThresholds;
    s16 drawOffsetX, drawOffsetY;
    s16 centerOffsetX, centerOffsetY;
    s16 drawX, drawY;
    s16 centerX, centerY;
    StageMenuRows menuRows;
    WorldBounds bounds;
    s32 savedArenaCursor;
} StageScene;

#if defined(__clang__) && defined(__mips__)
_Static_assert(__builtin_offsetof(StageScene, lightMatrix) == 0x6C, "stage light directions");
_Static_assert(__builtin_offsetof(StageScene, lightMatrix.m[2]) == 0x78, "gun flash direction");
_Static_assert(__builtin_offsetof(StageScene, lightColorMatrix) == 0x8C, "stage light colors");
_Static_assert(__builtin_offsetof(StageScene, backColor) == 0xAC, "stage back color");
_Static_assert(sizeof(StageTerrain) == 0xC, "stage terrain prefix");
_Static_assert(__builtin_offsetof(StageScene, terrain) == 0x244, "stage terrain");
_Static_assert(__builtin_offsetof(StageScene, menuRows.confirmRow) == 0x29E, "mission prompt");
_Static_assert(sizeof(StageScene) == 0x2BC, "stage allocation");
_Static_assert(__builtin_offsetof(StageScene, camera) == 0xB8, "stage camera");
_Static_assert(__builtin_offsetof(StageScene, orderingTables) == 0x18, "stage ordering tables");
_Static_assert(__builtin_offsetof(StageScene, packetBuffers) == 0x20, "stage packet buffers");
_Static_assert(__builtin_offsetof(StageScene, cameraMatrix) == 0x2C, "stage rotation");
_Static_assert(__builtin_offsetof(StageScene, viewMatrix) == 0x4C, "transposed view");
_Static_assert(__builtin_offsetof(StageScene, drawX) == 0x294, "stage draw offsets");
_Static_assert(__builtin_offsetof(StageScene, bounds) == 0x2A0, "world bounds");
#endif


/* The resident display uses five entries per table. */
typedef struct {
    s32 state;
    u_long *packets[2];
    u_long ot[2][5];
    u_long *cursor;
    u_long *curOt;
    s16 params[8];
    s16 width, height;
    s32 streamId, mode;
    u_long *strip, *texture;
    s32 countdown;
} StreamDisplay;

/* Only the input display flag at +4 is known. */
typedef struct { char pad0[4]; s32 showInput; } MovieInputState;

typedef struct {
    VECTOR pos;
    char pad10[0x10];
    s32 distance;
    CamPose delta; /* Relative position and rotation. */
    char pad3C[4];
} TargetView;

typedef struct {
    SPRT frameSprite;
    SPRT overlaySprite;
    LINE_F2 leftLine;
    LINE_F2 topLine;
} UpperLeftHudFrame;
typedef UpperLeftHudFrame Unk8005DEFC; /* Earlier header name. */

/* The 0x14-byte records initHudAmmoPackets fills: ten of them, from +0x244 of what func_8005D8F8 sets up. */
typedef struct {
    char pad0[3];
    u8 packetLength;
    char pad4[3];
    u8 code;
    s16 x0;
    s16 y0;
    u8 u0;
    u8 v0;
    s16 clut;
    s16 w;
    s16 h;
} AmmoSpritePacket;

/* What initHudLowerRightFrame draws: two sprites and three lines. */
typedef struct {
    SPRT frameSprite;
    SPRT cornerSprite;
    LINE_F2 bottomLine;
    LINE_F2 verticalLine;
    LINE_F2 rightLine;
} LowerRightHudFrame;
typedef LowerRightHudFrame Unk8005DCA8; /* Earlier header name. */


typedef struct {
    s32 pitchRate;
    char pad4[4];
    s32 yawRate;
    s32 rollRate;
    char pad10[0x2C];
    s32 maxSpeed;
    char pad40[8];
    s32 thrust;
} FlightLimits;

typedef struct {
    union {
        s32 rates[29];
        FlightLimits limits;
    } flight;
    s32 targetHalfAngle, weaponAmmo;
    s16 primaryWeaponSlotCount, alternateWeaponSlotCount;
    s16 primaryTargetRange, alternateTargetRange;
    s32 maxHealth;
    u16 lowMaskHitDamage, highMaskHitDamage;
} AircraftSpec;

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(AircraftSpec) == 0x8C, "aircraft specification stride");
_Static_assert(__builtin_offsetof(AircraftSpec, targetHalfAngle) == 0x74, "flight parameters");
#endif

typedef struct {
    AircraftSpec *aircraftSpec;
    s32 weaponSlotCount, targetHalfAngle, primaryTargetRange, alternateTargetRange;
    s32 maxHealth;
    s32 lockedTargetSlot;
    s32 weaponAmmo;
    s32 busyWeaponSlots;
    s32 damageAndAuthorityFlags;
    s32 groundY;
    s32 groundClearance;
    SVECTOR normal;
    s32 groundSurface;
} PlayerFlightOutput;

typedef struct {
    s16 file;
    u8 first, second;
} StageEntry;

typedef struct {
    s32 damageAndAuthorityFlags;
    VECTOR *position;
    SVECTOR *angles;
    SVECTOR *sightOffset;
    SVECTOR *lookAngles;
    s32 speed, healthRatio, count, targetHalfAngle, marks, dim;
    s32 groundY;
    s32 groundClearance;
    StageCamera *activeCamera;
    struct ChaseView *chaseView;
} MissionHudFrame;

#if defined(__clang__) && defined(__mips__)
_Static_assert(__builtin_offsetof(MissionHudFrame, groundClearance) == 0x30, "HUD ground clearance");
_Static_assert(__builtin_offsetof(MissionHudFrame, chaseView) == 0x38, "HUD chase view");
_Static_assert(sizeof(MissionHudFrame) == 0x3C, "HUD argument");
#endif

typedef struct {
    s32 timerFrames;
    s16 timerMode;
    s16 warningTicks;
    u8 brightRed;
    u8 brightGreen;
    u8 brightBlue;
    u8 dimRed;
    u8 dimGreen;
    u8 dimBlue;
    u8 targetSlot;
    u8 warningState;
    u8 showBallisticImpact;
    u8 digitColor;
    u8 lockedTargetSlot;
    u8 cameraTargetSlot;
    DVECTOR sightCenter;
    s32 sightDepth;
    s32 radarRange;
} SharedHudState;

/* The primitives of the seven parts drawHudInstruments draws, behind one tag. */
/* Input shared by the HUD sprite renderers in drawHudInstruments. */
typedef struct {
    u32 flags;
    s32 altitude;
    s32 speed;
    s32 gauge;
    s32 count, marks, dim;
    u8 lineR, lineG, lineB, pad1F;
    u8 r, g, b, pad23;
    s16 color;
    s16 mode;
    s32 frames;
} HudState;

typedef struct {
    SPRT sprites[13];
    DR_AREA area[2];
} AltitudePackets;

typedef struct {
    SPRT sprites[5];
    POLY_F4 quads[2];
} HudPackets;

typedef struct {
    DR_TPAGE page;
    HudPackets speed;
    AltitudePackets altitude;
    SPRT timer[7];
    AmmoSpritePacket ammo[10];
    SPRT damage[6];
    LowerRightHudFrame lowerRightFrame;
    UpperLeftHudFrame upperLeftFrame;
} HudInstrumentPackets;

/* Allocated by allocatePlayerFlightState. The filter stores the first three
 * controls in a different order from the state and output. */
typedef struct {
    s16 x, y, z, throttle;
} AxisState;

typedef struct {
    s16 f0, f2, x, y, z, fA, fC, throttle;
} AxisOutput;

typedef struct {
    s32 controlFlags, flightMode, modeStep;
    s32 stepProgress; /* Frames spent in the current step. */
    s32 flightEventFlags;
    SVECTOR normal;
    VECTOR contact;
    s32 surface;
    s16 retainedPitchRate, retainedYawRate, retainedRollRate;
    char pad36[2];
    s16 relativeAimPitch, relativeAimYaw, relativeAimRoll;
    char pad3E[2];
    SVECTOR referenceAngles;
    s32 speed;
    s16 controlAuthority;
    s16 modeCounter, f50;
    s16 takeoffVoice;
    s16 damageShakeTicks, gunCooldown;
    u8 primaryWeaponTimers[12];
    u8 alternateWeaponTimers[12];
} PlayerFlightState;

typedef struct {
    u8 data[24];
} __attribute__((packed)) PadAxisOptions;

typedef struct { s16 left, right; } VoiceVolume;

typedef struct {
    u8 sampleIndex, flags, keyOffTimer, state;
    VoiceVolume volume, initialVolume;
    s16 note, initialNote;
    u8 targetLevel, currentLevel;
    s16 levelFramesRemaining;
} GameVoice;

typedef struct {
    char pad0[0x8];
    int positionX;
    int positionY;
    int positionZ;
    char pad14[0x24];
    int velocityX;
    int velocityY;
    int velocityZ;
    char pad44[0x10];
    int motionAndHitFlags;
} PlayerMotionView;
typedef PlayerMotionView Unk80070A34; /* Earlier header name. */

typedef struct {
    void (*f[4])(int *, int);
} PositionEffectDispatch;

typedef struct {
    short count;            
    short limit;            
    char pad[0xC];
    void (*cb)();           
} EffectCallbackView;

/* A slot of the three pools of 32 below. */
typedef struct {
    s32 packedAgeLifetime;
    s32 x;
    s32 y;
    s32 z;
    s16 velocityX;
    s16 velocityY;
    s16 velocityZ;
    s16 motionFlags;
    s16 drawParams;
    s16 baseSize;
} EffectPoint;

/* Three pools with a mask of the slots in use and of those taken since the last clear. */
typedef struct {
    s32 activeMasks[3];
    EffectPoint slots[3][32];
    s32 movieFrameMasks[3];
} EffectPointPool;

typedef struct { u8 data[20]; } EffectParams;

typedef struct GunEffect {
    s32 tick;
    union {
        s32 packed;
        struct { s16 kind, duration; } parts;
    } command;
    union {
        EffectParams bytes;
        struct {
            u16 streakX0, streakY0, streakX1, streakY1;
            s32 flashStartXY, flashEndXY, flashCenterXY;
        } draw;
    } params;
} GunEffect;

/* A slot of the pool at 0x3968 of StageEffects (allocateEffectSlot hands one out). */
typedef struct {
    s16 colorAngleOrCue;
    s16 kind;
    s32 startX;
    s32 startY;
    s32 startZ;
    s32 endX;
    s32 endY;
    s32 endZ;
} LineEffect;

/* A slot of the pool at 0x1098 of StageEffects (reserveEffectPoolSlot hands one out). */
typedef struct {
    s16 age;
    s16 lifetime;
    s32 x;
    s32 y;
    s32 z;
    s16 velocityXOrBurstPitch;
    s16 velocityYOrBurstYaw;
    s16 velocityZOrBurstKind;
    s16 motionFlagsOrBurstSize;
    s16 drawParams;
    s16 baseSize;
} StageParticle;
typedef StageParticle Unk800BCF90_1098; /* Earlier header name. */

/* A slot of the pool at 0x33C0 of StageEffects (reserveEffectPoolSlot hands one out). */
typedef struct {
    s32 packedAgeLifetime;
    s32 x;
    s32 y;
    s32 z;
    s32 packedPitchYawOrCallback;
    s16 drawKind;
    s16 baseSize;
} EffectBurstSlot;

/* A slot of the pool at 0x36C4 of StageEffects (reserveEffectPoolSlot hands one out). */
typedef struct EffectCallbackSlot {
    s16 age;
    s16 lifetime;
    s32 x;
    s32 y;
    s32 z;
    void (*callback)(int, struct EffectCallbackSlot *);
} EffectCallbackSlot;

/* The cast uses packed XYZ triplets. The final triplet ends at the allocation boundary. */
typedef struct {
    s32 active;
    char pad4[2];
    s16 age;
    s32 center[3];
    s32 upper[3];
    s32 lower[3];
} TerrainStrike;

typedef struct {
    s16 noise[0x210];
    u32 packedNoise[0x6A];
    s32 effectFlags;
    s32 gradientStrength;
    SVECTOR flareDirection;
    SVECTOR flareCorners[4];
    SVECTOR flareDirectionQ12;
    EffectPointPool pointPool;
    s32 particleMasks[10];
    StageParticle particles[10][32];
    s32 burstMask;
    EffectBurstSlot bursts[32];
    s32 callbackMask;
    EffectCallbackSlot callbacks[32];
    GunEffect gun;
    s32 lineMasks;
    LineEffect lineEffects[16];
    TerrainStrike strike;
} StageEffects;

/* What emitMovieBurst and emitMovieFramePoint fill a slot from. */
typedef struct {
    char pad0[2];
    s16 ageOrPhase;
    s32 packedAgeLifetimeOrAngles;
    char pad8[2];
    s16 sizeScale;
    s32 originX;
    s32 originY;
    s32 originZ;
} MovieEffectSource;


/* What emitMovieLineEffect fills a slot from. */
typedef struct {
    char pad0[2];
    s16 colorCue;
    u8 startWidth;
    char pad5[1];
    s16 endWidth;
    s32 startX;
    s32 startY;
    s32 startZ;
    s32 endX;
    s32 endY;
    s32 endZ;
} MovieLineParams;

/* Shared vertex for midpoint interpolation and recursive quad subdivision. */
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 clipCode; /* clip code */
    s32 screenXY; /* screen coordinates */
    u32 color;
    s16 depth; /* depth */
    u16 uv;
} CellVertex;

/* A screen point of the scratchpad below, read whole or by half. */
typedef union {
    s32 w;
    struct {
        s16 x;
        s16 y;
    } v;
} PackedScreenCorner;

/* The scratchpad from 0x1F80001C as drawCellSkyBands and what it calls lay it out. */
typedef struct {
    SVECTOR angleOrPoint;
    MATRIX bandRotation;
    u16 projectedEdgeMask;
    char pad2A[2];
    s32 edgeXY[5][2];
    s32 clipEdgeXY[5][2];
    s32 edgeDepthOrCornerCodes[7];
    s32 cornerNclip[5][4];
    PackedScreenCorner screenCorners[4];
    s32 gradient[6]; /* Color 4 includes a flag. Color 5 is the optional outer band. */
    s32 fifthEdgeRadius;
    s32 vertexXY[8];
    s32 vertexColors[9];
    s32 pointOffset[3];
    s32 f164;
    s32 effectFlags;
    s32 enableBand5;
    s32 useMission6Gradient;
} SkyEffectScratch;

#if defined(__clang__) && defined(__mips__)
_Static_assert(__builtin_offsetof(SkyEffectScratch, gradient[4]) == 0x108, "flagged gradient color");
_Static_assert(__builtin_offsetof(SkyEffectScratch, gradient[5]) == 0x10C, "outer color");
_Static_assert(__builtin_offsetof(SkyEffectScratch, edgeXY[4]) == 0x4C, "last source pair");
_Static_assert(__builtin_offsetof(SkyEffectScratch, clipEdgeXY) == 0x54, "projected pairs");
_Static_assert(__builtin_offsetof(SkyEffectScratch, vertexXY) == 0x114, "clipped vertices");
#endif

/* The scratchpad's first words in the same functions: the ordering table and the next free primitive. */
typedef struct {
    u_long *orderingTable;
    u_long *packetCursor;
    s32 cameraX;
    s32 cameraY;
    s32 cameraZ;
    s16 cameraAngleX;
    s16 cameraAngleY;
    s16 cameraAngleZ;
    s16 projectionScale;
} SkyEffectDrawHeader;

/* A projected point: a clip code (-1 when the projection failed), the screen position and a colour. */
typedef struct {
    s32 clipCode;
    s32 screenXY;
    s32 color;
} ProjectedRingPoint;

typedef struct {
    char pad0[0x4C];
    s32 ringXY[20];
} TunnelRing;

typedef struct {
    char pad0[0x20];
    s32 gridOffsetX;
    s32 layerY;
    s32 gridOffsetZ;
} WireGridPosition;

/* Each cell contributes a translation and a model index. Bit 21 ends the list. */
typedef struct {
    s16 v[4];
    u32 id;
} TerrainCastRecord;
#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(TerrainCastRecord) == 12, "terrain cast record stride");
#endif

/* What emitTrailingMovieParticle fills a slot from. */
typedef struct {
    char pad0[2];
    s16 f2;
    s16 f4;
    s16 f6;
    s16 f8;
    s16 sizeScale;
    s32 originX;
    s32 originY;
    s32 originZ;
} MoviePointSource;

/* The third argument of castSegmentAgainstObject. */
typedef struct {
    char pad0[4];
    u8 modelIndex;
    u8 modelFlags;
    u16 modelFrameQ12;
    s32 positionX;
    s32 positionY;
    s32 positionZ;
} CastObjectView;

/* An entry of the position tables schedulePositionEffectGroup spawns from. */
typedef struct {
    s32 x, y, z;
} EffectPosition;

/* A projected point of projectSkyRing: a clip code (-1 when the projection
   failed), the screen position, two shorts and a colour. */
typedef struct {
    s32 clipCode;
    s32 screenXY;
    s16 uOffset;
    s16 vOffset;
    s32 color;
} SkyRingVertex;

/* A line drawGun1TracerLines draws: two screen points, two depths and a state
   (0 unused, negative ends the list). */
typedef struct {
    s32 startXY;
    s32 endXY;
    s16 startDepth;
    s16 endDepth;
    s32 drawLife;
} ProjectedGunTracer;
/* What movieDecoder points to: the state around the DecDCT (MDEC) calls. */
typedef struct {
    u8 inputIndex;
    u8 outputIndex;
    u8 writePage;
    u8 outputDone;
    u8 stopRequested;
    u8 rgb24;
    char pad6[2];
    u_int *input[2];
    u_int *output[2];
    RECT pageRects[2];
    u_short sliceRect[4];
    u_short vlcTable[0x8800];
    s16 frameWidth;
    s16 frameHeight;
    s16 f11034;
    s16 sliceWords;
    s32 streamId;
    s32 streamRingBytes;
    s32 streamRingAddress;
} MovieDecoder;

typedef struct { u8 a, b, c, d; } ObjectLinks;

/* One of the records objectControllers points to, 0xB8 bytes each. */
typedef struct ObjectController {
    s32 flags;
    s16 pitchRate;
    s16 yawRate;
    s16 rollRate;
    char padA[2];
    /* Both stage setup and guidance clear these two words with acceleration. */
    s32 fC, f10;
    s32 forwardAcceleration;
    char pad18[4];
    u8 taskId;
    u8 taskPhase;
    u8 f1E;
    u8 stepTargetSlot;
    VECTOR stepTargetPoint;
    s32 outerHalfWidth;
    s32 innerHalfWidth;
    s32 taskCounter;
    u8 currentActionId;
    u8 requestedActionId;
    u8 actionPhase;
    u8 actionTargetSlot;
    s16 actionCounter;
    char pad42[2];
    VECTOR actionVector;
    char pad54[8];
    union { u32 word; struct { u16 count; s16 timer; } parts; } weaponCounters;
    u8 pursuitTargetSlot;
    u8 speedMode;
    u8 currentSteeringId;
    u8 requestedSteeringId;
    u8 steeringPhase;
    char pad65;
    s16 steeringTicks;
    ObjectPose steeringGoal;
    SVECTOR pendingTurn;
    s32 goalDistance;
    VECTOR localGoalDelta;
    s16 goalAngle;
    char pad9E[2];
    u32 targetDistance;
    VECTOR localTargetDelta;
    s16 targetAngle;
    s16 closeTargetCounter;
} ObjectController;

/* What missionScriptState points to, 0x258 bytes: the addresses resolveMissionScripts makes of the offsets in MissionOffsets. */
typedef struct {
    u8 *initScript;
    u8 *f4;
    u8 *phaseEntryScripts[4];
    u8 *phaseExitScripts[4];
    u8 *firstGoalScripts[4];
    u8 *secondGoalScripts[4];
    u8 *timedScripts[4][16];
    u8 *eventScripts[4];
    s16 timedFrames[4][16];
    u8 *movieCommandEntryScripts[8];
    u8 *movieCommandExitScripts[8];
    u8 *stageMovieEntryScripts[4];
    u8 *stageMovieOrStreamExitScripts[4];
    u8 *guidanceEntryScripts[4];
    u8 *guidanceExitScripts[4];
} MissionScriptState;

typedef struct { u8 objectSlot; u8 triggerKind; s16 scriptOffset; } ObjectScriptBinding;

/* Script offsets are relative to missionOffsets. resolveMissionScripts copies timedFrames directly. */
typedef struct {
    char pad0[4];
    s16 initScriptOffset;
    s16 f6;
    s16 phaseEntryOffsets[4];
    s16 phaseExitOffsets[4];
    s16 firstGoalOffsets[4];
    s16 secondGoalOffsets[4];
    s16 timedScriptOffsets[4][16];
    s16 eventScriptOffsets[4];
    s16 timedFrames[4][16];
    s16 movieCommandEntryOffsets[8];
    s16 movieCommandExitOffsets[8];
    s16 stageMovieEntryOffsets[4];
    s16 stageMovieOrStreamExitOffsets[4];
    s16 guidanceEntryOffsets[4];
    s16 guidanceExitOffsets[4];
    s32 objectScriptCount;
    ObjectScriptBinding objectScripts[1];
} MissionOffsets;
typedef struct {
    u8 targetGroup;
    u8 objectTypeId;
    u8 modelIndex;
    char pad3;
    VECTOR position;
    SVECTOR f14;
    u8 activationFlags;
    u8 modelEnableEvent;
    u8 activationEvent;
    u8 usePlainDrawList;
    u8 kindProfileIndex;
    u8 attackProfileIndex;
    u8 motionProfileIndex;
    u8 frameSequenceIndex;
} SecondaryObjectDef;
typedef struct { s16 initialHitPoints; char pad2; u8 panelCueSelector; u8 radarStyle; u8 useRadarLockBrightness; u8 targetingFlags; u8 markerEnabled; u8 radarEnabled; u8 collisionMode; u8 conditionalUpdates; char padB; s16 weaponHitRadiusBase; s16 playerContactRadiusBase; } ObjectKindProfile;
typedef struct { u8 weaponKind; u8 aimPreset; u16 damage; u32 maxAttackDistance; s16 minRelativePitch; s16 maxRelativePitch; s16 yawWrapThreshold; s16 maxRelativeYaw; s16 gunIntervalTicks; s16 attackPhaseTicks; s16 cooldownTicks; char pad16[2]; } SecondaryAttackProfile;
typedef struct { u8 movementKind; char pad1[0x2F]; } SecondaryMotionProfile;
typedef struct { u8 destructionEffectCode; u8 startTrigger; u8 endMode; u8 frameCount; s16 frameDurations[5]; u8 replacementOrRemoval; u8 terrainChangeIndex; } SecondaryFrameSequence;
/* One of the records secondaryObjectBindings points to, 0x28 bytes each. */
typedef struct {
    char pad0[4];
    SceneObject *sceneObject;
    SecondaryObjectDef *definition;
    ObjectKindProfile *kindParams;
    SecondaryAttackProfile *attackParams;
    SecondaryMotionProfile *movementParams;
    SecondaryFrameSequence *sequenceParams;
    s32 destructionScript;
    s32 onScreenScript;
    s32 positiveArgOnScreenScript;
} SecondaryObjectBinding;

/* What missionPhaseState points to, 0x40 bytes (initMissionScriptState clears it). */
typedef struct {
    s32 eventFlags;
    s32 points;
    s16 guidanceCounter;
    u8 guidanceCounterUp;
    u8 color3PenaltyCount;
    union { s32 word; u16 low; } frames;
    s32 phaseFrame;
    s32 timerFrames;
    s16 eventIntervalFrame;
    s16 blendFrame;
    u8 timerMode;
    u8 f1D;
    u8 firstGoalTarget;
    u8 secondGoalTarget;
    u8 firstGoalCount;
    u8 secondGoalCount;
    u8 scriptCounter;
    u8 nextPhase;
    u8 movieSlot;
    u8 guidanceVariant;
    u8 streamSlot;
    u8 interludeArg;
    u8 savedGuidanceVariant;
    u8 route;
    u8 pendingFlags;
    u8 messageId;
    u8 trackListIndex;
    u8 opponentScore;
    u8 playerScore;
    u8 mode7Result;
    u8 blendActive;
    u8 blendMode;
    s16 blendDuration;
    u8 rankMode;
    u8 rankOneScore;
    u8 rankTwoScore;
    u8 rankPenaltyLimit;
    u16 rankOneThreshold;
    u16 rankTwoThreshold;
    u8 type2DEventCount;
    u8 currentPhase; /* Last phase selected by route 0. */
    u8 transitionCue;
    u8 dispatchCount;
} MissionPhaseState;

typedef struct {
    s32 f0;
    s32 altitudeOffset;
    s32 panel4YThreshold, panel6YThreshold;
    s32 minX;
    s32 maxX;
    s32 minZ;
    s32 maxZ;
    s32 f20;
    s32 phaseFrameLimits[4];
    u8 phaseTimerModes[4];
    s32 phaseCountdownFrames[4];
    u8 phaseMessageIds[4];
} MissionParameters;

#include "ace3/caption_types.h"

enum {
    RADIO_IDLE = 0,
    RADIO_STREAM = 1,
    RADIO_SCRIPT = 2,
    RADIO_WAIT_PANEL = 3
};

/* Radio script entries with equal frames run together. A following frame of -1 ends the list. */
typedef struct { s16 frame; u8 opcode; u8 operand; } RadioCueStep;

typedef struct {
    RadioCueStep *nextStep;
    s16 frame;
    u8 sampleId;
    u8 voiceSlot; /* 0xFF when unassigned. A slot can outlive the script. */
    u8 firstSpriteCode;
    u8 secondSpriteCode;
    char padA[2];
    s32 portraitCode;
} RadioScriptState;

typedef struct {
    u8 targetGroup;
    u8 objectTypeId;
    u8 modelIndex;
    u8 flightProfileIndex;
    VECTOR position;
    SVECTOR rotation;
    u8 activationFlags;
    u8 modelEnableEvent;
    u8 activationEvent;
    char pad1F;
    u8 kindProfileIndex;
    u8 behaviorProfileIndex;
    u8 launcherProfileIndex;
    u8 gunProfileIndex;
    s32 stepIds0To3;
    s32 stepIds4To7;
} PrimaryObjectDef;

#if defined(__clang__) && defined(__mips__)
_Static_assert(__builtin_offsetof(PrimaryObjectDef, targetGroup) == 0, "target group");
_Static_assert(__builtin_offsetof(PrimaryObjectDef, objectTypeId) == 1, "object type");
_Static_assert(__builtin_offsetof(PrimaryObjectDef, modelIndex) == 2, "model index");
_Static_assert(__builtin_offsetof(PrimaryObjectDef, position) == 4, "initial position");
_Static_assert(__builtin_offsetof(ObjectController, fC) == 0xC, "first cleared word");
_Static_assert(__builtin_offsetof(ObjectController, f10) == 0x10, "second cleared word");
_Static_assert(__builtin_offsetof(ObjectController, forwardAcceleration) == 0x14, "acceleration");
_Static_assert(sizeof(ObjectController) == 0xB8, "object controller stride");
#endif
typedef struct {
    s32 flightMode;
    s32 cruiseSpeed;
    s32 maxSpeed;
    s32 minSpeed;
    s32 accelerationLimit;
    u16 bankAngleLimit;
    s16 heightPitchLimit;
    u16 baseRollRate;
    u16 maxPitchRate;
    u16 minPitchRate;
    s16 yawStep;
    char pad20[8];
} PrimaryFlightProfile;
typedef struct {
    u8 behaviorMode, responseScale;
    char pad2[2];
    s32 ceilingY, floorY;
    s16 tracking04TickThreshold;
    u16 playerFollowTicks;
    s16 baseThreatDelayTicks, threatResponseTicks, pursuitCounterLimit, launchDelayTicks;
} PrimaryBehaviorProfile;
typedef struct { u16 launcherKind; u16 damage; s32 targetAngleLimit; u32 rangeLimit; } PrimaryLauncherProfile;
typedef struct { u16 gunKind; u16 damage; u32 rangeLimit; } PrimaryGunProfile;
/* Primary object step. Task 5 indexes objectSteps, task 6 indexes objectPaths. */
typedef struct {
    u8 task, targetSlot, tableIndex;
    char pad3[5];
    VECTOR targetPoint;
    s32 outerHalfWidth, innerHalfWidth; /* X and Z tests in updateTaskBoundsFlags */
} MissionObjectStep;
/* One of the records primaryObjectBindings points to, 0x40 bytes each. */
typedef struct {
    char pad0[4];
    SceneObject *sceneObject;
    ObjectController *controller;
    PrimaryObjectDef *definition;
    ObjectKindProfile *kindParams;
    PrimaryFlightProfile *flightParams;
    PrimaryBehaviorProfile *behaviorParams;
    PrimaryLauncherProfile *launcherParams;
    PrimaryGunProfile *gunParams;
    s32 stepIndex;
    u8 stepIds[8];
    MissionObjectStep *activeStep;
    u8 *destructionScript;
    s32 onScreenScript;
    s32 positiveArgOnScreenScript;
} PrimaryObjectBinding;

/* One of the 0x20-byte steps the tables at 0x800C7110 hold. */
typedef struct {
    u8 f0;
    u8 steeringId;
    char pad2;
    u8 advanceCondition;
    s32 advanceThreshold;
    ObjectPose steeringGoal;
} SteeringStep;
typedef SteeringStep Unk80050FA8; /* Earlier header name. */


typedef struct { u8 mode, reserved, slots[2]; } MissionActorGroup;

/* Byte offsets from the selected mission block. */
typedef struct {
    s32 f0, objectOffset, primaryFlightProfilesOffset;
    s32 scriptDirectoryOffset, missionParametersOffset, radioCuesOffset;
#ifdef REGION_EUR
    s32 displayMessagesOffset;
#endif
} MissionBlock;

#if defined(__clang__) && defined(__mips__)
_Static_assert(__builtin_offsetof(PrimaryFlightProfile, maxSpeed) == 8, "forward speed limit");
_Static_assert(__builtin_offsetof(StageScene, missionData) == 0x260, "mission data");
_Static_assert(__builtin_offsetof(StageScene, objectIndices) == 0x264, "object lookup");
#endif

/* What initMovieDecoderArena fills and configureMovieBuffers copies into MovieDecoder. */
typedef struct {
    s32 rgb24;
    s32 streamId;
    s32 streamRingBytes;
    s32 streamRingAddress;
    u_int *input[2];
    u_int *output[2];
    s16 page0X;
    s16 page0Y;
    s16 page1X;
    s16 page1Y;
} MovieBufferSetup;

/* Shared by the 32 secondary contacts and the 64 object slots. */
typedef struct {
    u8 flags;
    u8 style;
    u8 color;
    u8 lock;
    u8 heading;
    u8 level;
    u8 x;
    u8 y;
    s32 dist;
} RadarBlip;

/* What the pointers at 0x800C67A0 point to. */
typedef struct { u8 markerState; u8 reticleRequestStatus; u8 markerStyleFlags; u8 labelIndex; u8 smallLabelIndex; u8 iconKind; s16 markerSize; s16 projectedX; s16 projectedY; } TargetMarkerSlot;

/* Three bytes at 0x800BCE94, probably fields of a larger record around them. */
typedef struct { u8 firstSpriteCode; u8 secondSpriteCode; u8 f2; } InputSpriteCodes;

/* Kind zero selects a stream. All other kinds index the script steps. */
typedef struct { u8 kind; u8 streamIndex; s16 firstStepIndex; } RadioCueEntry;

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(RadioCueEntry) == 4, "radio cue directory stride");
_Static_assert(sizeof(RadioCueStep) == 4, "radio script step stride");
_Static_assert(sizeof(RadioScriptState) == 0x10, "radio playback allocation");
_Static_assert(__builtin_offsetof(RadioScriptState, voiceSlot) == 7, "radio voice slot");
_Static_assert(__builtin_offsetof(RadioScriptState, firstSpriteCode) == 8, "radio opcode 1 target");
_Static_assert(__builtin_offsetof(RadioScriptState, secondSpriteCode) == 9, "radio opcode 2 target");
#endif

/* A key of the paths at 0x800C6E90: a position and three angles, 0x14 bytes; a position of -1 ends the path. */
typedef struct {
    s32 positionX;
    s32 positionY;
    s32 positionZ;
    s16 rotationX;
    s16 rotationY;
    s16 rotationZ;
    char pad12[2];
} ObjectPathPoint;
typedef ObjectPathPoint Unk800C6E90; /* Earlier header name. */

typedef struct {
    s16 openingTick;
    u8 phase;
    u8 portraitIndex;
    u8 f4;
    char pad5;
    u8 windowWidth;
    u8 windowHeight;
    s16 baseX;
    s16 baseY;
} PortraitState;


typedef struct {
    s32 choiceIndex;
    s32 ticksRemaining;
    PanelIndicator firstMessage;
    PanelIndicator secondMessage;
} PanelMessageSelection;

typedef struct { s16 durationTicks; u8 firstLayoutIndex; u8 secondLayoutIndex; } PanelMessageChoice;

typedef struct {
    char pad0[3];
    u8 f3;
    u8 r0;
    u8 g0;
    u8 b0;
    u8 f7;
    s32 packedScreenPoints[3];
    s32 f14;
} ChasePathPacket;

typedef struct {
    MATRIX rotation;
    s32 targetAngleLimit, targetRangeLimit, closeTargetRange, warningFlags;
} ObjectViewState;
#if defined(__clang__) && defined(__mips__)
_Static_assert(__builtin_offsetof(ObjectViewState, closeTargetRange) == 0x28, "target range");
#endif

typedef struct {
    u32 flags;
    s16 state, delayTicks;
    u8 voiceId, sampleId, portraitSelector;
} PanelCue;

/* One exchange with updatePlayerTargeting. Only flight supplies all four inputs. */
typedef struct {
    s32 weaponAmmo;
    s32 targetHalfAngle;
    s32 primaryTargetRange;
    s32 alternateTargetRange;
    s32 cameraTargetSlot;
    s32 lockedTargetSlot;
} TargetingFrame;

/* Earlier header names used by consumers of the shared layouts. */
typedef SceneObject Unk800BCE4C;
typedef TargetSite Unk800B3B94;
typedef TargetingFrame Unk8003A23C;

/* What the entries of the pointer table at 0x800C6ED0 point to. */
typedef struct {
    s32 trackingFlags;
    s32 playerDistance;
    s32 playerLocalX;
    s32 playerLocalY;
    s32 playerLocalZ;
    char pad14[4];
    s16 angleFromForward;
    s16 tracking04Ticks;
    s16 tracking08Ticks;
    s16 tracking40Ticks;
    s32 projectionFlags;
    s32 onScreenTicks;
} ObjectSlotState;

typedef struct {
    char pad0[4];
    u8 r0;
    u8 g0;
    u8 b0;
    char pad7;
    s16 x0;
    s16 y0;
    u8 u0;
    u8 v0;
    char padE[2];
    s16 w;
    s16 h;
} TargetSpritePacket;

/* The packets targetPacketBase holds, in four runs after its 8-byte head: 0x10, 0x18, 0x14 and 0x14 bytes each. */
typedef struct { u_long f0; char pad4[20]; } TargetLinePacket;

typedef struct {
    u_long f0, f4;
    LINE_F2 linesF2[0x40];
    TargetLinePacket linesF3[0x80];
    TargetSpritePacket labelAndIconSprites[0x40];
    SPRT distanceDigits[4];
} TargetHudPackets;

typedef struct { u8 u; u8 v; u8 width; u8 height; } HudTextureRect;
typedef HudTextureRect Unk800B10CC; /* Earlier header name. */

/* jpn1 little-endian effect record. Each axis shares a word. */
typedef struct {
    u32 header;
    s32 posX:20, velX:12;
    s32 posY:20, velY:12;
    s32 posZ:20, velZ:12;
} PackedEffect;

typedef struct {
    PackedEffect motion;
    u32 lo : 12, hi : 12;
} ExtendedEffect;

typedef struct { void (*f[4])(s32 *, s32 *); } Fns_80081BC8;

typedef struct {
    s32 speed, groundClearance;
    u16 throttle;
    s16 retainedRollRate, retainedPitchRate;
} FlightAudio;

typedef struct {
    int f0;
    u16 left, right;
    short defaultNote;
    u16 sampleNote, adsr1, adsr2;
    u32 address;
} GameSampleDescriptor;

/* The two kinds of record behind guidancePacketBase: 0x14 bytes from +0x1400 and 0x10 bytes from +0xC00. */
typedef struct {
    char pad0[3];
    u8 f3;
    u8 f4;
    u8 f5;
    u8 f6;
    u8 f7;
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
    s16 x2;
    s16 y2;
} GuidanceArrowTriangle;
typedef struct { char pad0[3]; u8 len; u8 r0; u8 g0; u8 b0; u8 code; s16 x0; s16 y0; s16 x1OrWidth; s16 y1OrHeight; } HudLineOrTile;

/* Radar view in scratchpad at 0x1F800100. */
typedef struct {
    s32 worldX, worldZ; /* World X and Z in whole units. */
    s32 sinHeading, cosHeading; /* Sine and cosine with 12 fractional bits. */
    s32 heading;
} RadarTransform;
#if defined(__clang__)
_Static_assert(__builtin_offsetof(RadarTransform, heading) == 0x10, "radar heading");
#endif

/* The 0x14-byte records radarPacketBase holds from +0xC0C (and panelPacketBase from +0): three bytes, two shorts and one more. */
typedef struct {
    char pad0[4];
    u8 r0;
    u8 g0;
    u8 b0;
    char pad7;
    s16 x0;
    s16 y0;
    u8 u0;
    u8 fD;
    s16 fE;
    s16 f10;
    s16 f12;
} PanelFrameSprite;


/* The word is cleared on reset and when the panel finishes opening. */
typedef struct {
    int word;
    u8 state;
    short timer;
} PanelTransition;

/* What guidancePacketBase holds past its 0x18-byte records: the 0x10-byte ones from +0xC00 and the 0x14-byte ones from +0x1400. */
typedef struct { char pad0[0xC00]; HudLineOrTile guidanceLines[128]; } GuidanceLineBuffer;
typedef struct { char pad0[0x1400]; GuidanceArrowTriangle arrowTriangles[4]; } GuidanceArrowBuffer;

typedef struct { u8 baseU; u8 baseV; u8 pad2; u8 digitHeight; s32 digitWidth; } HudDigitStrip;



typedef struct { u8 device, mainMode, lock; } PadMainModeEntry;

typedef struct {
    u8 id;
    u8 state;
    u8 padState;
    u8 pad3;
    PadSample *input;
    u8 actuatorMap[6];
    u8 retry;
    u8 padF;
} GamePadSlot;

typedef struct {
    u8 raw[2][34];
    GamePadSlot slots[8];
    s32 modeMapCount;
    PadMainModeEntry *modeMap;
    s32 mode;
} GamePadState;

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(PadMainModeEntry) == 3, "device, mode and lock");
_Static_assert(__builtin_offsetof(GamePadState, modeMapCount) == 0xC4 &&
               __builtin_offsetof(GamePadState, modeMap) == 0xC8 &&
               __builtin_offsetof(GamePadState, mode) == 0xCC, "pad mode search");
#endif

typedef struct {
    int device;
    short *modes;
} PadModeRecord;

typedef struct {
    u8 motorBit;
    u8 actuator[3];
} PadMotorRecord;

typedef struct { u8 frames, type, strength, reserved; } PadEffect;

typedef struct {
    s32 phase;
    s32 step;
    s32 retryStart;
    s32 discStatus;
    s32 gameBaseSector;
    s32 streamBaseSector;
    s32 gameIndexBase;
    s32 streamIndexBase;
    s32 *tick;
    int deferWhileMdecBusy, result[2];
} CdDriveState;

typedef struct { u8 d[12]; } S12;

/* The second argument of emitLineEffectDisc and emitLineEffectCap: the rotation matrix saved in f0, two angles, and scratch screen points with their clip codes. */
typedef struct {
    s32 f0[8];
    s32 rotationAngle;
    s32 capHalfAngle;
    s32 localXY0;
    s32 localXY1;
    s32 localXY2;
    s32 screenXY0;
    s32 screenXY1;
    s32 screenXY2;
    s32 outcode0;
    s32 outcode1;
} LineCapWork;

/* One end of what drawRoundedLineEffect draws: three packed screen points, each after its clip code (getCenteredScreenOutcode). */
typedef struct { s32 outcode; s32 screenXY; } ProjectedLineVertex;
typedef struct { s32 radius; s32 centerColor; ProjectedLineVertex vertices[3]; } LineEffectEndpoint;

/* The argument of initPictureStreamState. */
typedef struct {
    union {
        s32 word;
        u8 mode;
    } modeWord;
    s32 streamId, ringBytes, ringAddress;
    s16 displayParams[8];
} PictureStreamSetup;


/* The replay camera can follow either subject. Its movement delta and
   the other position contain three words each. The offset uses halfwords. */
typedef struct { s32 position[3]; char pad0C[4]; u16 pitch; u16 yaw; u16 roll; } ReplaySubjectPose;
typedef struct {
    ReplaySubjectPose *subjectPose;
    s32 *otherPosition;
    s32 *subjectDelta;
    s16 *cameraOffset;
} ReplayCameraSubject;

/* Fixed-position tracking starts at phase zero and advances the frame
   counter in phase one. */
typedef struct { s32 phase; s32 positionX; s32 positionY; s32 positionZ; char pad10[4]; s16 angleX; s16 angleY; s16 angleZ; char pad1A[2]; s32 elapsedFrames; s32 durationFrames; s32 variantBits; s32 f28; } ReplayCameraStepState;

/* Kind 1 sends the generated pose through smoothReplayPose before use. */
typedef struct {
    s32 (*step)(ReplayCameraSubject *, ReplayCameraStepState *, s32);
    s16 limit;
    s16 kind;
} CamMode;

/* The 0x20-byte records replayRing holds from +0x818 (one per object), and sceneObjectSlots[i] points to the same shape. */
typedef struct {
    u32 flags;
    union {
        struct { u8 f4, f5; s16 f6; } fields;
        u32 word;
    } state;
    s32 poseWords[6];
} ReplayObjectRecord;

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(ReplayObjectRecord) == 0x20, "replay entry stride");
_Static_assert(__builtin_offsetof(ReplayObjectRecord, poseWords) == 8, "replay position");
#endif

/* What replayRing points to. */
typedef struct {
    int retainedFrameCount;
    int *bufferBase, *wrapLimit, *writeCursor, *oldestCursor;
    int frameMarkerSeen;
    int records[64][8];
    ReplayObjectRecord objectBaseline[64];
    int playbackFrame;
    int *readCursor;
    ReplayObjectRecord playback[64];
    int playerDelta[3], pad182C;
    int targetDelta[3], pad183C;
    int requestedTarget, activeTarget, targetDelay;
    int recordingTarget;
    int saved[64][8];
    u32 bytes;
} ReplayRing;

/* Narrow trails store two endpoints. Neither writer touches fC or f1C. */
typedef struct {
    s32 point0X, point0Y, point0Z, fC;
    s32 point1X, point1Y, point1Z, f1C;
} NarrowMessageSample;

typedef struct {
    s32 nextSample, oldestSample;
    s32 sampleAges[32], sampleCountdowns[32];
    NarrowMessageSample samples[32];
} NarrowMessageChannel;

/* Wide trails store the center and three edges. Each fourth word is retained. */
typedef struct {
    s32 centerX, centerY, centerZ, fC;
    s32 edge1X, edge1Y, edge1Z, f1C;
    s32 edge2X, edge2Y, edge2Z, f2C;
    s32 edge3X, edge3Y, edge3Z, f3C;
} WideTrailSample;

typedef struct {
    s32 nextSample, oldestSample;
    s32 sampleAges[32], sampleCountdowns[32];
    WideTrailSample samples[32];
} WideMessageChannel;

/* Each mask tracks allocated channels. Each object slot holds a channel or -1. */
typedef struct {
    u32 wideChannelMask;
    WideMessageChannel wideChannels[32];
    s8 wideSlots[32];
    u32 narrowChannelMask;
    NarrowMessageChannel narrowChannels[32];
    s8 narrowSlots[32];
} MessageChannels;

#if defined(__clang__) && defined(__mips__)
_Static_assert(__builtin_offsetof(ReplayRing, readCursor) == 0x101C, "replay readCursor");
_Static_assert(__builtin_offsetof(ReplayRing, playback) == 0x1020, "replay playback");
_Static_assert(__builtin_offsetof(ReplayRing, playerDelta) == 0x1820, "replay playerDelta");
_Static_assert(__builtin_offsetof(ReplayRing, targetDelta) == 0x1830, "replay targetDelta");
_Static_assert(__builtin_offsetof(ReplayRing, requestedTarget) == 0x1840, "replay requestedTarget");
_Static_assert(__builtin_offsetof(ReplayRing, activeTarget) == 0x1844, "replay activeTarget");
_Static_assert(__builtin_offsetof(ReplayRing, targetDelay) == 0x1848, "replay targetDelay");
_Static_assert(sizeof(NarrowMessageSample) == 0x20, "narrow sample");
_Static_assert(sizeof(WideTrailSample) == 0x40, "wide sample");
_Static_assert(sizeof(NarrowMessageChannel) == 0x508, "narrow channel");
_Static_assert(sizeof(WideMessageChannel) == 0x908, "wide channel");
_Static_assert(__builtin_offsetof(MessageChannels, narrowChannelMask) == 0x12124, "narrow mask");
_Static_assert(__builtin_offsetof(MessageChannels, narrowChannels) == 0x12128, "narrow channels");
_Static_assert(__builtin_offsetof(MessageChannels, wideSlots) == 0x12104, "wide channel slots");
_Static_assert(__builtin_offsetof(MessageChannels, narrowSlots) == 0x1C228, "narrow channel slots");
_Static_assert(sizeof(MessageChannels) == 0x1C248, "channel allocation");
#endif

/* The second argument of panGameVoiceByDirection: a radius-like word and an angle in halfword units. */
typedef struct {
    s32 distance;
    s32 closingDelta;
    u16 listenerAngle;
    s16 blendOffset;
} VoiceSourceMotion;

typedef struct {
    u8 width, height, rows;
    u8 r, g, b;
    u8 semi, x;
    u16 y[3];
    u8 duration, flags;
    u16 source, pad12;
} InputLayout;

typedef struct { u8 u, v, width, height; } InputRect;

/* Three input slots. The little-endian word also includes previous[0]. */
typedef struct {
    s32 layoutId;
    union {
        struct {
            u8 held[3];
            u8 previous[3];
            s16 frames[3];
        } slots;
        u32 word;
    } input;
    s32 layoutX, layoutY;
    s16 f18, f1A;
    s16 texturePage, f1E;
} InputSpriteState;

/* The second argument of updateApproachSound (approachWarningVoice): a voice slot with its state byte and counters. */
typedef struct {
    u8 triggered;
    u8 nonnegativeSample;
    u8 negativeSample;
    u8 voiceIndex;
    s16 distanceLimit;
    u8 closingThreshold;
} ApproachVoiceState;

/* Stream headers and sector payloads occupy separate parts of the same buffer. */
typedef struct {
    s32 headerWords, payloadWords, mode, count;
    s32 *headers, *payloads;
    s32 writeSectorOffset;
    s32 *writeChunkHeader, *writeChunkPayload;
    s32 lastChunkKey, lastSectorIndex;
    s32 *writeSectorHeader, *writeSectorPayload;
    s32 readyChunkCount, readSectorOffset;
    s32 *readHeader, *readPayload;
} StreamCursor;

typedef struct {
    u32 busy;
    s32 slots[32][4];
} StreamChannels;

typedef struct {
    s32 count;
    u8 ids[3][4];
} ChannelMap;

/* 8002F9AC initializes three channels and two effect states per slot.
 * The last four parameters are read as bytes at even offsets. */
typedef struct {
    u8 samples[3];
    u8 alternate[2];
    u8 levelThreshold;
    s16 distanceLimit;
    u8 counts[4];
    u8 parameters[8];
} TrackedVoicePreset;

typedef struct {
    unsigned char flags;
    unsigned char idx;
    unsigned char n1;
    unsigned char n2;
    short a;
    short b;
    short c;
    short d;
} EffA;

typedef struct {
    s32 pendingVoiceFlags, preset;
    s32 objectIndex;
    ObjectPose pose;
    VoiceSourceMotion direction;
    u8 alternate[8];
    EffA firstEffect, thirdEffect;
    VoiceVolume firstVolume, secondVolume, thirdVolume;
} TrackedSlot;

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(ParticleRequest) == 16, "particle request stride");
_Static_assert(sizeof(WeaponProjectile) == 0xA4, "effect slot stride");
_Static_assert(__builtin_offsetof(WeaponProjectile, positionX) == 0x1C, "effect position");
_Static_assert(__builtin_offsetof(WeaponProjectile, normal) == 0x10, "retained projectile normal");
_Static_assert(__builtin_offsetof(WeaponProjectile, sourceFlags) == 0x6C, "projectile source");
_Static_assert(__builtin_offsetof(WeaponProjectile, targetSlotOrFlags) == 0x70, "projectile target");
_Static_assert(__builtin_offsetof(WeaponProjectile, targetPosition) == 0x74, "projectile position pointer");
_Static_assert(__builtin_offsetof(WeaponProjectile, targetVelocity) == 0x78, "projectile velocity pointer");
_Static_assert(__builtin_offsetof(ParticlePools, weaponProjectiles) == 0xC8, "weapon projectile array");
_Static_assert(__builtin_offsetof(ParticlePools, weaponProjectileMask) == 0x1548, "weapon projectile mask");
_Static_assert(__builtin_offsetof(WeaponProjectile, effectDelayDivisor) == 0xA0, "delay divisor");
_Static_assert(__builtin_offsetof(ParticlePools, delayedEffects) == 0x33E4, "delayed effects");
_Static_assert(__builtin_offsetof(ParticlePools, requestCount) == 0x154C, "request count");
_Static_assert(__builtin_offsetof(ParticlePools, requests) == 0x1550, "launch queue");
_Static_assert(__builtin_offsetof(ParticlePools, gunShots) == 0x15D0, "particle pool");
_Static_assert(sizeof(ParticlePools) == 0x3564, "effects allocation");
_Static_assert(sizeof(EffectCallbackSlot) == 20, "callback slot");
_Static_assert(sizeof(ChannelMap) == 16, "channel map");
_Static_assert(sizeof(TrackedSlot) == 0x5C, "tracked slot stride");
_Static_assert(__builtin_offsetof(TrackedSlot, pose) == 0xC, "object pose");
_Static_assert(__builtin_offsetof(TrackedSlot, direction) == 0x24, "initialization");
_Static_assert(__builtin_offsetof(TrackedSlot, firstVolume) == 0x50, "volume history");
_Static_assert(sizeof(ObjectPose) == 24, "pose stride");
#endif

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 uv;
    int rgb;
} AvgS;

typedef struct { s32 modes[3]; } CameraModeTable;

typedef struct {
    s32 positionX, positionY, positionZ;
    char pad[4];
    u16 angleX, angleY, angleZ;
} T_796B8;

typedef struct {
    s32 deltaX, deltaY, deltaZ;
} T2_796B8;

typedef struct {
    s32 positionX, positionY, positionZ;
    char pad[4];
    s16 angleX, angleY, angleZ;
} D_796B8;

typedef struct {
    u32 flags;
    char pad4[0x128];
    u32 pressed;
    u32 pressedOrRepeat;
#ifdef REGION_INTERNATIONAL
    char pad134[0x26D];
#else
    char pad134[0x269];
#endif
    u8 targetTrackingCameraEnabled;
    u8 hudHidden;
} PadX;

typedef struct {
    s32 x, y, z;
} V3_800711FC;

typedef struct { void (*w[21])(int, int, int); } Tbl80089BB4;

typedef struct {
    u8 sound;
    u8 voice;
    s16 frames;
} QueuedSound;

typedef struct {
    u8 id, pad;
    s16 frames;
} SoundTimer;

typedef struct {
    u8 pad0[2];
    u8 b2;
    u8 pad3[13];
    int x : 12;
    int y : 12;
} S_800809F0;

#endif /* ACE3_STRUCTS_H */
