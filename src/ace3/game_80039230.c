#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

/* Opcode zero terminates the list before dispatch. */
void *(*movieCommandHandlers[9])(void *) = {
    func_800393B0, readMovieCameraPose, readMovieSlotPoseAndFlag,
    readSlotPose, readMovieEffectCommand, func_80039230,
    func_80039380, readCameraCommand, func_80039388,
};

s16 movieStreamIds[96] = {
    0x1847, 0x1848, 0x1849, 0x1849, 0x184A, 0x184B, 0x184C, 0x184E,
    0x184F, 0x1850, 0x1851, 0x1852, 0x1853, 0x1853, 0x1854, 0x1855,
    0x1856, 0x1857, 0x1858, 0x1859, 0x185A, 0x185B, 0x185C, 0x185D,
    0x185E, 0x185E, 0x185F, 0x1860, 0x1861, 0x1862, 0x1863, 0x1864,
    0x1864, 0x1864, 0x1865, 0x1866, 0x1867, 0x1868, 0x1869, 0x186A,
    0x186B, 0x186C, 0x186D, 0x186D, 0x186E, 0x186F, 0x1870, 0x1871,
    0x1872, 0x1872, 0x1872, 0x1873, 0x1874, 0x1875, 0x1876, 0x1877,
    0x1878, 0x1879, 0x187A, 0x187A, 0x187B, 0x187C, 0x187D, 0x187D,
    0x187E, 0x187F, 0x1880, 0x1881, 0x1882, 0x1883, 0x1883, 0x1884,
    0x1885, 0x1886, 0x1887, 0x1889, 0x188A, 0x188B, 0x188C, 0x188D,
    0x188E, 0x188F, 0x188F, 0x188F, 0x1890, 0x1891, 0x1892, 0x1893,
    0x1896, 0x1897, 0x1898, 0x1899, 0x1894, 0x1895, 0x184D, 0x1888,
};

u8 movieSlotIndices[96] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 2, 0, 0, 0,
    1, 0, 1, 0, 0, 0, 1, 2, 3, 0, 0, 1, 2, 0, 0, 1,
    0, 1, 0, 1, 2, 0, 1, 0, 1, 2, 0, 1, 0, 1, 0, 1,
    2, 0, 0, 0, 1, 2, 0, 1, 2, 3, 0, 1, 0, 1, 0, 0,
    0, 1, 0, 1, 0, 1, 2, 0, 0, 1, 2, 0, 0, 1, 2, 0,
    1, 0, 0, 0, 0, 1, 2, 0, 0, 0, 1, 0, 0, 1, 1, 3,
};

volatile int D_800BCF78;

extern void emitMovieFramePoint(Unk8009351C *, int);
extern void emitMovieBurst(Unk8009351C *, int);
extern void emitSeededMoviePoints(Unk80093324 *, int, int);
extern void emitShortMoviePoint(void *);
extern void emitDelayedMoviePoint(Unk80093324 *);
extern void emitRisingMoviePoint(Unk8009351C *);
extern void emitMovingMoviePoint(Unk80093324 *);
extern void emitTrailingMovieParticle(Unk80093324 *, int);
extern void emitScatteredMovieParticles(Unk80093324 *, int);

void *func_80039230(void *command)
{
    char *p = command;
    unsigned op;

    op = *(unsigned *)p >> 8;
    op &= 0x1F;

    switch (op) {
    case 0: case 1: case 2: case 3: case 4: case 5:
        emitMovieFramePoint((Unk8009351C *)p, op);
        break;
    case 8: case 9:
        emitMovieBurst((Unk8009351C *)p, op - 8);
        break;
    case 10:
        emitSeededMoviePoints((Unk80093324 *)p, *(short *)(p + 8), 0);
        break;
    case 11:
        emitSeededMoviePoints((Unk80093324 *)p, *(short *)(p + 8), 1);
        break;
    case 12:
        emitSeededMoviePoints((Unk80093324 *)p, *(short *)(p + 8), 2);
        break;
    case 13: case 17:
        emitShortMoviePoint(p);
        break;
    case 14: case 18: case 19:
        emitDelayedMoviePoint((Unk80093324 *)p);
        break;
    case 15:
        emitRisingMoviePoint((Unk8009351C *)p);
        break;
    case 20:
        emitMovingMoviePoint((Unk80093324 *)p);
        break;
    case 21:
        emitTrailingMovieParticle((Unk80093324 *)p, 0);
        break;
    case 22:
        emitTrailingMovieParticle((Unk80093324 *)p, 1);
        break;
    case 23:
        emitTrailingMovieParticle((Unk80093324 *)p, 2);
        break;
    case 31:
        emitScatteredMovieParticles((Unk80093324 *)p, 4);
        break;
    default:
        break;
    }
    return p + 0x18;
}

void *func_80039380(void *arg0)
{
    return (u8 *)arg0 + 4;
}

void *func_80039388(void *arg) {
    void *s0;

    s0 = arg;
    emitMovieLineEffect(s0);
    return (u8 *)s0 + 0x20;
}

void *func_800393B0(void *p)
{
    return (u32 *)p + 1;
}

void *func_800393B8(void *a)
{
    int v;

    while ((v = *(int *)a & 0x7F) != 0) {
        a = movieCommandHandlers[v](a);
    }
    return a;
}

void func_80039420(s32 result)
{
    D_800BCF78 = 1;
}

StageScene *stageScene;
GameDisplayState *gameDisplayState;
u32 D_800BCF60;
int D_800BCF64, D_800BCF6C, movieSkipRequested;
union { int value; u16 low; } D_800BCF68;
unsigned short D_800BCF74;
extern void setMovieCameraMode(void);
extern int initMovieSounds(void);
extern void resetEffectPools(void);

void func_80039430(void) {
    int idx;
    int **tbl;
    void *p;
    int h;
    int k;

    D_800BCF60 = 0x80201000;
    tbl = (int **)stageScene->f26C;
    D_800BCF68.value = *tbl[movieSlotIndices[gameDisplayState->stageIndex]] - 1;
    D_800BCF74 = D_800BCF68.low;
    movieSkipRequested = 0;
    setMovieCameraMode();
    stageScene->flags |= 1;
    gameDisplayState->f0 |= 0x10000000;
    requestStreamReset(0, 0);
    p = allocResidentBytes(0x48C0);
    k = gameDisplayState->stageIndex;
    D_800BCF78 = 0;
    enqueueStreamPlayback(movieStreamIds[k],
                  (int)p, 0x48C0, 0x3000, func_80039420);
    initMovieSounds();
    resetEffectPools();
    resetMessageChannels();
    resetParticlePools();
    setInputSpriteLayout(1, 0, 0);
    h = gameDisplayState->f3AC;
    D_800BCF6C = 0;
    if (h != 0) {
        idx = gameDisplayState->stageIndex;
        switch (idx) {
        case 5: case 15: case 19: case 21: case 37: case 39: case 40:
        case 46: case 54: case 60: case 72: case 75: case 76: case 84:
        case 88: case 89: case 90: case 92: case 93:
            requestSceneChange(0x40, stageScene->sceneArgument);
            D_800BCF64 = 5;
            return;
        }
    }
    requestSceneChange(0x20, stageScene->sceneArgument);
    D_800BCF64 = 0;
}

extern void clearActiveEffectMask(void);
extern void clearObjectDrawFlags(void);
extern void restoreSceneAfterMovie(int);

void func_800395D4(void)
{
    u8 idx;
    u32 *base;
    GameDisplayState *p;
    int flag;

    requestStreamReset(0, 0);
    idx = movieSlotIndices[gameDisplayState->stageIndex];
    base = stageScene->f26C;
    D_800BCF60 = base[idx] + 4;
    clearActiveEffectMask();
    clearObjectDrawFlags();
    func_800393B8((void *)D_800BCF60);
    setInputSpriteLayout(0xFF, 0, 0);
    stopMovieSounds();
    p = gameDisplayState;
    p->f0 &= ~0x10000000;
    switch (p->stageIndex) {
    case 2:
    case 4:
    case 0x14:
    case 0x1E:
    case 0x44:
    case 0x55:
        flag = 1;
        break;
    default:
        flag = 0;
        break;
    }
    restoreSceneAfterMovie(flag);
}

extern void updateMovieTransition(void);
extern int getReadyStreamChunkCount(void);
extern void clearMovieFrameEffects(void);
extern void stepRedMoviePulse(int t);
extern void func_80094380(int a0);

/* The movie stream being played: its data, its header, the frames in the
 * current chunk, the frame within the chunk, and a wait counter. */
u_int *D_800BCF80;
Unk8002B9EC *D_800BCF84;
static s16 movieChunkFrames;
static s16 movieChunkIndex;
static s32 movieWaitTicks;

void func_800396E8(void)
{
    s32 mode;
    s32 ready;
    s32 size;

    mode = stageScene->sceneState;
    if (mode == 0x10) {
        func_80039430();
        updateMovieTransition();
        movieChunkIndex = 0;
        movieWaitTicks = 0;
        return;
    }
    if (mode == 0x40) {
        updateMovieTransition();
        func_800395D4();
        D_800BCF64 = 0;
        return;
    }
    if (D_800BCF74 < 0x17) {
        setInputSpriteLayout(0xFF, 0, 0);
    }
    updateMovieTransition();
    ready = getReadyStreamChunkCount();
    if (D_800BCF6C != 0) {
        if (ready < 2 && D_800BCF78 != 1) {
            D_800BCF6C = 0;
            return;
        }
        if (movieChunkIndex == 0) {
            if (acquireStreamChunk(&D_800BCF80, &D_800BCF84)) {
                D_800BCF6C = 0;
                if (D_800BCF78 == 0) {
                    return;
                }
                D_800BCF64 = 5;
                requestSceneChange(0x40, stageScene->sceneArgument);
                return;
            }
            movieChunkFrames = (u8)D_800BCF84->f8;
        }
        D_800BCF60 = (u32)D_800BCF80 + movieChunkIndex * 0x23C;
        D_800BCF74 = D_800BCF84->f6 - movieChunkIndex;
        if (gameDisplayState->stageIndex == 0x26) {
            stepRedMoviePulse(D_800BCF68.value - D_800BCF74 + 2);
        } else if (gameDisplayState->stageIndex == 0x48) {
            func_80094380(D_800BCF68.value - D_800BCF74 + 2);
        }
    } else {
        if (ready >= 4 || D_800BCF78 == 1) {
            D_800BCF6C = 1;
            movieChunkIndex = 0;
            movieWaitTicks = 0;
            if (D_800BCF64 == 0) {
                D_800BCF64 = 1;
            }
            return;
        }
        if (++movieWaitTicks < 0x96) {
            return;
        }
        D_800BCF64 = 5;
        requestSceneChange(0x40, stageScene->sceneArgument);
        return;
    }
    clearActiveEffectMask();
    clearObjectDrawFlags();
    size = *(s32 *)D_800BCF60;
    clearMovieFrameEffects();
    func_800393B8((void *)(D_800BCF60 + 4));
    updateStageEffects();
    mode = gameDisplayState->stageIndex;
    if (mode != 0x4B && mode != 0x25) {
        applyMovieSlots((void *)(D_800BCF60 + ((u32)size >> 2 << 2)));
    }
    movieChunkIndex++;
    if (movieChunkIndex >= movieChunkFrames) {
        releaseStreamChunk(D_800BCF84);
        movieChunkIndex = 0;
    }
}
