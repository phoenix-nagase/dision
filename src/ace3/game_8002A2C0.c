#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"
#include "psyq/libspu.h"
#include "psyq/libpress.h"
#include "psyq/libgte.h"
#include "psyq/inline_c.h"

/* These pointers use GP-relative addressing in this unit. */
CdDriveState *cdDriveStatePtr;
CdReadRequest *cdReadRequestPtr;
StreamChannels *streamChannelsPtr;
StreamQueue *streamQueuePtr;

#if defined(__clang__) && defined(__mips__)
_Static_assert(__builtin_offsetof(StreamCommand, complete) == 0x10, "stream completion");
_Static_assert(sizeof(StreamCommand) == 20, "stream command stride");
_Static_assert(__builtin_offsetof(CdDriveState, tick) == 0x20, "disc tick source");
_Static_assert(__builtin_offsetof(StreamQueue, priority) == 0x14C, "priority command");
_Static_assert(__builtin_offsetof(StreamQueue, mono) == 0x160, "command end");
_Static_assert(sizeof(InputLayout) == 20, "input table stride");
_Static_assert(__builtin_offsetof(InputLayout, source) == 0x10, "input source");
_Static_assert(__builtin_offsetof(InputSpriteState, f18) == 0x18, "input dimensions");
_Static_assert(__builtin_offsetof(InputSpriteState, input.slots.frames) == 0xA, "hold times");
#endif
extern SpuCommonAttr gameSpuCommon;
extern VECTOR slotOrigin;
extern short audioPitchCurve[512];
/* The target reaches these bytes with %gp_rel, so they must be small-data
   objects known to this compilation unit, not mere extern declarations
   (which gcc 2.8.1 addresses with lui/%lo). Tentative definitions put them
   in .sbss and give the $gp-relative form without emitting text bytes. */
u8 engineVoiceSlot0;
u8 engineVoiceSlot1;
u8 engineVoiceSlot2;
extern SpuReverbDepth gameReverb;
static GameSampleDescriptor gameSampleDescriptors[144];
#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(gameSampleDescriptors) == 0xB40, "record table extent");
#endif
InputSpriteCodes inputSpriteCodes;
extern InputLayout inputLayouts[11];
extern InputRect inputSpriteRects[30];
InputSpriteState *inputSpriteState;
s32 lastInputStreamWord;
u8 inputSpritesEnabled;
u8 inputPortraitCode;
u8 inputStreamBits2To4;
StreamCursor *streamCursorPtr;
extern QueuedSound queuedSounds[32];
unsigned char soundQueueReadIndex;
unsigned char soundQueueWriteIndex;
unsigned char engineVoicesStarted;
unsigned char engineSampleId0;
unsigned char engineSampleId1;
unsigned char engineSampleId2;

/* The file labels precede the CD state jump tables. The directory search
 * reads the four names in the reverse of their storage order. */
const char cdMissingFile[] = "ERR : File Not Found.[%s]\n";
const char cdStreamData[] = "\\ACE.SPB;1";
const char cdGameData[] = "\\ACE.BPB;1";
const char cdStreamIndex[] = "\\ACE.SPH;1";
const char cdGameIndex[] = "\\ACE.BPH;1";
const char cdBadMagic[] = "KCD : Error ID %08x != %08x\n";
const char cdBadGameCode[] = "KCD : Error SBCODE != %08x\n";
const char cdBadStreamCode[] = "KCD : Error SPCODE != %08x\n";
const char cdFreeRingError[] = "ERR : KCdStFreeRing %d:(%08x:%08x) %02x %02x %02x\n";
const char *cdArchiveNames[4] = {
    cdGameIndex, cdStreamIndex, cdGameData, cdStreamData
};

const char cdRingCursor[16] = "      %08x\n";

#include "psyq/libcd.h"
#include "psyq/stdio.h"

extern void beginCdStop(void);
extern s32 stepCdStop(void *);
extern s32 stepCdRecovery(u_char *r);
extern s32 loadCdArchiveIndices(void);

void stepCdDrive(void)
{
    s32 r, s, q;

    switch (cdDriveStatePtr->phase) {
    case 0:
        if (*(u_char *)cdDriveStatePtr->result & 0x10) {
            cdDriveStatePtr->discStatus = 4;
            beginCdStop();
        } else {
            r = 0;
            s = CdSync(1, (u_char *)cdDriveStatePtr->result);
            if (cdReadRequestPtr->poll) {
                r = cdReadRequestPtr->poll(s);
            }
            if (cdReadRequestPtr->flags & 0x10) {
                if (r == 0) {
                    if (cdReadRequestPtr->timeoutCounter-- <= 0) {
                        cdReadRequestPtr->state = 0xFF;
                        cdReadRequestPtr->flags = (cdReadRequestPtr->flags | 0x20) & ~0x10;
                        CdControlF(9, 0);
                    }
                }
            }
        }
        break;
    case 1:
        break;
    case 2:
        if (stepCdStop(cdDriveStatePtr->result) == 1) {
            cdDriveStatePtr->phase = 3;
            cdDriveStatePtr->step = 0;
        }
        break;
    case 3:
        q = stepCdRecovery((u_char *)cdDriveStatePtr->result);
        if (q < 0) {
            cdDriveStatePtr->phase = 2;
            cdDriveStatePtr->step = 0;
        } else if (q == 1) {
            cdDriveStatePtr->phase = 4;
            cdDriveStatePtr->step = 0;
        }
        break;
    case 4:
        if (*(u_char *)cdDriveStatePtr->result & 0x10) {
            beginCdStop();
        } else {
            q = loadCdArchiveIndices();
            if (q == 1) {
                cdDriveStatePtr->phase = 0;
                cdDriveStatePtr->step = 0;
            } else if (q < 0) {
                cdDriveStatePtr->phase = 2;
                cdDriveStatePtr->step = 0;
            }
        }
        break;
    }
}

/* The drive supplies 150 sectors per second. Europe counts 50 ticks
 * per second and the other releases count 60. Keep the retail rounding. */
#ifdef REGION_EUR
#define SECTOR_TICKS(sectors) ((sectors) / 3)
#define TICK_SECTORS(ticks) ((ticks) * 3)
#else
#define SECTOR_TICKS(sectors) ((sectors) * 6 / 15)
#define TICK_SECTORS(ticks) (((ticks) * 5) >> 1)
#endif

/* The stream request's poll routine: called with the drive status, it tracks
 * the read position against the tick counter, pauses the drive when the data
 * is in or the request was cancelled, and returns 1 once it has done so. */
s32 pollCdStream(s32 status)
{
#define REQ cdReadRequestPtr
#define CDS cdDriveStatePtr
    CdReadRequest *r;
    s32 done;

    if (REQ->flags & 0x1000000) {
        if (~REQ->flags & 0x40000000) {
            REQ->f28 = REQ->lastSector + TICK_SECTORS(*CDS->tick - REQ->lastSectorTick);
        }
        if (REQ->flags & 0x10) {
            REQ->flags &= ~0x10;
        }
        if (REQ->remaining <= 0 || *CDS->tick >= REQ->deadlineTick) {
            if (status == 2 && (~REQ->flags & 0x40000000)) {
                setSpuCdMixMuted(1);
                REQ->remaining = 0;
                CdReadyCallback(0);
                CdControlF(9, 0);
                return 1;
            }
        }
        if ((REQ->flags & 0x40) && status == 2) {
            REQ->flags &= ~0x40;
            if (~REQ->flags & 0x40000000) {
                REQ->flags |= 0x40000000;
            }
            CdControlF(9, 0);
            return 1;
        }
        r = REQ;
        if (~r->flags & 0x40000000) {
            s32 t = r->lastSector - r->startSector;

            t = SECTOR_TICKS(t);
            r->streamTicks = t + *CDS->tick - r->lastSectorTick;
        }
    } else {
        done = 0;
        if (REQ->flags < 0) {
            if (~REQ->flags & 0x40000000) {
                done = *CDS->tick >= REQ->deadlineTick;
            }
            if ((~REQ->flags & 0x40000010) == 0x40000010) {
                REQ->timeoutCounter--;
                if ((~*(u8 *)CDS->result & 2) || REQ->timeoutCounter <= 0) {
                    done = 1;
                }
            }
        }
        if (done) {
            CdReadRequest *q;

            setSpuCdMixMuted(1);
            REQ->remaining = 0;
            CdReadyCallback(0);
            REQ->flags &= 0x7FFFFFFF;
            CdSyncCallback(0);
            q = REQ;
            q->poll = 0;
            streamChannelsPtr->busy = 0;
            if (q->complete != 0) {
                q->complete(-1);
            }
            if (CdControl(9, 0, (u_char *)CDS->result) == 0) {
                CdReset(0);
            }
            return 1;
        }
    }
    return 0;
#undef REQ
#undef CDS
}

s32 pollCdStream(s32);
void initStreamRing(s32 *base, s32 size, s32 mode);
void clearStreamRingStates(void);

#define REQ cdReadRequestPtr
#define CDS cdDriveStatePtr

s32 submitCdIndexEntry(u32 *entry, s32 arg1, s32 arg2, void (*done)(s32), s32 flags)
{
    s32 sync;
    s32 kind;
    s32 tick;
    s32 wait;

    if (CDS->phase != 0) {
        return -1;
    }
    sync = CdSync(1, (u_char *)CDS->result);
    if (sync != 2) {
        return 0;
    }
    if ((s32)entry[0] >= 0) {
        streamChannelsPtr->busy = 0;
        done(-3);
        return 1;
    }
    CDS->deferWhileMdecBusy = 0;
    REQ->flags = 0;
    REQ->startSector = entry[1];
    REQ->streamTicks = 0;
    REQ->f34 = 0;
    REQ->complete = done;
    kind = (entry[0] >> 27) & 3;
    tick = *CDS->tick;
    switch (kind) {
    case 0:
        REQ->advance = advanceCdRead;
        REQ->poll = 0;
        REQ->readCursor = arg1;
        REQ->remaining = entry[0] & 0x7FFFF;
        REQ->endSector = REQ->startSector + (s32)((entry[0] & 0x7FFFF) - 1) / 512;
        break;
    case 1:
        REQ->advance = advanceCdStream;
        REQ->poll = pollCdStream;
        REQ->readCursor = arg1;
        REQ->flags |= 0x2000;
        REQ->filterByte0 = 1;
        REQ->channel = (entry[0] >> 19) & 0x1F;
        REQ->remaining = (entry[0] & 0x7FFFF) << ((entry[0] >> 24) & 7);
        REQ->endSector = REQ->startSector + REQ->remaining - 1;
        if (flags & 0x2000) {
            wait = 1;
        } else {
            wait = 0;
        }
        if (flags & 0x800) {
            CDS->deferWhileMdecBusy = 1;
        }
        initStreamRing((s32 *)arg1, arg2, wait);
        clearStreamRingStates();
        REQ->deadlineTick = tick + 2;
        REQ->deadlineTick += SECTOR_TICKS(REQ->remaining);
        break;
    case 2:
        setSpuCdMixMuted(1);
        if (flags & 0x1000) {
            REQ->flags |= 0x4000;
        }
        REQ->advance = advanceCdStream;
        REQ->poll = pollCdStream;
        REQ->flags |= 0x400;
        REQ->filterByte0 = 1;
        REQ->channel = (entry[0] >> 19) & 0x1F;
        REQ->remaining = (entry[0] & 0x7FFFF) << ((entry[0] >> 24) & 7);
        REQ->endSector = REQ->startSector + REQ->remaining - 1;
        REQ->deadlineTick = tick + 2;
        REQ->deadlineTick += SECTOR_TICKS(REQ->remaining);
        break;
    case 3:
        setSpuCdMixMuted(1);
        if (flags & 0x1000) {
            REQ->flags |= 0x4000;
        } else if (flags & 0x4000) {
            REQ->flags |= 0x8000;
        }
        if (flags & 0x800) {
            CDS->deferWhileMdecBusy = 1;
        }
        REQ->advance = advanceCdStream;
        REQ->poll = pollCdStream;
        REQ->flags |= 0x2000;
        REQ->readCursor = arg1;
        REQ->filterByte0 = 1;
        REQ->channel = (entry[0] >> 19) & 0x1F;
        REQ->remaining = (entry[0] & 0x7FFFF) << ((entry[0] >> 24) & 7);
        if (flags & 0x2000) {
            wait = 1;
        } else {
            wait = 0;
        }
        REQ->endSector = REQ->startSector + REQ->remaining - 1;
        initStreamRing((s32 *)arg1, arg2, wait);
        clearStreamRingStates();
        REQ->deadlineTick = tick + 2;
        REQ->deadlineTick += SECTOR_TICKS(REQ->remaining);
        break;
    default:
        return -1;
    }
    startCdRequest();
    return 1;
}
#undef REQ
#undef CDS

int requestCdStreamPause(int requested)
{
    CdReadRequest *p;
    int v;
    int bit;

    p = cdReadRequestPtr;
    v = p->flags;
    bit = (v & 0x40000000) != 0;

    if (~v & 0x80000000)
        return -1;

    if (requested != 0) {
        if (v & 0x40000000)
            return bit;
        p->flags = v | 0x40;
    } else {
        if (~v & 0x40000000)
            return bit;
        p->flags = v | 0x40;
#ifdef REGION_INTERNATIONAL
        p->deadlineTick = *cdDriveStatePtr->tick + 2;
        p->deadlineTick += SECTOR_TICKS(p->remaining);
#endif
    }

    return bit;
}

int resetCdCommand(int mode)
{
    int cmd;
    CdReadyCallback(0);
    CdSyncCallback(0);
    cdReadRequestPtr->flags = 0;
    cdReadRequestPtr->poll = 0;
    cdReadRequestPtr->state = 0;
    streamChannelsPtr->busy = 0;
    setSpuCdMixMuted(1);
    if (CdSync(1, (u_char *)cdDriveStatePtr->result) != 2)
        return 0;
    if (mode == 0)
        cmd = 9;
    else if (mode == 1)
        cmd = 7;
    else
        cmd = 8;
#ifdef REGION_INTERNATIONAL
    cdReadRequestPtr->streamTicks = 0;
#endif
    return CdControl(cmd, 0, (u_char *)cdDriveStatePtr->result) != 0;
}

s32 locateCdFiles(const char **names, s32 count, CdlLOC *locations, u_long *sizes)
{
    CdlFILE file;
    s32 i;

    for (i = 0; i < count;) {
        if (!CdSearchFile(&file, (char *)names[i])) {
            printf(cdMissingFile, names[i]);
            return -1;
        }
        i++;
        *locations++ = file.pos;
        *sizes++ = file.size;
    }
    return 1;
}

s32 readCdSectorsBlocking(s32 sectors, CdlLOC *location, void *dest)
{
    u_char result[8];

    while (!CdControlB(2, (u_char *)location, (u_char *)cdDriveStatePtr->result)) {
    }
    while (!CdRead(sectors, (u_long *)dest, 0x80)) {
    }
    CdReadSync(0, result);
    return 1;
}

/* The game and stream indices, read into the buffer at cdReadBufferBase. */
typedef struct {
    s32 f0;
    s32 sector;
} CdIndexEntry;
typedef struct {
    s32 magic;
    s32 status;
    s32 version;
    char padC[4];
    s32 count;
    CdIndexEntry entries[1];
} CdIndex;
char *cdReadBufferBase;
static u8 cdStopMode;
static u8 cdRetryMode;
static CdlLOC cdRetryLocation;
static CdIndex *cdFirstRead;
static CdIndex *cdSecondRead;
extern CdlLOC cdArchiveLocations[4];
extern u_long cdArchiveSizes[4];

/* Reads the game and stream indices, checks their signature and version
 * and turns the entries' sectors into absolute ones. Returns 1 when done. */
s32 loadCdArchiveIndices(void)
{
#if defined(REGION_USA)
    enum { CD_GAME_VERSION = 0x1130, CD_STREAM_VERSION = 0x19991130 };
#elif defined(REGION_EUR)
    enum { CD_GAME_VERSION = 0x1019, CD_STREAM_VERSION = 0x19991019 };
#elif defined(REGION_JPN)
    enum { CD_GAME_VERSION = 0x510, CD_STREAM_VERSION = 0x19990510 };
#else
    enum { CD_GAME_VERSION = 0x427, CD_STREAM_VERSION = 0x19990427 };
#endif
    /* The drive state fields this function fills. */
    typedef struct {
        char pad0[0xC];
        s32 status;
        s32 firstSector;
        s32 secondSector;
        CdIndexEntry *first;
        CdIndexEntry *second;
    } Cds;
#define CDS ((Cds *)cdDriveStatePtr)
    CdlLOC *loc;
    CdIndexEntry *e;
    s32 n;
    s32 base;
    s32 i;

    cdFirstRead = (CdIndex *)cdReadBufferBase;
    cdSecondRead = (CdIndex *)(cdReadBufferBase + 0x2000);
    CdSyncCallback(0);
    CdDataCallback(0);
    CdReadyCallback(0);
    loc = cdArchiveLocations;
    base = locateCdFiles(cdArchiveNames, 4, loc, cdArchiveSizes);
    if (base <= 0) {
        CDS->status = 5;
        return base;
    }
    readCdSectorsBlocking(4, &loc[0], cdFirstRead);
    readCdSectorsBlocking(4, &loc[1], cdSecondRead);
    if (cdFirstRead->magic != 0x45334341) {
        CDS->status = 5;
        printf(cdBadMagic, cdFirstRead->magic, 0x45334341);
        return 1;
    }
    if (cdSecondRead->magic != cdFirstRead->magic) {
        CDS->status = 5;
        printf(cdBadMagic, cdSecondRead->magic, 0x45334341);
        return 1;
    }
    CDS->firstSector = CdPosToInt(&loc[2]);
    CDS->secondSector = CdPosToInt(&loc[3]);
    CDS->first = cdFirstRead->entries;
    CDS->second = cdSecondRead->entries;
    n = cdFirstRead->count;
    base = CDS->firstSector;
    e = CDS->first;
    for (i = 0; i < n; i++) {
        e->sector += base;
        e++;
    }
    n = cdSecondRead->count;
    base = CDS->secondSector;
    e = CDS->second;
    for (i = 0; i < n; i++) {
        e->sector += base;
        e++;
    }
    CDS->status = 0;
    if (cdSecondRead->status != 0) {
        CDS->status = cdSecondRead->status;
    }
    if (cdFirstRead->version != CD_GAME_VERSION) {
        CDS->status = 5;
        printf(cdBadGameCode, CD_GAME_VERSION);
    }
    if (cdSecondRead->version != CD_STREAM_VERSION) {
        CDS->status = 5;
        printf(cdBadStreamCode, CD_STREAM_VERSION);
    }
    return 1;
#undef CDS
}

void initCdDrive(s32 *tick)
{
    CdDriveState *drive = cdDriveStatePtr;

    drive->tick = tick;
    drive->phase = 0;
    drive->step = 0;
    drive->discStatus = 0;
    drive->retryStart = 0;
    drive->deferWhileMdecBusy = 0;
    setCdMixMatrix(0xFF, 0);
    while (!loadCdArchiveIndices())
        VSync(0);
}

s32 stepCdStop(void *result)
{
    u_char *p = result;
    if (*p & 0x10)
        return 1;
    if (CdSync(1, p) != 2)
        return 0;
    switch (cdDriveStatePtr->step) {
    case 0:
        cdStopMode = 0;
        if (CdControlB(14, &cdStopMode, p))
            cdDriveStatePtr->step = 1;
        break;
    case 1:
        if (CdControl(8, 0, p))
            cdDriveStatePtr->step = 2;
        break;
    case 2:
        CdControlB(1, 0, p);
        break;
    }
    return 0;
}

s32 stepCdRecovery(u_char *r)
{
    if ((r[0] & 1) && (r[1] & 0x40)) {
        cdDriveStatePtr->discStatus = 5;
        return -1;
    }
    if ((r[0] & 4) && (r[1] & 4)) {
        cdDriveStatePtr->discStatus = 5;
        return -1;
    }
    if (r[0] & 0x10) {
        cdDriveStatePtr->step = 0;
        cdDriveStatePtr->discStatus = 4;
    }
    if (CdSync(1, r) != 2) {
        return 0;
    }
    switch (cdDriveStatePtr->step) {
    case 0:
        if (~r[0] & 0x10) {
            cdDriveStatePtr->step = 1;
            cdDriveStatePtr->discStatus = 0;
            cdDriveStatePtr->retryStart = *cdDriveStatePtr->tick;
        }
        goto ready; /* FAKE(goto): shares the ready query that state 1 ends with, which retail keeps in state 1 */
    case 1:
        if (cdDriveStatePtr->retryStart + 0xB4 < *cdDriveStatePtr->tick) {
            cdDriveStatePtr->discStatus = 4;
            return -2;
        }
        if (r[0] & 2) {
            cdDriveStatePtr->step = 2;
        }
    ready:
        CdControlB(1, 0, r);
        return 0;
    case 2:
        if (CdControlB(0x13, 0, r)) {
            cdDriveStatePtr->step = 3;
        }
        break;
    case 3:
        cdRetryLocation.minute = 0;
        cdRetryLocation.second = 2;
        cdRetryLocation.sector = 0;
        cdRetryLocation.track = 0;
        if (CdControl(2, (u_char *)&cdRetryLocation, r)) {
            cdDriveStatePtr->step = 4;
        }
        break;
    case 4:
        if (CdControl(0x15, 0, r)) {
            cdDriveStatePtr->step = 5;
        }
        break;
    case 5:
        if (CdControl(1, 0, r)) {
            cdDriveStatePtr->step = 6;
        }
        break;
    case 6:
        cdRetryMode = 0x80;
        if (CdControl(0xE, &cdRetryMode, r)) {
            cdDriveStatePtr->step = 7;
            cdDriveStatePtr->retryStart = *cdDriveStatePtr->tick;
        }
        break;
    case 7:
        if (cdDriveStatePtr->retryStart + 3 < *cdDriveStatePtr->tick) {
            return 1;
        }
        break;
    }
    return 0;
}

void beginCdStop(void)
{
    if (cdDriveStatePtr->phase == 0) {
        resetCdCommand(1);
        cdDriveStatePtr->phase = 2;
        cdDriveStatePtr->step = 0;
    }
}

int tryCdStandby(void)
{
    CdDriveState *p = cdDriveStatePtr;
    if (*(u_char *)p->result & 0x10)
        return 0;
    if ((unsigned)(p->discStatus - 1) < 2 && p->phase == 2 && p->step == p->phase) {
        if (CdControl(7, 0, (u_char *)p->result)) {
            cdDriveStatePtr->phase = 0;
            cdDriveStatePtr->step = 0;
            return 1;
        }
    }
    return 0;
}

int getDiscStatus(void)
{
    int v = cdDriveStatePtr->discStatus;
    if (v == 5)
        v = -1;
    return v;
}

int getCdRecoveryPhase(void)
{
    CdDriveState *p = cdDriveStatePtr;
    int v = p->phase;

    if (v == 2) {
        if (p->step != v)
            return 1;
        return p->phase;
    }
    if (v == 3) {
        if (p->step == 0)
            return 3;
        return 1;
    }
    return v == 4;
}

int getCdRequestFlags(void)
{
    return cdReadRequestPtr->flags;
}

int getCdStreamTicks(void)
{
    return cdReadRequestPtr->streamTicks;
}

s32 *getBusyStreamSlot(void)
{
    unsigned int channel = cdReadRequestPtr->channel;

    if (channel >= 32 || !(streamChannelsPtr->busy & (1u << channel)))
        return 0;
    return streamChannelsPtr->slots[channel];
}

u32 getCdReadCursor(void)
{
    return cdReadRequestPtr->readCursor;
}

void initStreamRing(s32 *base, s32 size, s32 mode)
{
    s32 bytes;
    s32 count;
    StreamCursor *s;

    if (!mode)
        bytes = 0x800;
    else
        bytes = 0x918;
    count = size / bytes;
    s = streamCursorPtr;

    s->headerWords = 8;
    s->headers = base;
    s->mode = mode;
    s->writeSectorOffset = 0;
    s->lastSectorIndex = 0;
    s->readyChunkCount = 0;
    s->readSectorOffset = 0;
    s->count = count;
    s->payloads = base + s->headerWords * count;
    s->writeChunkHeader = s->headers;
    s->payloadWords = (bytes - 0x20) >> 2;
    s->writeChunkPayload = s->payloads;
    s->lastChunkKey = -1;
    s->writeSectorHeader = s->writeChunkHeader;
    s->writeSectorPayload = s->writeChunkPayload;
    s->readHeader = s->writeSectorHeader;
    s->readPayload = s->writeSectorPayload;
}

void clearStreamRingStates(void)
{
    s32 *p = streamCursorPtr->headers;
    int stride = streamCursorPtr->headerWords;
    int i;

    for (i = 0; i < streamCursorPtr->count; i++, p += stride) {
        *(u8 *)p = 0;
    }
}

int clearReadyStreamStatesByByteStride(unsigned char *p) {
    int n;
    int stride;
    int i;

    stride = streamCursorPtr->headerWords;
    n = p[2];
    for (i = 0; i < n; i++) {
        if (p[0] != 2) {
            return 1;
        }
        p[0] = 0;
        p += stride;
    }
    return 0;
}

void readStreamChunkSector(u8 *subheader)
{
    StreamSectorHeader *sector;
    s32 *slot;
    s32 *src;
    s32 *dst;
    s32 *header;
    s32 *payload;
    s32 dataWords;
    s32 headerWords;
    s32 i, j;

    sector = (StreamSectorHeader *)streamCursorPtr->writeSectorHeader;
    if (sector->sectorState == 2 || sector->sectorState == 4) {
        return;
    }
    CdGetSector(sector, streamCursorPtr->headerWords);
    if (sector->sectorState != 1) {
        sector->sectorState = 0;
        return;
    }
    if (streamCursorPtr->lastChunkKey != sector->chunkKey) {
        if (sector->sectorIndex != 0) {
            return;
        }
        streamCursorPtr->writeSectorHeader = streamCursorPtr->writeChunkHeader;
        streamCursorPtr->writeSectorPayload = streamCursorPtr->writeChunkPayload;
        slot = streamCursorPtr->writeSectorHeader;
        /* Keep the sectors of a frame contiguous in the ring. */
        if (streamCursorPtr->writeSectorOffset + sector->sectorCount > streamCursorPtr->count) {
            sector->sectorState = 4;
            streamCursorPtr->writeChunkHeader = streamCursorPtr->headers;
            streamCursorPtr->writeSectorOffset = 0;
            streamCursorPtr->writeChunkPayload = streamCursorPtr->payloads;
            streamCursorPtr->writeSectorHeader = streamCursorPtr->writeChunkHeader;
            streamCursorPtr->writeSectorPayload = streamCursorPtr->writeChunkPayload;
            slot = streamCursorPtr->writeSectorHeader;
            if (*(u8 *)slot == 2) {
                return;
            }
        }
        streamCursorPtr->lastChunkKey = sector->chunkKey;
        if ((s32 *)sector != slot) {
            src = (s32 *)sector;
            dst = slot;
            sector = (StreamSectorHeader *)streamCursorPtr->writeChunkHeader;
            for (i = 0; i < streamCursorPtr->headerWords; i++) {
                *dst++ = *src++;
            }
        }
    } else if (streamCursorPtr->lastSectorIndex + 1 != sector->sectorIndex) {
        return;
    }
    dataWords = streamCursorPtr->payloadWords;
    headerWords = streamCursorPtr->headerWords;
    streamCursorPtr->lastSectorIndex = sector->sectorIndex;
    CdGetSector(streamCursorPtr->writeSectorPayload, dataWords);
    if (streamCursorPtr->lastSectorIndex + 1 == sector->sectorCount) {
        header = streamCursorPtr->writeChunkHeader;
        payload = streamCursorPtr->writeChunkPayload;
        /* Mark the whole frame ready after its last sector arrives. */
        for (j = 0; j < sector->sectorCount; j++) {
            *(u8 *)header = 2;
            header += headerWords;
            payload += dataWords;
        }
        streamCursorPtr->readyChunkCount++;
        streamCursorPtr->writeSectorOffset += sector->sectorCount;
        if (streamCursorPtr->writeSectorOffset >= streamCursorPtr->count) {
            streamCursorPtr->writeSectorOffset = 0;
            streamCursorPtr->writeChunkHeader = streamCursorPtr->headers;
            streamCursorPtr->writeChunkPayload = streamCursorPtr->payloads;
        } else {
            streamCursorPtr->writeChunkHeader = header;
            streamCursorPtr->writeChunkPayload = payload;
        }
        streamCursorPtr->writeSectorHeader = streamCursorPtr->writeChunkHeader;
        streamCursorPtr->writeSectorPayload = streamCursorPtr->writeChunkPayload;
    } else {
        streamCursorPtr->writeSectorHeader += headerWords;
        streamCursorPtr->writeSectorPayload += dataWords;
    }
}

s32 acquireStreamChunk(u_int **data, StreamSectorHeader **header)
{
    StreamSectorHeader *e;
    s32 state, channel, payloadWords, headerWords;
    s32 n;
    s32 *src;
    s32 *dst;

    if (cdReadRequestPtr->state != 0x40 || streamCursorPtr->readyChunkCount <= 0) {
        s32 slot = cdReadRequestPtr->channel;
        if (cdReadRequestPtr->flags & 0x8000) {
            streamChannelsPtr->busy &= ~(1u << slot);
        }
        return 1;
    }
    e = (StreamSectorHeader *)streamCursorPtr->readHeader;
    state = e->sectorState;
    if (state == 4) {
        e->sectorState = 0;
        streamCursorPtr->readHeader = streamCursorPtr->headers;
        streamCursorPtr->readSectorOffset = 0;
        streamCursorPtr->readPayload = streamCursorPtr->payloads;
        e = (StreamSectorHeader *)streamCursorPtr->readHeader;
        state = e->sectorState;
    }
    if (state != 2) {
        return 1;
    }
    if (cdReadRequestPtr->flags & 0x8000) {
        src = (s32 *)&e->f10;
        n = 0;
        channel = cdReadRequestPtr->channel;
        dst = streamChannelsPtr->slots[channel];
        streamChannelsPtr->busy |= 1u << channel;
        for (; n < sizeof(streamChannelsPtr->slots[channel]) / sizeof(*dst); n++) {
            *dst++ = *src++;
        }
    }
    *header = (StreamSectorHeader *)streamCursorPtr->readHeader;
    *data = (u_int *)streamCursorPtr->readPayload;
    headerWords = streamCursorPtr->headerWords;
    payloadWords = streamCursorPtr->payloadWords;
    streamCursorPtr->readSectorOffset += e->sectorCount;
    if (streamCursorPtr->readSectorOffset >= streamCursorPtr->count) {
        streamCursorPtr->readSectorOffset = 0;
        streamCursorPtr->readHeader = streamCursorPtr->headers;
        streamCursorPtr->readPayload = streamCursorPtr->payloads;
    } else if (e->sectorCount != 0) {
        n = 0;
        do {
            streamCursorPtr->readHeader += headerWords;
            streamCursorPtr->readPayload += payloadWords;
            n++;
        } while (n < e->sectorCount);
    }
    streamCursorPtr->readyChunkCount--;
    return 0;
}

int releaseStreamChunk(StreamSectorHeader *arg)
{
    u8 *p = (u8 *)arg;
    int i, n = p[2];

    for (i = 0; i < n; i++) {
        if (*p != 2) {
            printf(cdFreeRingError, i, arg, p, p[0], p[1], p[2]);
            printf(cdRingCursor, streamCursorPtr->writeSectorHeader);
            CdControlB(9, 0, (u_char *)cdDriveStatePtr->result);
            StopCallback();
            return 1;
        }
        *p = 0;
        p += streamCursorPtr->headerWords * 4;
    }
    return 0;
}

int getReadyStreamChunkCount(void)
{
    if (cdReadRequestPtr->state != 0x40) {
        return 0;
    }
    return streamCursorPtr->readyChunkCount;
}

void initStreamQueue(void) {
    int *v;
    initCdDrive(&gameDisplayState->vsyncTick);
    v = (int *)streamQueuePtr;
    v[0x59] = 0xFF;
    v[0] = 0;
    v[1] = 0;
    v[0x52] = 0;
    v[0x58] = 0;
    v[0x5A] = 1;
    v[0x5B] = 0;
    v[0x5E] = 0;
}

void setStreamMono(s32 arg0)
{
    streamQueuePtr->mono = arg0;
}

void setStreamVolume(int a0)
{
    if (a0 < 0) {
        a0 = 0;
    }
    if (a0 > 0xFF) {
        a0 = 0xFF;
    }
    streamQueuePtr->volume = a0;
}

void applyStreamMix(void) {
    setCdMixMatrix(streamQueuePtr->volume, streamQueuePtr->mono);
}

s32 getStreamMono(void)
{
    return streamQueuePtr->mono;
}

int getStreamVolume(void) {
    return streamQueuePtr->volume;
}

void recordStreamReadResult(int arg0)
{
    streamQueuePtr->readDone = 1;
    streamQueuePtr->readResult = arg0;
}

s32 stepStreamNoOp(StreamCommand *cmd)
{
    return 1;
}

int stepStreamReset(StreamCommand *cmd)
{
    int r;
    streamQueuePtr->activeId = -1;
    r = resetCdCommand((int)cmd->data);
    if (r != 0) {
        streamQueuePtr->requestedMode = 0;
    }
    return r;
}

s32 stepStreamRead(StreamCommand *cmd)
{
    int r;
    switch (cmd->stage) {
    case 0:
        streamQueuePtr->activeId = cmd->entryId;
        streamQueuePtr->readDone = 0;
        r = submitCdIndexEntry((u32 *)getCdIndexEntryAddress(cmd->entryId), (s32)cmd->data, 0, recordStreamReadResult, 0);
        if (r == 1)
            cmd->stage = r;
        break;
    case 1:
        if (streamQueuePtr->readDone) {
            if (streamQueuePtr->readResult != -2) {
                streamQueuePtr->activeId = -1;
                return 1;
            }
            cmd->stage = 0;
        }
        break;
    }
    return 0;
}

/* Steps one background-music command: 0 starts the stream for the current
 * track entry, 1 fades it in, 2 waits for the end and moves to the next entry.
 * Returns 1 when the list is finished. */
s32 stepStreamTrackList(StreamCommand *cmd)
{
    /* A stream table entry: packed size and flags, then the start sector. */
    typedef struct {
        u32 size : 19;
        u32 channel : 5;
        u32 shift : 3;
        u32 kind : 2;
        u32 f29 : 3;
        s32 sector;
    } Entry;
    Entry e;
    Entry *src;
    Track *t;
    s32 id;
    s32 r;
    s32 d;
    s32 flags;

    if (streamQueuePtr->requestedMode != 0) {
        return 0;
    }
    t = cmd->data;
    switch (cmd->stage) {
    case 0:
        if (t->fade != 0) {
            streamQueuePtr->volume = 0;
        } else {
            streamQueuePtr->volume = 0xFF;
        }
        setCdMixMatrix(streamQueuePtr->volume, streamQueuePtr->mono);
        id = t->id;
        if (cmd->f8 == 0) {
            id &= ~0x1000;
        }
        streamQueuePtr->activeId = id;
        src = (Entry *)getCdIndexEntryAddress(id);
        e = *src;
        e.sector += t->skip;
        e.size -= t->skip >> src->shift;
        if ((s32)e.size < 0) {
            e.size = 0;
        }
        streamQueuePtr->readDone = 0;
        if (id & 0x1000) {
            flags = 0x1000;
        } else {
            flags = 0;
        }
        r = submitCdIndexEntry((u32 *)&e, 0, 0, recordStreamReadResult, flags);
        if (r != 1) {
            return 0;
        }
        if (t->fade != 0) {
            cmd->stage = r;
            streamQueuePtr->fadeStartTick = gameDisplayState->vsyncTick;
        } else {
            cmd->stage = 2;
        }
        break;
    case 1:
        if (getCdRequestFlags() & 0x1000000) {
            d = gameDisplayState->vsyncTick - streamQueuePtr->fadeStartTick;
            if (t->time != 0) {
                d = d * 255 / t->time;
            } else {
                d = (d * 255) >> 7;
            }
            if (d < 0) {
                d = 0;
            }
            if (d >= 0x100) {
                d = 0xFF;
                cmd->stage = 2;
            }
            streamQueuePtr->volume = d;
            setCdMixMatrix(d, streamQueuePtr->mono);
        } else {
            streamQueuePtr->fadeStartTick = gameDisplayState->vsyncTick;
        }
        if (streamQueuePtr->readDone != 0) {
            cmd->stage = 2;
        }
        break;
    case 2:
        if (streamQueuePtr->readDone != 0) {
            if (streamQueuePtr->readResult == -2) {
                cmd->stage = 0;
            } else if (t->next == 0) {
                streamQueuePtr->activeId = -1;
                return 1;
            } else {
                cmd->stage = 0;
                cmd->data = t->next;
            }
        }
        break;
    }
    return 0;
}

s32 stepStreamPlayback(StreamCommand *cmd)
{
    s32 flags, r;

    switch (cmd->stage) {
    case 0:
        streamQueuePtr->volume = 0xFF;
        setCdMixMatrix(0xFF, streamQueuePtr->mono);
        flags = cmd->playbackFlags;
        if (~cmd->entryId & 0x1000)
            flags &= ~0x1000;
        streamQueuePtr->readDone = 0;
        streamQueuePtr->activeId = cmd->entryId;
        r = submitCdIndexEntry((u32 *)getCdIndexEntryAddress(cmd->entryId), (s32)cmd->data, cmd->f8,
                           recordStreamReadResult, flags);
        if (r == 1)
            cmd->stage = r;
        break;
    case 1:
        if (streamQueuePtr->readDone) {
            if (streamQueuePtr->readResult != -2) {
                streamQueuePtr->activeId = -1;
                return 1;
            }
            cmd->stage = 0;
        }
        break;
    }
    return 0;
}

s32 stepStreamFadeOut(StreamCommand *cmd)
{
    StreamQueue *g = streamQueuePtr;
    s32 v, t, r;

    if (g->requestedMode != 0) {
        return 0;
    }
    switch (cmd->stage) {
    case 0:
        g->fadeStartTick = gameDisplayState->vsyncTick;
        cmd->stage = 1;
    case 1:
        t = 0x1000 - (((gameDisplayState->vsyncTick - streamQueuePtr->fadeStartTick) << 12) >> 6);
        if (t > 0x1000) {
            t = 0x1000;
        }
        if (t < 0) {
            t = 0;
        }
        v = (streamQueuePtr->volume * t) >> 12;
        if (v < 5) {
            cmd->stage = 2;
            v = 0;
            streamQueuePtr->volume = 0;
        }
        setCdMixMatrix(v, streamQueuePtr->mono);
        return 0;
    case 2:
        r = resetCdCommand(0);
        if (r != 0) {
            streamQueuePtr->requestedMode = 0;
        }
        return r;
    default:
        return 0;
    }
}

int stepStreamMode(StreamCommand *cmd)
{
    requestCdStreamPause((int)cmd->data);
    streamQueuePtr->requestedMode = (int)cmd->data;
    return 1;
}

extern s32 (*streamHandlers[7])(StreamCommand *);

int dispatchStreamCommand(StreamCommand *cmd)
{
    int result = streamHandlers[cmd->opcode](cmd);
    void (*done)(int);

    if (result) {
        done = cmd->complete;
        if (done)
            done(streamQueuePtr->readResult);
    }
    return result;
}

void pumpStreamQueue(void)
{
    stepCdDrive();
    if (streamQueuePtr->priorityActive) {
        if (dispatchStreamCommand(&streamQueuePtr->priority)) {
            streamQueuePtr->priorityActive = 0;
        }
    } else if (streamQueuePtr->readCount < streamQueuePtr->writeCount) {
        if (dispatchStreamCommand(&streamQueuePtr->commands[streamQueuePtr->readCount & 15])) {
            streamQueuePtr->readCount = streamQueuePtr->readCount + 1;
        }
    }
}

int syncStreamQueue(int arg)
{
    if (arg != 0) {
        return streamQueuePtr->writeCount - streamQueuePtr->readCount;
    }
    while (streamQueuePtr->writeCount != streamQueuePtr->readCount) {
        pumpStreamQueue();
        VSync(0);
    }
    return 0;
}

int streamReadSize(int arg) {
    int r = getCdIndexEntryAddress(arg);

    if (arg & 0x800) {
        unsigned int w = *(unsigned int *)r;
        return (w & 0x7FFFF) << ((w >> 24) & 7);
    }
    return (*(int *)r & 0x7FFFF) << 2;
}

int streamReadListSize(int *a0, int a1) {
    int sum = 0;
    int i = 0;

    while (i < a1) {
        sum += streamReadSize(*a0++);
        i++;
    }
    return sum;
}

void requestStreamReset(void *arg, void (*complete)(s32))
{
    StreamQueue *p;
    int i;

    for (i = 0; i < 16; i++)
        streamQueuePtr->commands[i].opcode = 0;
    p = streamQueuePtr;
    p->priorityActive = 1;
    p->priority.opcode = 1;
    streamQueuePtr->priority.data = arg;
    streamQueuePtr->priority.complete = complete;
    streamQueuePtr->priority.stage = 0;
}

void requestStreamMode(s32 arg)
{
    StreamQueue *p = streamQueuePtr;
    p->priority.opcode = 6;
    p->priorityActive = 1;
    streamQueuePtr->priority.data = (void *)(long)arg;
    streamQueuePtr->priority.complete = 0;
    streamQueuePtr->priority.stage = 0;
}

void requestStreamFadeOut(int unused)
{
    StreamQueue *p = streamQueuePtr;
    StreamCommand *cmd;
    int i;

    p->priorityActive = 1;
    p->priority.opcode = 5;
    streamQueuePtr->priority.complete = 0;
    streamQueuePtr->priority.stage = 0;
    for (i = streamQueuePtr->readCount; i <= streamQueuePtr->writeCount; i++) {
        cmd = &streamQueuePtr->commands[i & 15];
        if (cmd->opcode == 3 || cmd->opcode == 4)
            cmd->opcode = 0;
    }
}

s32 *enqueueStreamRead(s32 id, void *dst, void (*callback)(s32))
{
    StreamQueue *p = streamQueuePtr;
    StreamCommand *cmd;
    s32 *end = dst;
    int idx;

    p->readBase = (u32)dst;
    idx = p->writeCount;
    p->writeCount = idx + 1;
    cmd = &p->commands[idx & 15];
    cmd->opcode = 2;
    cmd->entryId = id;
    cmd->data = dst;
    cmd->complete = callback;
    cmd->stage = 0;
    end += streamReadSize(id) >> 2;
    streamQueuePtr->readEnd = (u32)end;
    return end;
}

void enqueueStreamReadList(int *p, int n, int carry, void (*done)(s32))
{
    int i = 0;
    int cnt;

    n = n - 1;
    if (n > 0) {
        cnt = n;
        do {
            int old = *p;
            *p = carry;
            p++;
            carry = (int)enqueueStreamRead(old, (void *)carry, 0);
            i++;
        } while (i < cnt);
    }
    {
        int old = *p;
        *p = carry;
        enqueueStreamRead(old, (void *)carry, done);
    }
}

void enqueueOverlayRead(int a0, int a1, void (*fn)(s32))
{
    enqueueStreamRead(a0, (void *)a1, fn);
}

void enqueueStreamTrackList(void *data, int arg1, void (*done)(s32))
{
    StreamQueue *p = streamQueuePtr;
    StreamCommand *cmd;
    int i;

    i = p->writeCount;
    p->writeCount = i + 1;
    cmd = &p->commands[i & 15];
    cmd->opcode = 3;
    cmd->entryId = 0;
    cmd->data = data;
    cmd->f8 = arg1;
    cmd->complete = done;
    cmd->stage = 0;
}

void enqueueStreamPlayback(int id, int data, int arg2, int flags, void (*callback)(s32))
{
    StreamQueue *p = streamQueuePtr;
    StreamCommand *cmd;
    int i;

    i = p->writeCount;
    p->writeCount = i + 1;
    cmd = &p->commands[i & 15];
    cmd->opcode = 4;
    cmd->entryId = id;
    cmd->data = (void *)data;
    cmd->f8 = arg2;
    cmd->playbackFlags = flags;
    cmd->stage = 0;
    cmd->complete = callback;
}

typedef struct { u16 valid; s16 id; s32 value; } StreamSlotHeader;
int peekStreamSlot(s32 *out, s32 *id)
{
    StreamSlotHeader *p;
    if (streamQueuePtr->readCount < streamQueuePtr->writeCount && !streamQueuePtr->priorityActive) {
        p = (StreamSlotHeader *)getBusyStreamSlot();
        if (p && p->valid) {
            if (out)
                *out = p->value;
            if (id)
                *id = p->id;
            return 1;
        }
    }
    return 0;
}

s32 getStreamReadProgress(u32 *arg0)
{
    u32 base = streamQueuePtr->readBase;
    u32 end = streamQueuePtr->readEnd;
    u32 cur = getCdReadCursor();
    u32 pos;
    u32 len;
    s32 ret;

    if (arg0 != 0) {
        *arg0 = cur;
    }
    pos = cur - base;
    len = end - base;
    pos >>= 2;
    len >>= 2;
    if (len != 0) {
        ret = (pos << 12) / len;
    } else {
        ret = 0;
    }
    if (ret < 0) {
        ret = 0;
    }
    if (ret > 0x1000) {
        ret = 0x1000;
    }
    return ret;
}

s32 getActiveStreamId(void)
{
    return streamQueuePtr->activeId;
}

s32 getStreamPlaybackTicks(s32 id)
{
    StreamQueue *p = streamQueuePtr;

    if (p->activeId == id && p->readCount < p->writeCount && !p->priorityActive &&
        (getCdRequestFlags() & 0x81000000) == 0x81000000) {
        return getCdStreamTicks();
    }
    return -1;
}

int isDiscResourceAvailable(int id)
{
    int r;

    if ((unsigned)(getDiscStatus() - 1) < 3) {
        s32 flags = *(int *)getCdIndexEntryAddress(id);
        r = (flags >> 31) != 0;
    } else {
        r = 0;
    }
    return r;
}

int getResourceDiscMask(s32 id)
{
    return ((unsigned)*(int *)getCdIndexEntryAddress(id) >> 29) & 3;
}

extern InputSpriteState inputState;

int initInputSprites(void)
{
    int i;

    inputSpriteCodes.f2 = 0;
    inputSpriteCodes.f1 = 0;
    inputSpriteCodes.f0 = 0;
    inputStreamBits2To4 = 0;
    inputPortraitCode = 0;
    inputSpriteState = &inputState;
    for (i = 0; i < 3; i++) {
        inputSpriteState->input.slots.held[i] = 0;
        inputSpriteState->input.slots.previous[i] = 0;
        inputSpriteState->input.slots.frames[i] = 0;
    }
    inputSpriteState->f1E = 0x4A16;
    inputSpriteState->f1C = 0x3A;
    return 0;
}

int setInputSpriteLayout(int id, int x, int y)
{
    int i;
    InputLayout *entry;

    inputSpriteCodes.f2 = 0;
    inputSpriteCodes.f1 = 0;
    inputSpriteCodes.f0 = 0;
    inputStreamBits2To4 = 0;
    inputPortraitCode = 0;
    for (i = 0; i < 3; i++) {
        inputSpriteState->input.slots.held[i] = 0;
        inputSpriteState->input.slots.previous[i] = 0;
        inputSpriteState->input.slots.frames[i] = 0;
    }
    if (id == 255) {
        inputSpritesEnabled = 0;
        return 0;
    }
    inputSpritesEnabled = 1;
    entry = &inputLayouts[id];
    inputSpriteState->f0 = id;
    inputSpriteState->f10 = x;
    inputSpriteState->f14 = y;
    inputSpriteState->f18 = entry->rows * 4;
    inputSpriteState->f1A = entry->rows * 6;
    inputSpriteState->f1C = ((entry->source & 0x3FF) >> 6) | 0x30;
    lastInputStreamWord = -1;
    return 0;
}

s32 updateInputSpriteSlots(void)
{
    u8 flags;
    u8 *q;
    s32 i;

    flags = 0;
    q = (u8 *)&inputSpriteCodes;
    for (i = 0; i < 3; i++) {
        if (q[i] == inputSpriteState->input.slots.previous[i]) {
            if (inputSpriteState->input.slots.frames[i] < inputLayouts[inputSpriteState->f0].duration * 30) {
                if (~gameDisplayState->flags & 0x20000000) {
                    inputSpriteState->input.slots.frames[i]++;
                }
            } else {
                flags++;
            }
        } else {
            inputSpriteState->input.slots.previous[i] = q[i];
            inputSpriteState->input.slots.held[i] = q[i];
            flags = (i == 0) << 7;
            inputSpriteState->input.slots.frames[i] = 0;
        }
    }
    if (flags == 3) {
        for (i = 0; i < 3; i++) {
            inputSpriteState->input.slots.held[i] = 0;
        }
    } else if (flags & 0x80) {
        for (i = 1; i < 3; i++) {
            inputSpriteState->input.slots.held[i] = 0;
        }
    }
    return 0;
}

u_long *queueExtraInputSprite(u_long *, u_long *, s32);

u_long *queueHeldInputSprites(u_long *ot, u_long *out)
{
    InputLayout *e;
    SPRT *sprite;
    s32 drawn, i;
    s32 frame, q, palette, page;
    s16 v;

    drawn = 0;
    e = &inputLayouts[inputSpriteState->f0];
    if (inputSpriteState->f0 == 0 && gameDisplayState->sceneIndex == 2 && (stageScene->flags & 1)) {
        return out;
    }
    for (i = 0; i < 3; i++) {
        if (inputSpriteState->input.slots.held[i] != 0) {
            frame = inputSpriteState->input.slots.held[i] - 1;
            q = frame / e->rows;
            v = frame % e->rows * e->height;
            drawn++;
            setSprt((SPRT *)out);
            palette = (q & 7) << 6;
            page = q >> 1;
            sprite = (SPRT *)out;
            setSemiTrans((SPRT *)out, e->semi);
            sprite->r0 = e->r;
            sprite->g0 = e->g;
            sprite->b0 = e->b;
            sprite->x0 = e->x;
            sprite->y0 = e->y[i];
            sprite->u0 = 0;
            sprite->w = e->width;
            sprite->h = e->height;
            if (inputSpriteState->f0 == 6 && i == 1) {
                sprite->h = 0x8A;
            }
            inputSpriteState->f1E = 0x4A16;
            sprite->clut = palette + 0x4A16;
            sprite->v0 = v;
            addPrim(ot, sprite);
            out = (u_long *)(sprite + 1);
            setlen(out, 1);
            ((DR_TPAGE *)out)->code[0] =
                (((u16)inputSpriteState->f1C + page) & 0x9FF) | 0xE1000200;
            addPrim(ot, out);
            out = (u_long *)((DR_TPAGE *)out + 1);
        }
    }
    if ((e->flags & 0x10) && drawn > 0) {
        if (inputPortraitCode != 0) {
            out = queueExtraInputSprite(ot, out, inputPortraitCode - 1);
        }
    }
    return out;
}

u_long *queueInputSpriteQuads(u_long *ot, u_long *prim)
{
    InputLayout *e = &inputLayouts[inputSpriteState->f0];
    int i;

    for (i = 0; i < 3; i++) {
        if (inputSpriteState->input.slots.held[i]) {
            POLY_FT4 *p;
            int q, palette, page;
            s16 v;
            int frame = inputSpriteState->input.slots.held[i] - 1;

            q = frame / e->rows;
            v = frame % e->rows * e->height;
            palette = (q & 7) << 6;
            page = q >> 1;
            p = (POLY_FT4 *)prim;
            setPolyFT4(p);
            setSemiTrans(p, e->semi);
            p->r0 = e->r;
            p->g0 = e->g;
            p->b0 = e->b;
            setXY4(p, e->x, e->y[i], e->x + e->width, e->y[i],
                   e->x, e->y[i] + (e->height * 2 - 1),
                   e->x + e->width, e->y[i] + (e->height * 2 - 1));
            setUVWH(p, 0, v, e->width, e->height);
            p->clut = palette + 0x4A16;
            p->tpage = inputSpriteState->f1C + page;
            addPrim(ot, p);
            prim = (u_long *)(p + 1);
        }
    }
    return prim;
}

extern s32 movieUploadPage;

u_long *appendInputVramCopy(u_long *p, u_long *buf)
{
    InputSpriteState *state = inputSpriteState;
    int dstY;

    if (state->input.slots.held[0] == 0)
        return buf;

    dstY = movieUploadPage == 1 ? 0x1D6 : 0xD6;

    buf[0] = 0x05000000;
    buf[1] = 0x01000000;
    buf[2] = 0x80000000;
    buf[3] = (((state->input.slots.held[0] - 1) * 5) << 17) | 0x240;
    buf[4] = (dstY << 16) | 0x36;
    buf[5] = 0xA0180;

    buf[0] = (buf[0] & 0xFF000000) | (*p & 0xFFFFFF);
    *p = (*p & 0xFF000000) | ((u_long)buf & 0xFFFFFF);

    return buf + 6;
}

u_long *updateAndDrawInputSprites(u_long *arg0, u_long *arg1)
{
    s32 v;
    u32 m;

    if (peekStreamSlot(&v, 0)) {
        if (v != -1 && lastInputStreamWord != v) {
            ((u8 *)&inputSpriteCodes)[0] = (u32)v >> 25;
            ((u8 *)&inputSpriteCodes)[1] = (v >> 18) & 0x7F;
            ((u8 *)&inputSpriteCodes)[2] = (v >> 11) & 0x7F;
            inputPortraitCode = (v >> 5) & 0x3F;
            inputStreamBits2To4 = (v >> 2) & 7;
        }
        lastInputStreamWord = v;
    }
    updateInputSpriteSlots();
    m = inputSpriteState->f0;
    if (m < 2 || m == 7 || m == 10 || m == 9) {
        if (gameDisplayState->f39C != 1) {
            return arg1;
        }
    }
    if (inputSpritesEnabled != 1) {
        return arg1;
    }
    if (inputSpriteState->f0 == 9) {
        return appendInputVramCopy(arg0, arg1);
    } else if (inputSpriteState->f0 != 10) {
        return queueHeldInputSprites(arg0, arg1);
    } else {
        return queueInputSpriteQuads(arg0, arg1);
    }
}

s32 hasHeldInputSprites(void)
{
    return (inputSpriteState->input.word & 0xFFFFFF) != 0;
}

u_long *queueExtraInputSprite(u_long *ot, u_long *out, s32 rectIndex)
{
    InputLayout *e;
    InputRect *rect;
    InputRect *base;
    SPRT *sprite;
    s32 index = inputSpriteState->f0;

    setSprt(out);
    e = &inputLayouts[index];
    sprite = (SPRT *)out;
    setSemiTrans(sprite, e->semi);
    sprite->r0 = e->r;
    sprite->g0 = e->g;
    sprite->b0 = e->b;
    if (inputSpriteState->f0 == 0) {
        sprite->x0 = 0x84;
        sprite->y0 = 0x38;
    } else {
        sprite->x0 = e->x - 4;
        sprite->y0 = e->y[0] - 6;
    }

    base = inputSpriteRects;
    rect = base + rectIndex;
    sprite->u0 = rect->u;
    sprite->v0 = rect->v;
    sprite->w = rect->width;
    sprite->h = rect->height;
    sprite->clut = 0x7FD8;
    addPrim(ot, sprite);

    out = (u_long *)(sprite + 1);
    setlen(out, 1);
    ((DR_TPAGE *)out)->code[0] = 0xE1000236;
    addPrim(ot, out);
    out = (u_long *)((DR_TPAGE *)out + 1);
    return out;
}

s32 ignoreMenuBundleEntry(int unused)
{
    return 0;
}

void clearGameSpuRam(void)
{
    SsUtReverbOff();
    SpuSetTransferStartAddr(0x1010);
    SpuWrite0(0x7EFF0);
}

void startGameSpu(void)
{
    SpuStart();
}

void quitGameSpu(void)
{
    SpuQuit();
}

void initGameSound(void) {
    resetGameVoices();
    configureGameSpuMix(0);
    resetSoundTimers();
    initGameReverb();
    resetSoundQueue();
}

void configureGameSpuMix(int arg)
{
    int volume;

    gameSpuCommon.mask = 0x3C3;
    gameSpuCommon.mvol.left = 0x3FFF;
    gameSpuCommon.mvol.right = 0x3FFF;
    if (arg != 0)
        gameSpuCommon.cd.mix = 1;
    else
        gameSpuCommon.cd.mix = 0;
    gameSpuCommon.cd.reverb = 0;
    volume = gameDisplayState->cdVolume >> 1;
    gameSpuCommon.cd.volume.right = volume;
    gameSpuCommon.cd.volume.left = volume;
    SpuSetCommonAttr(&gameSpuCommon);
}

void setGameMasterVolume(short arg)
{
    gameSpuCommon.mask = 3;
    gameSpuCommon.mvol.left = arg;
    gameSpuCommon.mvol.right = arg;
    SpuSetCommonAttr(&gameSpuCommon);
}

void setGameCdVolume(int a) {
    SpuCommonAttr *p = &gameSpuCommon;

    p->mask = 0xC0;
    a = a << 6;
    p->cd.volume.right = a;
    p->cd.volume.left = a;
    SpuSetCommonAttr(p);
}

void setGameCdMix(int a0)
{
    gameSpuCommon.mask = 0x200;
    if (a0 != 0) {
        gameSpuCommon.cd.mix = 1;
    } else {
        gameSpuCommon.cd.mix = 0;
    }
    SpuSetCommonAttr(&gameSpuCommon);
}

void setGameCdReverb(int a0)
{
    SpuCommonAttr *p;

    gameSpuCommon.mask = 0x100;
    p = &gameSpuCommon;
    if (a0)
        p->cd.reverb = 1;
    else
        p->cd.reverb = 0;
    SpuSetCommonAttr(&gameSpuCommon);
}

void writeGameSpuRam(int addr, unsigned long *buf, unsigned long size)
{
    SpuSetTransferMode(1);
    SpuSetTransferStartAddr(addr);
    SpuWrite((unsigned char *)buf, size);
    SpuIsTransferCompleted(1);
}

typedef struct {
    u8 first, count;
    s16 dataWord;
    s32 address;
    u32 size;
} SampleBankHeader;

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(SampleBankHeader) == 12, "sample bank header");
_Static_assert(sizeof(GameSampleDescriptor) == 20, "sample descriptor stride");
#endif

void loadSampleBank(void *bank)
{
    SampleBankHeader *header = bank;
    GameSampleDescriptor *src;
    int i;

    src = (GameSampleDescriptor *)(header + 1);
    for (i = 0; i < header->count; i++) {
        gameSampleDescriptors[header->first + i] = src[i];
    }
    writeGameSpuRam(header->address,
                  (unsigned long *)((u8 *)bank + header->dataWord * 4),
                  header->size);
}

void initGameReverb(void)
{
    gameReverb.mask = 1;
    gameReverb.mode = 3;
    gameReverb.left = 0x1999;
    gameReverb.right = 0x1999;
    SpuSetReverbModeParam(&gameReverb);
}

void turnOffGameReverbMode(void)
{
    SpuReverbParam attr;

    attr.depth.mask = 1;
    attr.depth.mode = 0;
    SpuSetReverbModeParam(&attr.depth);
    SpuSetReverb(0);
}

void enableGameVoiceReverb(void)
{
    SpuClearReverbWorkArea(gameReverb.mode);
    gameReverb.mask = 6;
    SpuSetReverbDepth(&gameReverb);
    SpuSetReverb(1);
    SpuSetReverbVoice(1, 0xFFFFFF);
}

void disableGameVoiceReverb(void)
{
    struct {
        SpuReverbDepth depth;
        s32 delay;
        s32 feedback;
    } rev;

    rev.depth.mask = 6;
    rev.depth.left = 0;
    rev.depth.right = 0;
    SpuSetReverbDepth(&rev.depth);
    SpuSetReverb(0);
    SpuSetReverbVoice(0, 0xFFFFFF);
    SpuClearReverbWorkArea(gameReverb.mode);
}

int playGameSample(int a0)
{
    int c;

    if ((unsigned)(a0 - 0x2E) < 4)
        restartGameSample(a0);
    c = *(u8 *)&gameSampleDescriptors[a0];
    if (c != 0xFF || (c = reservePooledVoice()) != 0xFF) {
        initGameVoice(a0, c);
        return c;
    }
    return 0xFF;
}

int findPooledVoiceBySample(int);

s32 restartGameSample(s32 id)
{
    int voice = *(u8 *)&gameSampleDescriptors[id];
    /* FAKE(asm): keep the two sentinel lifetimes separate in s1 and s3.
     * Reload the sample ID in a0 after each call for the next delay slot. */
    register int invalid __asm__("$17");
    register int failure __asm__("$19");
    register int arg __asm__("$4");
    __asm__ volatile("" : : : "$4");
    invalid = 0xFF;
    arg = id;

    if (voice == invalid) {
        failure = invalid;
        voice = findPooledVoiceBySample(arg);
        arg = id;

        if (voice == invalid) {
            voice = reservePooledVoice();
            arg = id;
            if (voice == failure)
                goto failed; /* FAKE(goto): the failure exit follows the success path. */
        }
    }
    initGameVoice(arg, voice);
    return voice;

failed:
    /* FAKE(asm): keep the failure return out of the preceding branch slot. */
    __asm__ volatile("" : : : "memory");
    return 0xFF;
}

int playGameSampleOnVoice(int a0, int a1)
{
    if (a1 == 0xFF)
        return a1;
    initGameVoice(a0, a1);
    return a1;
}

int playGameSampleOnFreeVoice(int arg0)
{
    int v;

    v = reservePooledVoice();
    if (v == 0xFF)
        return 0xFF;
    initGameVoice(arg0, v);
    return v;
}

int findPooledVoiceBySample(int c) {
    int i;
    for (i = 12; i < 0x18; i++) {
        if (gameVoices[i].sampleIndex == c) {
            return i;
        }
    }
    return 0xFF;
}

int reservePooledVoice(void)
{
    int i;

    for (i = 12; i < 0x18; i++) {
        if (gameVoices[i].state == 0) {
            gameVoices[i].state = 2;
            return i;
        }
    }
    return 0xFF;
}

int getGameVoiceState(int a0)
{
    if (a0 == 0xFF)
        return 0xFF;
    return gameVoices[a0].state;
}

int requestGameVoiceKeyOff(s32 idx)
{
    u8 *p;

    if ((unsigned)idx >= 24)
        return 0xFF;
    p = (u8 *)gameVoices + idx * 20;
    p[1] = 2;
    return idx;
}

void stopAllGameVoices(void)
{
    int i;

    for (i = 0; i < 0x18; i++)
        releaseGameVoice(i);

    SpuSetKey(0, 0xFFFFFF);
}

int setGameVoiceNote(int idx, u16 val)
{
    char *base;
    GameVoice *voice;
    u8 flags;

    if ((unsigned)idx >= 0x18)
        return 0xFF;
    base = (char *)gameVoices;
    voice = (GameVoice *)(base + idx * sizeof(GameVoice));
    flags = voice->flags;
    voice->note = val;
    voice->flags = flags | 0x10;
    return idx;
}

short getGameSampleDefaultNote(int idx)
{
    return gameSampleDescriptors[idx].defaultNote;
}

int getGameSampleDefaultNoteAndVolumes(int idx, unsigned short *a1, unsigned short *a2)
{
    GameSampleDescriptor *base = gameSampleDescriptors;
    GameSampleDescriptor *p = base + idx;
    *a1 = p->left;
    *a2 = p->right;
    return p->defaultNote;
}

int setGameVoiceVolume(int idx, short x, short y)
{
    GameVoice *p;

    if ((unsigned)idx >= 0x18)
        return 0xFF;
    if (x >= 0x4000)
        x = 0x3FFF;
    if (y >= 0x4000)
        y = 0x3FFF;
    p = &gameVoices[idx];
    p->volume.left = x;
    p->volume.right = y;
    p->flags |= 0x10;
    return idx;
}

int setGameVoiceLevelTarget(unsigned i, int x, int y)
{
    char *p;
    int v;

    if (i < 0x18) {
        p = (char *)&gameVoices[i];
        ((GameVoice *)p)->levelFramesRemaining = y;
        v = (x << 7) / 100;
        p[0x10] = v;
        return v;
    }
    return 0xFF;
}

void applyGameVoiceVolumeAndNote(s32 idx)
{
    SpuVoiceAttr attr;
    GameVoice *p;
    s32 scale;
    s32 l;

    scale = gameDisplayState->voiceVolume;
    p = &gameVoices[idx];
    attr.voice = 1 << idx;
    attr.mask = 0x23;
    if (gameDisplayState->audioFlags & 1) {
        l = (abs(p->volume.left) + abs(p->volume.right)) * scale >> 9;
        l = (l * p->currentLevel) >> 7;
        attr.volume.left = l;
        attr.volume.right = l;
    } else {
        l = (p->volume.left * scale) >> 8;
        if (p->currentLevel == 0x80) {
            attr.volume.left = l;
        } else {
            attr.volume.left = (l * p->currentLevel) >> 7;
        }
        l = (p->volume.right * scale) >> 8;
        if (p->currentLevel == 0x80) {
            attr.volume.right = l;
        } else {
            attr.volume.right = (l * p->currentLevel) >> 7;
        }
    }
    attr.note = (u16)p->note;
    SpuSetVoiceAttr(&attr);
}

void applyGameVoiceAttributes(s32 idx)
{
    SpuVoiceAttr attr;
    GameVoice *voice = &gameVoices[idx];
    GameDisplayState *g = gameDisplayState;
    GameSampleDescriptor *sample = &gameSampleDescriptors[voice->sampleIndex];
    int volume = g->voiceVolume;
    int left, right, level;

    attr.voice = 1U << idx;
    attr.mask = 0x600E3;
    if (g->audioFlags & 1) {
        left = voice->volume.left;
        right = voice->volume.right;
        if (left < 0)
            left = -left;
        if (right < 0)
            right = -right;
        left += right;
        level = (volume * left) >> 9;
        attr.volume.left = level;
        attr.volume.right = level;
    } else {
        left = volume;
        attr.volume.left = (voice->volume.left * left) >> 8;
        attr.volume.right = (voice->volume.right * left) >> 8;
    }
    attr.note = voice->note;
    attr.sample_note = sample->sampleNote;
    attr.addr = sample->address;
    attr.adsr1 = sample->adsr1;
    attr.adsr2 = sample->adsr2;
    SpuSetVoiceAttr(&attr);
}

/* The per-frame voice update: sets the volumes for the current mode, keys on
 * the voices flagged 1, steps each level toward its target, reads the key
 * status back to age or release voices, then keys off the ones flagged 2. */
void updateGameVoices(void)
{
    void tickSoundTimers(void);
    void stepSoundQueue(void);
    char status[24];
    s32 i;
    u32 keys;
    s32 mode;

    mode = getActiveStreamId() & 0x7FF;
#if defined(REGION_USA)
    if (mode < 49 || mode == 75 || mode == 77 || mode == 78 || mode == 87) {
#elif defined(REGION_EUR)
    if (mode < 42 || mode == 68 || mode == 70 || mode == 71) {
#else
    if (mode == 0x1E6 || (u32)(mode - 0x23) < 0x24) {
#endif
        setGameCdVolume(gameDisplayState->cdVolume);
    } else {
        setGameCdVolume(gameDisplayState->voiceVolume);
    }
    if (gameDisplayState->flags & 0x20000000) {
        setGameMasterVolume(0);
    } else {
        setGameMasterVolume(0x3FFF);
    }
    if (~gameDisplayState->flags & 0x20000000) {
        tickSoundTimers();
    }
    stepSoundQueue();
    keys = 0;
    for (i = 0; i < 24; i++) {
        if (gameVoices[i].flags & 1) {
            keys |= 1 << i;
            gameVoices[i].flags &= 0xFE;
            applyGameVoiceAttributes(i);
            if (gameVoices[i].flags & 0x10) {
                gameVoices[i].flags &= 0xEF;
            }
        }
        if (gameVoices[i].levelFramesRemaining > 0) {
            gameVoices[i].currentLevel += (gameVoices[i].targetLevel - gameVoices[i].currentLevel) / gameVoices[i].levelFramesRemaining;
            if (gameVoices[i].levelFramesRemaining > 0) {
                gameVoices[i].levelFramesRemaining--;
            }
        } else {
            gameVoices[i].currentLevel = gameVoices[i].targetLevel;
        }
        if (gameVoices[i].currentLevel != 0x80) {
            gameVoices[i].flags |= 0x10;
        }
        if (gameVoices[i].flags & 0x10) {
            applyGameVoiceVolumeAndNote(i);
            gameVoices[i].flags &= 0xEF;
        }
    }
    SpuSetKey(1, keys);
    SpuGetAllKeysStatus(status);
    for (i = 0; i < 24; i++) {
        u8 *timer = &gameVoices[i].keyOffTimer;

        if (status[i] == 1) {
            *timer = 8;
        } else if (status[i] != 2) {
            if (status[i] == 0) {
                if (gameVoices[i].state != 0) {
                    gameVoices[i].flags = 4;
                }
            } else if (*timer == 0 || --*timer == 0) {
                requestGameVoiceKeyOff(i);
            }
        }
    }
    for (i = 0; i < 24; i++) {
        if (gameVoices[i].flags & 4) {
            releaseGameVoice(i);
        }
    }
    keys = 0;
    for (i = 0; i < 24; i++) {
        if (gameVoices[i].flags & 2) {
            keys |= 1 << i;
        }
    }
    SpuSetKey(0, keys);
}

int initGameVoice(int sample, int idx)
{
    GameVoice *p;
    GameSampleDescriptor *q;
    s16 t;

    if (idx == 0xFF)
        return 0xFF;
    p = &gameVoices[idx];
    p->flags = 1;
    p->keyOffTimer = 0x10;
    p->state = 1;
    q = &gameSampleDescriptors[sample];
    p->sampleIndex = sample;
    p->initialVolume.left = p->volume.left = q->left;
    p->initialVolume.right = p->volume.right = q->right;
    p->note = t = q->defaultNote;
    p->initialNote = t;
    p->targetLevel = 0x80;
    p->currentLevel = 0x80;
    p->levelFramesRemaining = 0;
    return idx;
}

int releaseGameVoice(int idx)
{
    GameVoice *p;

    if (idx == 0xFF)
        return 0xFF;

    p = &gameVoices[idx];
    p->sampleIndex = 0xFF;
    p->flags = 0;
    p->keyOffTimer = 0;
    p->targetLevel = 0x80;
    p->currentLevel = 0x80;
    p->levelFramesRemaining = 0;
    p->state = 0;
    return idx;
}

void resetGameVoices(void)
{
    int i;
    GameVoice *p;

    for (i = 0; i < 24; i++) {
        p = &gameVoices[i];
        p->sampleIndex = 0xFF;
        p->flags = 0;
        p->keyOffTimer = 0;
        p->state = 0;
        p->targetLevel = 0x80;
        p->currentLevel = 0x80;
        p->levelFramesRemaining = 0;
    }
}

int offsetPackedNote(int a0, int a1)
{
    int v;

    v = ((a0 & 0xFF00) >> 1) | (a0 & 0x7F);
    a1 += v;
    return (short)(((a1 & 0x7F80) << 1) | (a1 & 0x7F));
}

int restoreGameVoice(int idx)
{
    GameVoice *p;

    if (idx == 0xFF)
        return 0xFF;
    p = &gameVoices[idx];
    p->flags |= 0x10;
    p->volume = p->initialVolume;
    p->note = p->initialNote;
    return idx;
}

/* PROTO: Callers discard v0. A void signature shortens the final clamp. */
s32 updateSoundDirection(void *a0, s32 *a1, VECTOR *a2)
{
    MATRIX m;
    VECTOR v;
    VECTOR out;
    s32 d;
    s32 t;

    d = worldDistance(a1, a2);
    if (((Unk8002E8DC *)a0)->distance == 0 || ((Unk8002E8DC *)a0)->distance == 0x100000) {
        ((Unk8002E8DC *)a0)->closingDelta = 0;
    } else {
        ((Unk8002E8DC *)a0)->closingDelta = ((Unk8002E8DC *)a0)->distance - d;
    }
    t = ((Unk8002E8DC *)a0)->closingDelta;
    if (t < 0) {
        t = -t;
    }
    if (t >= 0x12D) {
        ((Unk8002E8DC *)a0)->closingDelta = 0;
    }
    ((Unk8002E8DC *)a0)->distance = d;
    buildTransposedYxzRotationQ12((SVECTOR *)(a1 + 4), &m);
    v.vx = (a2->vx - a1[0]) >> 12;
    v.vy = (a2->vy - a1[1]) >> 12;
    v.vz = (a2->vz - a1[2]) >> 12;
    ApplyMatrixLV(&m, &v, &out);
    ((Unk8002E8DC *)a0)->listenerAngle = angleAtan2(out.vz, out.vx) & 0x3FFF;
    if (out.vz >= 0) {
        ((Unk8002E8DC *)a0)->blendOffset += 0x100;
    } else {
        ((Unk8002E8DC *)a0)->blendOffset -= 0x100;
    }
    if (((Unk8002E8DC *)a0)->blendOffset > 0x400) {
        ((Unk8002E8DC *)a0)->blendOffset = 0x400;
    } else if (((Unk8002E8DC *)a0)->blendOffset < -0x400) {
        ((Unk8002E8DC *)a0)->blendOffset = -0x400;
    }
}

void resetSoundDirection(void *a0)
{
    *(int *)(a0 + 4) = 0;
    *(int *)(a0 + 0) = 0x100000;
    *(short *)(a0 + 8) = 0;
    *(short *)(a0 + 0xA) = 0;
}

s32 attenuateGameVoiceByDistance(s32 idx, Unk8002E8DC *src, s32 shift)
{
    GameVoice *p;
    s32 v, result;

    if (idx == 0xFF)
        return 0xFF;
    p = &gameVoices[idx];
    p->flags |= 0x10;
    v = (u32)src->distance << shift;
    v = 0x3FFFU - (u32)v;
    if (v < 0)
        v = 0;
    if (v > 0x4000)
        v = 0x4000;
    v = v * v;
    v >>= 14;
    result = p->volume.left * v;
    p->volume.right = result >> 14;
    p->volume.left = p->volume.right;
    return idx;
}

#include "angle_tables.inc"

s32 panGameVoiceByDirection(s32 idx, void *arg)
{
    GameVoice *p;
    s32 x, a, lim, px, py;

    if (idx == 0xFF) {
        return 0xFF;
    }
    p = &gameVoices[idx];
    p->flags |= 0x10;
    x = p->volume.left;
    a = (((Unk8002E8DC *)arg)->listenerAngle >> 1) & 0x3FFF;
    px = x * angleSinTable[a];
    py = x * angleSinTable[a + 0x1000];
    p->volume.left = px >> 14;
    p->volume.right = py >> 14;
    if (p->volume.left < 0) {
        p->volume.left = -p->volume.left;
    }
    if (p->volume.right < 0) {
        p->volume.right = -p->volume.right;
    }
    lim = 0x4000 - (((Unk8002E8DC *)arg)->distance << 6);
    if (lim < 0) {
        lim = 0;
    }
    x = (x * lim) >> 14;
    if (p->volume.left < x) {
        p->volume.left = x;
    }
    if (p->volume.right < x) {
        p->volume.right = x;
    }
    if (p->volume.left >= 0x4000) {
        p->volume.left = 0x3FFF;
    }
    if (p->volume.right >= 0x4000) {
        p->volume.right = 0x3FFF;
    }
    return idx;
}

int invertLeftVolumeForNegativeOffset(int idx, int a1)
{
    char *p;
    unsigned short h;

    if (idx == 0xFF) return 0xFF;
    p = (char *)&gameVoices[idx];
    p[1] |= 0x10;
    if (a1 < 0) {
        h = *(unsigned short *)(p + 4);
        h = -h;
        *(unsigned short *)(p + 4) = h;
    }
    return idx;
}

s32 mixVoicePair(s32 src, s32 dst, Unk8002E8DC *source)
{
    GameVoice *from;
    GameVoice *to;
    u8 negative;
    s32 co, si;
    s16 offset;
    int angle;

    if (src == 0xFF) {
        return src;
    }
    if (dst == 0xFF) {
        return 0xFF;
    }
    from = &gameVoices[src];
    from->flags |= 0x10;
    to = &gameVoices[dst];
    to->flags |= 0x10;
    to->note = from->note;
    if (to->volume.left < 0) {
        negative = 1;
    } else {
        negative = ((u16)to->volume.right >> 14) & 2;
    }
    offset = source->blendOffset;
    if (offset > 0x400) {
        to->volume.left = 0;
        to->volume.right = 0;
    } else if (offset < -0x400) {
        to->volume.left = from->volume.left;
        to->volume.right = from->volume.right;
        from->volume.left = 0;
        from->volume.right = 0;
    } else {
        angle = (offset + 0x400) * 2;
        to->volume.left = (from->volume.left * (co = angleSinTable[(angle & 0x3FFF) + 0x1000])) >> 14;
        to->volume.right = (from->volume.right * co) >> 14;
        from->volume.left = (from->volume.left * (si = angleSinTable[angle & 0x3FFF])) >> 14;
        from->volume.right = (from->volume.right * si) >> 14;
    }
    if (negative == 1) {
        to->volume.left = -to->volume.left;
    } else if (negative == 2) {
        to->volume.right = -to->volume.right;
    } else if (to->volume.left > to->volume.right) {
        to->volume.right = -to->volume.right;
    } else {
        to->volume.left = -to->volume.left;
    }
    return src;
}

int adjustVoiceNoteForDistanceChange(int idx, int *arg) {
    char *s0;
    int v1;

    if (idx == 0xFF) return idx;
    s0 = (char *)gameVoices + idx * 20;
    ((GameVoice *)s0)->flags |= 0x10;
    v1 = ((arg[1] + 0x470) * 0x200) / 0x8E0;
    if (v1 < 0) v1 = 0;
    if (v1 >= 0x200) v1 = 0x1FF;
    ((GameVoice *)s0)->note = offsetPackedNote(((GameVoice *)s0)->initialNote, audioPitchCurve[v1]);
    return idx;
}

void initApproachSound(u8 *p, u8 a, u8 b, s16 c, u8 d)
{
    int t;

    t = 0xFF;
    p[0] = 0;
    p[1] = a;
    p[2] = b;
    *(s16 *)(p + 4) = c;
    p[3] = t;
    p[6] = d;
}

u8 updateApproachSound(void *a_, void *b_)
{
    Unk8002E8DC *a = a_;
    ApproachVoiceState *b = b_;
    u8 t;

    if (b->triggered == 0 && (u32)a->distance < b->distanceLimit) {
        t = b->closingThreshold;
        if (t < a->closingDelta) {
            b->triggered = 1;
            if (a->blendOffset >= 0) {
                b->voiceIndex = playGameSampleOnFreeVoice(b->nonnegativeSample);
            } else {
                b->voiceIndex = playGameSampleOnFreeVoice(b->negativeSample);
            }
        } else if ((t >> 1) < a->closingDelta) {
            b->triggered = 1;
            b->voiceIndex = playGameSample(rand() % 3 + 10);
        }
        offsetGameVoiceNote(b->voiceIndex, -(rand() & 0x3FF));
    }
    if (b->triggered == 1) {
        if (b->voiceIndex != 0xFF) {
            if (gameVoices[b->voiceIndex].state == 0) {
                b->voiceIndex = 0xFF;
                b->triggered = 0;
            }
        }
    }
    return b->voiceIndex;
}

void initVoiceModulation(u8 *arg0, u8 arg1)
{
    arg0[0] = 0;
    arg0[1] = arg1;
}

void setVoiceVolumeModulation(unsigned char *a0, unsigned char a1, unsigned char a2)
{
    unsigned char v = a0[0];
    a0[2] = a1;
    *(short *)(a0 + 4) = a2;
    *(short *)(a0 + 8) = 0;
    a0[0] = v | 1;
}

void setVoiceNoteModulation(u8 *a0, u8 a1, unsigned short a2)
{
    unsigned char v = a0[0];
    a0[3] = a1;
    *(short *)(a0 + 6) = a2 & 0xFF;
    *(short *)(a0 + 0xA) = 0;
    a0[0] = v | 2;
}

int stepVoiceModulation(EffA *p)
{
    GameVoice *q;

    if (p->idx == 0xFF)
        return 0xFF;
    q = &gameVoices[p->idx];
    if (p->flags & 1) {
        int t = ((p->c << 14) / p->n1);
        int d = (angleSinTable[t & 0x3FFF] * p->a) >> 14;
        q->volume.left += d;
        q->volume.right += d;
        if (q->volume.left >= 0x4000)
            q->volume.left = 0x3FFF;
        if (q->volume.right >= 0x4000)
            q->volume.right = 0x3FFF;
        if (q->volume.left < 0)
            q->volume.left = 0;
        if (q->volume.right < 0)
            q->volume.right = 0;
        p->c++;
        if (!(p->c < p->n1))
            p->c = 0;
    }
    if (p->flags & 2) {
        int t = ((p->d << 14) / p->n2);
        int m = angleSinTable[t & 0x3FFF] * p->b;
        q->note = offsetPackedNote(q->note, (m << 2) >> 16);
        p->d++;
        if (!(p->d < p->n2))
            p->d = 0;
    }
    return p->idx;
}

int offsetGameVoiceNote(int id, int arg)
{
    short a1 = arg;
    GameVoice *p;
    int v;

    if (id == 0xFF)
        return id;
    p = &gameVoices[id];
    p->flags |= 0x10;
    v = offsetPackedNote(p->note, a1);
    p->note = v;
    return id;
}

void resetSoundTimers(void)
{
    int i;

    for (i = 0; i < 8; i++)
        clearSoundTimer(i);
}

void clearSoundTimer(int i)
{
    soundTimers[i].id = 0xFF;
    soundTimers[i].frames = -1;
}

int scheduleGameSample(unsigned char a0, short a1)
{
    int i;

    for (i = 0; i < 8; i++) {
        if (soundTimers[i].frames == -1) {
            soundTimers[i].id = a0;
            soundTimers[i].frames = a1;
            return i;
        }
    }
    return -1;
}

void tickSoundTimers(void)
{
    int i;

    for (i = 0; i < 8; i++) {
        int t = soundTimers[i].frames;
        unsigned short u = soundTimers[i].frames;
        if (t >= 0 && (soundTimers[i].frames = u - 1) == 0) {
            playGameSample(soundTimers[i].id);
            clearSoundTimer(i);
        }
    }
}

void resetSoundQueue(void)
{
    int i;

    soundQueueReadIndex = 0;
    soundQueueWriteIndex = 0;
    for (i = 0; i < 32; i++) {
        queuedSounds[i].sound = 0xFF;
        queuedSounds[i].voice = 0xFF;
        queuedSounds[i].frames = -1;
    }
}

void queueDelayedSound(s32 delay, s32 sound)
{
    QueuedSound *p = &queuedSounds[soundQueueWriteIndex];
    s16 *frames = &p->frames;

    *frames = delay;
    p->sound = sound;
    soundQueueWriteIndex = (soundQueueWriteIndex + 1) & 31;
}

void stepSoundQueue(void)
{
    QueuedSound *p = &queuedSounds[soundQueueReadIndex];
    s16 *frames = &p->frames;

    if (p->voice != 0xFF) {
        if (!gameVoices[p->voice].state) {
            /* FAKE(asm): keep the -1 load out of the active-voice branch delay slot. */
            __asm__ volatile("" : : : "memory");
            p->voice = 0xFF;
            p->sound = 0xFF;
            *frames = -1;
            soundQueueReadIndex = (soundQueueReadIndex + 1) & 31;
        }
    } else if (*frames != -1) {
        if (~gameDisplayState->flags & 0x20000000) {
            if (*frames == 0)
                p->voice = playGameSample(p->sound);
            (*frames)--;
        }
    } else {
        soundQueueWriteIndex = soundQueueReadIndex;
    }
}

void playGameSampleAtPosition(s32 a0, void *a1, s32 a2)
{
    Unk8002E8DC v;
    int h;
    unsigned char t = a2;
    void *p = a1;

    h = playGameSample(a0);
    if (h != 0xFF) {
        updateSoundDirection(&v, &stageScene->activeCamera->positionX, p);
        attenuateGameVoiceByDistance(h, &v, t);
        panGameVoiceByDirection(h, &v);
        invertLeftVolumeForNegativeOffset(h, v.blendOffset);
        offsetGameVoiceNote(h, (rand() & 0x3FF) - 0x200);
    }
}

void retriggerGameSampleAtPosition(s32 a0, void *a1, s32 a2)
{
    Unk8002E8DC v;
    int h;
    unsigned char t = a2;
    void *p = a1;

    h = restartGameSample(a0);
    if (h != 0xFF) {
        updateSoundDirection(&v, &stageScene->activeCamera->positionX, p);
        attenuateGameVoiceByDistance(h, &v, t);
        panGameVoiceByDirection(h, &v);
        invertLeftVolumeForNegativeOffset(h, v.blendOffset);
        offsetGameVoiceNote(h, (rand() & 0x3FF) - 0x200);
    }
}

/* Both callers discard the result. The int signature preserves the loop delay slots. */
int initTrackedSlots(int count)
{
    int i;

    slotChannels.count = count;
    for (i = 0; i < count; i++) {
        slotChannels.ids[0][i] = 3 * i + 6;
        slotChannels.ids[1][i] = 3 * i + 7;
        slotChannels.ids[2][i] = 3 * i + 8;
        trackedSlots[i].pendingVoiceFlags = 0;
        trackedSlots[i].objectIndex = -1;
        resetSoundDirection(&trackedSlots[i].direction);
        trackedSlots[i].alternate[0] = 0;
        trackedSlots[i].thirdVolume.right = 0;
        trackedSlots[i].thirdVolume.left = 0;
        trackedSlots[i].secondVolume.right = 0;
        trackedSlots[i].secondVolume.left = 0;
        trackedSlots[i].firstVolume.right = 0;
        trackedSlots[i].firstVolume.left = 0;
    }
    for (; i < 4; i++) {
        slotChannels.ids[0][i] = 0xFF;
        slotChannels.ids[1][i] = 0xFF;
        slotChannels.ids[2][i] = 0xFF;
    }
}

void resetTrackedSlots(void)
{
    int i;

    slotChannels.count = 0;
    for (i = 0; i < 4; i++) {
        requestGameVoiceKeyOff(slotChannels.ids[0][i]);
        requestGameVoiceKeyOff(slotChannels.ids[1][i]);
        requestGameVoiceKeyOff(slotChannels.ids[2][i]);
        slotChannels.ids[0][i] = 0xFF;
        slotChannels.ids[1][i] = 0xFF;
        slotChannels.ids[2][i] = 0xFF;

        trackedSlots[i].pendingVoiceFlags = 0;
        trackedSlots[i].objectIndex = -1;
        resetSoundDirection(&trackedSlots[i].direction);
        trackedSlots[i].alternate[0] = 0;
    }
}

void setTrackedSlotDistance(int idx, int val)
{
    trackedSlots[idx].direction.distance = val;
}

#ifdef REGION_INTERNATIONAL
extern u16 movieFramesLeft;
extern u8 trackedVoiceByType[64];
#else
extern u8 trackedVoiceByType[48];
#endif

void selectTrackedVoicePreset(int a0, int a1)
{
    unsigned short v;

    v = sceneObjectSlots[a1]->objectTypeId;
    if (v < sizeof(trackedVoiceByType)) {
        trackedSlots[a0].preset = trackedVoiceByType[v & 0x3F];
    }
}

/* Assigns the wanted objects to the tracked slots: a slot already holding an
 * object keeps it, the rest take the remaining objects in order (-1 frees the
 * slot). out[j] receives the slot used for ids[j]. */
void assignTrackedSlots(s32 *ids, s32 *out)
{
    s32 i;
    s32 j;
    u8 slots;
    u8 taken;

    slots = 0;
    taken = 0;
    for (i = 0; i < slotChannels.count; i++) {
        if (!((slots >> i) & 1)) {
            for (j = 0; j < slotChannels.count; j++) {
                if (!((taken >> j) & 1) && trackedSlots[i].objectIndex == ids[j]) {
                    out[j] = i;
                    slots |= 1 << i;
                    taken |= 1 << j;
                    break;
                }
            }
        }
    }
    for (i = 0; i < slotChannels.count; i++) {
        if (!((slots >> i) & 1)) {
            for (j = 0; j < slotChannels.count; j++) {
                if (!((taken >> j) & 1)) {
                    trackedSlots[i].objectIndex = ids[j];
                    if (ids[j] == -1) {
                        trackedSlots[i].pendingVoiceFlags |= 2;
                        resetSoundDirection(&trackedSlots[i].direction);
                    } else {
                        trackedSlots[i].pendingVoiceFlags |= 1;
                        selectTrackedVoicePreset(i, ids[j]);
                    }
                    out[j] = i;
                    slots |= 1 << i;
                    taken |= 1 << j;
                    break;
                }
            }
        }
    }
}

extern TrackedVoicePreset trackedVoicePresets[5];
void limitGameVoiceVolumeStep(unsigned char a0, VoiceVolume *p1, VoiceVolume *p2, int a3);

/* Each slot drives three channels. The first and third also run effect envelopes. */
void updateTrackedVoices(void *arg0)
{
#ifdef REGION_INTERNATIONAL
    enum { TRACKED_VOLUME_PERCENT = 60 };
#else
    enum { TRACKED_VOLUME_PERCENT = 30 };
#endif
    s32 i;
    s32 step;
    TrackedSlot *slot;
    TrackedVoicePreset *pre;
    VECTOR *pos;
    u8 first, second, third;
    Unk8002E8DC *dir;
    u8 *alternate;
    u8 *firstEffect;
    u8 *thirdEffect;

    for (i = 0; i < slotChannels.count; i++) {
        slot = &trackedSlots[i];
        pre = &trackedVoicePresets[slot->preset];
        pos = &trackedSlots[i].pose.position;
        dir = &trackedSlots[i].direction;
        alternate = trackedSlots[i].alternate;
        firstEffect = (u8 *)&trackedSlots[i].firstEffect;
        thirdEffect = (u8 *)&trackedSlots[i].thirdEffect;
        first = slotChannels.ids[0][i];
        second = slotChannels.ids[1][i];
        third = slotChannels.ids[2][i];
        if (first == 0xFF || second == 0xFF || third == 0xFF) {
            continue;
        }
        if (slot->pendingVoiceFlags & 1) {
            slot->pendingVoiceFlags &= ~1;
            playGameSampleOnVoice(pre->samples[0], first);
            playGameSampleOnVoice(pre->samples[1], second);
            playGameSampleOnVoice(pre->samples[2], third);
            gameVoices[first].initialNote = offsetPackedNote(gameVoices[first].initialNote, (s16)(first << 4));
            gameVoices[second].initialNote = offsetPackedNote(gameVoices[second].initialNote, (s16)(second << 4));
            gameVoices[third].initialNote = offsetPackedNote(gameVoices[third].initialNote, (s16)(third << 4));
            initApproachSound(alternate, pre->alternate[0], pre->alternate[1], pre->distanceLimit, pre->levelThreshold);
            initVoiceModulation(firstEffect, first);
            setVoiceVolumeModulation(firstEffect, pre->counts[0], pre->parameters[0]);
            setVoiceNoteModulation(firstEffect, pre->counts[1], pre->parameters[2]);
            initVoiceModulation(thirdEffect, third);
            setVoiceVolumeModulation(thirdEffect, pre->counts[2], pre->parameters[4]);
            setVoiceNoteModulation(thirdEffect, pre->counts[3], pre->parameters[6]);
        } else if (slot->pendingVoiceFlags & 2) {
            slot->pendingVoiceFlags &= ~2;
            setGameVoiceVolume(first, 0, 0);
            setGameVoiceVolume(second, 0, 0);
            setGameVoiceVolume(third, 0, 0);
            continue;
        }
        if (slot->objectIndex == -1) {
            setGameVoiceVolume(first, 0, 0);
            setGameVoiceVolume(second, 0, 0);
            setGameVoiceVolume(third, 0, 0);
            continue;
        }
        updateSoundDirection(dir, arg0, pos);
        setGameVoiceVolume(third, 0x1000, 0x1000);
        stepVoiceModulation((EffA *)thirdEffect);
        attenuateGameVoiceByDistance(third, dir, 4);
        panGameVoiceByDirection(third, dir);
        restoreGameVoice(first);
        stepVoiceModulation((EffA *)firstEffect);
        attenuateGameVoiceByDistance(first, dir, 2);
        panGameVoiceByDirection(first, dir);
        adjustVoiceNoteForDistanceChange(first, (int *)dir);
        mixVoicePair(first, second, dir);
        if (pos->vy < (s32)0xFF400000) {
            updateApproachSound(dir, alternate);
            if (alternate[0] == 1) {
                restoreGameVoice(alternate[3]);
                panGameVoiceByDirection(alternate[3], dir);
                adjustVoiceNoteForDistanceChange(alternate[3], (int *)dir);
                if (stageScene->sceneState & 0x20) {
                    gameVoices[alternate[3]].volume.left /= 2;
                    gameVoices[alternate[3]].volume.right /= 2;
                }
            }
        }
        if (stageScene->sceneState & 0x20) {
            gameVoices[first].volume.left = gameVoices[first].volume.left * TRACKED_VOLUME_PERCENT / 100;
            gameVoices[first].volume.right = gameVoices[first].volume.right * TRACKED_VOLUME_PERCENT / 100;
            gameVoices[second].volume.left = gameVoices[second].volume.left * TRACKED_VOLUME_PERCENT / 100;
            gameVoices[second].volume.right = gameVoices[second].volume.right * TRACKED_VOLUME_PERCENT / 100;
            gameVoices[third].volume.left = gameVoices[third].volume.left * TRACKED_VOLUME_PERCENT / 100;
            gameVoices[third].volume.right = gameVoices[third].volume.right * TRACKED_VOLUME_PERCENT / 100;
            step = 0x800;
#ifdef REGION_INTERNATIONAL
            if (gameDisplayState->stageIndex == 4 && movieFramesLeft < 30) {
                int left = gameVoices[first].volume.left;
                int gain = movieFramesLeft;

                gameVoices[first].volume.left = left * gain / 80;
                gameVoices[first].volume.right = gameVoices[first].volume.right * gain / 80;
                gameVoices[second].volume.left = gameVoices[second].volume.left * gain / 80;
                gameVoices[second].volume.right = gameVoices[second].volume.right * gain / 80;
                gameVoices[third].volume.left = gameVoices[third].volume.left * gain / 80;
                gameVoices[third].volume.right = gameVoices[third].volume.right * gain / 80;
            } else if (gameDisplayState->stageIndex == 10) {
                gameVoices[first].volume.left = 0;
                gameVoices[first].volume.right = 0;
                gameVoices[second].volume.left = 0;
                gameVoices[second].volume.right = 0;
                gameVoices[third].volume.left = 0;
                gameVoices[third].volume.right = 0;
            }
#endif
        } else {
            step = 0x200;
        }
        limitGameVoiceVolumeStep(first, &gameVoices[first].volume, &trackedSlots[i].firstVolume, step);
        limitGameVoiceVolumeStep(second, &gameVoices[second].volume, &trackedSlots[i].secondVolume, step);
        limitGameVoiceVolumeStep(third, &gameVoices[third].volume, &trackedSlots[i].thirdVolume, step);
        slot->firstVolume = gameVoices[first].volume;
        slot->secondVolume = gameVoices[second].volume;
        slot->thirdVolume = gameVoices[third].volume;
    }
}

void limitGameVoiceVolumeStep(unsigned char a0, VoiceVolume *p1, VoiceVolume *p2, int a3)
{
    int dx, dy;
    int m = -a3;

    dx = p1->left - p2->left;
    if (dx < m)
        dx = m;
    if (a3 < dx)
        dx = a3;
    dx += p2->left;
    dy = p1->right - p2->right;
    if (dy < m)
        dy = m;
    if (a3 < dy)
        dy = a3;
    dy += p2->right;
    setGameVoiceVolume(a0, (short)dx, (short)dy);
}

void initEngineVoiceState(void)
{
    engineVoiceSlot2 = 0xFF;
    engineVoiceSlot1 = 0xFF;
    engineVoiceSlot0 = 0xFF;
    engineSampleId1 = 0x54;
    engineVoicesStarted = 0;
    engineSampleId0 = 0;
    engineSampleId2 = 0x55;
}

void stopEngineVoices(void)
{
    requestGameVoiceKeyOff(engineVoiceSlot0);
    requestGameVoiceKeyOff(engineVoiceSlot1);
    requestGameVoiceKeyOff(engineVoiceSlot2);
    engineVoiceSlot2 = 0xFF;
    engineVoiceSlot1 = 0xFF;
    engineVoiceSlot0 = 0xFF;
}

/* Updates the three engine sounds from the flight state: starts them on the
 * first call, then sets each one's pitch and stereo volume. Retail keeps v0
 * live to the exit, so it is not a void function, though it sets no value. */
s32 updateEngineVoices(FlightAudio *arg0)
{
    /* The fields of a gameSampleDescriptors record this function reads. */
    typedef struct {
        char pad0[4];
        u16 left;
        u16 right;
        s16 pitch;
        char padA[10];
    } Sound;
#define SOUNDS ((Sound *)gameSampleDescriptors)
    s32 t;
    s32 v;
    s32 u;

    if (engineVoicesStarted == 0) {
        engineVoiceSlot0 = playGameSample(engineSampleId0);
        engineVoiceSlot1 = playGameSample(engineSampleId1);
        engineVoiceSlot2 = playGameSample(engineSampleId2);
        engineVoicesStarted++;
    }
    if (engineVoiceSlot2 != 0xFF) {
        setGameVoiceNote(engineVoiceSlot2, offsetPackedNote(SOUNDS[engineSampleId2].pitch, (s16)arg0->throttle >> 4));
        t = (s16)arg0->throttle >> 2;
        setGameVoiceVolume(engineVoiceSlot2, SOUNDS[engineSampleId2].left + t, SOUNDS[engineSampleId2].right + t);
    }
    if (engineVoiceSlot1 != 0xFF) {
        setGameVoiceNote(engineVoiceSlot1, offsetPackedNote(SOUNDS[engineSampleId1].pitch, ((arg0->speed - 0x24000) << 9) >> 16));
        t = arg0->retainedRollRate << 2;
        setGameVoiceVolume(engineVoiceSlot1, SOUNDS[engineSampleId1].left - t, SOUNDS[engineSampleId1].right + t);
    }
    if (engineVoiceSlot0 != 0xFF) {
        setGameVoiceNote(engineVoiceSlot0, offsetPackedNote(SOUNDS[engineSampleId0].pitch, (abs(arg0->retainedPitchRate) << 18) >> 16));
        t = abs(arg0->retainedPitchRate) << 3;
        v = arg0->groundClearance - 0x200000;
        if (v < 0) {
            v = 0;
        }
        if (v > 0x400000) {
            v = 0x400000;
        }
        u = t + 0x1000;
        t = u - (v >> 10);
        setGameVoiceVolume(engineVoiceSlot0, SOUNDS[engineSampleId0].left + t, SOUNDS[engineSampleId0].right + t);
    }
#undef SOUNDS
}

int initFlightSounds(void)
{
    initEngineVoiceState();
    initTrackedSlots(2);
    return 0;
}

int resetFlightSounds(void)
{
    stopEngineVoices();
    resetTrackedSlots();
    stopAllGameVoices();
    resetSoundTimers();
    resetSoundQueue();
    return 0;
}

int resetTrackedSounds(void)
{
    resetTrackedSlots();
    return 0;
}

s32 missionSoundTransitionNoOp(void)
{
    return 0;
}

int initMovieSounds(void)
{
    VECTOR *p = &slotOrigin;

    initTrackedSlots(2);
    p->vz = 0;
    p->vy = 0;
    p->vx = 0;
    return 0;
}

typedef struct {
    s16 id;
    u16 rx, ry, rz;
    s32 x, y, z, value;
} SlotSource;

typedef struct {
    s32 f0;
    u16 rx, ry, rz;
    s32 x, y, z;
    SlotSource entries[5];
} SlotInput;

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(SlotSource) == 24, "movie slot stride");
_Static_assert(__builtin_offsetof(SlotInput, entries) == 24, "movie slot header");
#endif

int applyMovieSlots(void *data)
{
    SlotInput *p = data;
    ObjectPose pose;
    VECTOR pos;
    s32 ids[4], order[4];
    int i;
    SlotSource *base = p->entries;
    TrackedSlot *slot;
    int index;

    pose.position.vx = (u32)p->x << 12;
    pose.position.vy = (u32)p->y << 12;
    pose.position.vz = (u32)p->z << 12;
    pose.rotation.vx = p->rx;
    pose.rotation.vy = p->ry;
    pose.rotation.vz = p->rz;
    worldDistance(&pose, &slotOrigin);
    slotOrigin = pose.position;
    for (i = 0; i < slotChannels.count; i++) {
        ids[i] = base[i].id;
    }
    assignTrackedSlots(ids, order);
    for (i = 0; i < slotChannels.count; i++) {
        index = order[i];
        slot = &trackedSlots[index];
        slot->pose.position.vx = (u32)base[i].x << 12;
        slot->pose.position.vy = (u32)base[i].y << 12;
        slot->pose.position.vz = (u32)base[i].z << 12;
        setTrackedSlotDistance(index, base[i].value);
        slot->pose.rotation.vx = base[i].rx;
        slot->pose.rotation.vy = base[i].ry;
        slot->pose.rotation.vz = base[i].rz;
    }
    updateTrackedVoices(&pose);
    /* The stream checks entry four again after each call, without advancing. */
    i = 4;
    while (base[i].id != -1) {
        pos.vx = (u32)base[i].x << 12;
        pos.vy = (u32)base[i].y << 12;
        pos.vz = (u32)base[i].z << 12;
        playGameSampleAtPosition(base[i].id, &pos, 4);
    }
    return 0;
}

int stopMovieSounds(void)
{
    stopAllGameVoices();
    resetTrackedSlots();
    return 0;
}

void buildYxzRotationQ12(SVECTOR *arg0, MATRIX *arg1)
{
    int x;
    int y;
    int z;
    int cx;
    int cz;
    int sy;
    int sz;
    int sx;
    int cy;
    int m02;
    int m10;
    int m11;
    int cysz;
    int cycz;
    int m22;
    int sycz;
    int sysz;
    int p;
    int q;
    int r;
    int u;
    int v;
    int w;
    int k;

    x = (u16)arg0->vx;
    z = (u16)arg0->vz;
    y = (u16)arg0->vy;
    cx = angleSinTable[(x & 0x3FFF) + 0x1000];
    cz = angleSinTable[(z & 0x3FFF) + 0x1000];
    sy = angleSinTable[y & 0x3FFF];
    sz = angleSinTable[z & 0x3FFF];
    gte_mtc2(cx, 8);
    gte_mtc2(sy, 9);
    gte_mtc2(sz, 10);
    gte_mtc2(cz, 11);
    sx = angleSinTable[x & 0x3FFF];
    gte_gpf0_b();
    cy = angleSinTable[(y & 0x3FFF) + 0x1000];
    gte_mfc2(m02, 25);
    gte_mfc2(m10, 26);
    gte_mfc2(m11, 27);
    gte_mtc2(cy, 8);
    gte_mtc2(sz, 9);
    gte_mtc2(cz, 10);
    gte_mtc2(cx, 11);
    arg1->m[0][2] = m02 >> 16;
    gte_gpf0_b();
    m10 >>= 16;
    m11 >>= 16;
    arg1->m[1][0] = m10;
    arg1->m[1][1] = m11;
    gte_mfc2(cysz, 25);
    gte_mfc2(cycz, 26);
    gte_mfc2(m22, 27);
    gte_mtc2(sy, 8);
    gte_mtc2(cz, 9);
    gte_mtc2(sz, 10);
    arg1->m[2][2] = m22 >> 16;
    gte_gpf0_b();
    q = cycz >> 14;
    arg1->m[1][2] = -sx >> 2;
    p = cysz >> 14;
    gte_mfc2(sycz, 25);
    gte_mfc2(sysz, 26);
    gte_mtc2(sx, 8);
    r = sycz >> 14;
    gte_mtc2(r, 9);
    gte_mtc2(p, 10);
    gte_mtc2(q, 11);
    gte_gpf0();
    gte_mfc2(u, 25);
    gte_mfc2(v, 26);
    gte_mfc2(w, 27);
    gte_mtc2(sx, 8);
    r = sysz >> 14;
    gte_mtc2(r, 9);
    arg1->m[0][1] = (u - cysz) >> 16;
    gte_gpf0_b();
    arg1->m[2][0] = (v - sycz) >> 16;
    arg1->m[2][1] = (sysz + w) >> 16;
    gte_mfc2_n(k, 25);
    arg1->m[0][0] = (cycz + k) >> 16;
}

void buildTransposedYxzRotationQ12(SVECTOR *arg0, MATRIX *arg1)
{
    int x;
    int y;
    int z;
    int cx;
    int cz;
    int sy;
    int sz;
    int sx;
    int cy;
    int m02;
    int m10;
    int m11;
    int cysz;
    int cycz;
    int m22;
    int sycz;
    int sysz;
    int p;
    int q;
    int r;
    int u;
    int v;
    int w;
    int k;

    x = (u16)arg0->vx;
    z = (u16)arg0->vz;
    y = (u16)arg0->vy;
    cx = angleSinTable[(x & 0x3FFF) + 0x1000];
    cz = angleSinTable[(z & 0x3FFF) + 0x1000];
    sy = angleSinTable[y & 0x3FFF];
    sz = angleSinTable[z & 0x3FFF];
    gte_mtc2(cx, 8);
    gte_mtc2(sy, 9);
    gte_mtc2(sz, 10);
    gte_mtc2(cz, 11);
    sx = angleSinTable[x & 0x3FFF];
    gte_gpf0_b();
    cy = angleSinTable[(y & 0x3FFF) + 0x1000];
    gte_mfc2(m02, 25);
    gte_mfc2(m10, 26);
    gte_mfc2(m11, 27);
    gte_mtc2(cy, 8);
    gte_mtc2(sz, 9);
    gte_mtc2(cz, 10);
    gte_mtc2(cx, 11);
    arg1->m[2][0] = m02 >> 16;
    gte_gpf0_b();
    m10 >>= 16;
    m11 >>= 16;
    arg1->m[0][1] = m10;
    arg1->m[1][1] = m11;
    gte_mfc2(cysz, 25);
    gte_mfc2(cycz, 26);
    gte_mfc2(m22, 27);
    gte_mtc2(sy, 8);
    gte_mtc2(cz, 9);
    gte_mtc2(sz, 10);
    arg1->m[2][2] = m22 >> 16;
    gte_gpf0_b();
    q = cycz >> 14;
    arg1->m[2][1] = -sx >> 2;
    p = cysz >> 14;
    gte_mfc2(sycz, 25);
    gte_mfc2(sysz, 26);
    gte_mtc2(sx, 8);
    r = sycz >> 14;
    gte_mtc2(r, 9);
    gte_mtc2(p, 10);
    gte_mtc2(q, 11);
    gte_gpf0();
    gte_mfc2(u, 25);
    gte_mfc2(v, 26);
    gte_mfc2(w, 27);
    gte_mtc2(sx, 8);
    r = sysz >> 14;
    gte_mtc2(r, 9);
    arg1->m[1][0] = (u - cysz) >> 16;
    gte_gpf0_b();
    arg1->m[0][2] = (v - sycz) >> 16;
    arg1->m[1][2] = (sysz + w) >> 16;
    gte_mfc2_n(k, 25);
    arg1->m[0][0] = (cycz + k) >> 16;
}

void buildYxzRotationQ14(SVECTOR *arg0, MATRIX *arg1)
{
    int x;
    int y;
    int z;
    int cx;
    int cz;
    int sy;
    int sz;
    int sx;
    int cy;
    int m02;
    int m10;
    int m11;
    int cysz;
    int cycz;
    int m22;
    int sycz;
    int sysz;
    int p;
    int q;
    int r;
    int u;
    int v;
    int w;
    int k;

    x = (u16)arg0->vx;
    z = (u16)arg0->vz;
    y = (u16)arg0->vy;
    cx = angleSinTable[(x & 0x3FFF) + 0x1000];
    cz = angleSinTable[(z & 0x3FFF) + 0x1000];
    sy = angleSinTable[y & 0x3FFF];
    sz = angleSinTable[z & 0x3FFF];
    gte_mtc2(cx, 8);
    gte_mtc2(sy, 9);
    gte_mtc2(sz, 10);
    gte_mtc2(cz, 11);
    sx = angleSinTable[x & 0x3FFF];
    gte_gpf0_b();
    cy = angleSinTable[(y & 0x3FFF) + 0x1000];
    gte_mfc2(m02, 25);
    gte_mfc2(m10, 26);
    gte_mfc2(m11, 27);
    gte_mtc2(cy, 8);
    gte_mtc2(sz, 9);
    gte_mtc2(cz, 10);
    gte_mtc2(cx, 11);
    arg1->m[0][2] = m02 >> 14;
    gte_gpf0_b();
    m10 >>= 14;
    m11 >>= 14;
    arg1->m[1][0] = m10;
    arg1->m[1][1] = m11;
    gte_mfc2(cysz, 25);
    gte_mfc2(cycz, 26);
    gte_mfc2(m22, 27);
    gte_mtc2(sy, 8);
    gte_mtc2(cz, 9);
    gte_mtc2(sz, 10);
    arg1->m[2][2] = m22 >> 14;
    gte_gpf0_b();
    q = cycz >> 14;
    arg1->m[1][2] = -sx;
    p = cysz >> 14;
    gte_mfc2(sycz, 25);
    gte_mfc2(sysz, 26);
    gte_mtc2(sx, 8);
    r = sycz >> 14;
    gte_mtc2(r, 9);
    gte_mtc2(p, 10);
    gte_mtc2(q, 11);
    gte_gpf0();
    gte_mfc2(u, 25);
    gte_mfc2(v, 26);
    gte_mfc2(w, 27);
    gte_mtc2(sx, 8);
    r = sysz >> 14;
    gte_mtc2(r, 9);
    arg1->m[0][1] = (u - cysz) >> 14;
    gte_gpf0_b();
    arg1->m[2][0] = (v - sycz) >> 14;
    arg1->m[2][1] = (sysz + w) >> 14;
    gte_mfc2_n(k, 25);
    arg1->m[0][0] = (cycz + k) >> 14;
}

void buildZxyRotationQ14(SVECTOR *arg0, MATRIX *arg1)
{
    int x;
    int y;
    int z;
    int cx;
    int cy;
    int sy;
    int sz;
    int sx;
    int cz;
    int cxsz;
    int cxsy;
    int cxcy;
    int czcx;
    int czcy;
    int czsy;
    int szcy;
    int szsy;
    int p;
    int q;
    int r;
    int u;
    int v;
    int w;
    int k;

    x = (u16)arg0->vx;
    y = (u16)arg0->vy;
    z = (u16)arg0->vz;
    cx = angleSinTable[(x & 0x3FFF) + 0x1000];
    cy = angleSinTable[(y & 0x3FFF) + 0x1000];
    sy = angleSinTable[y & 0x3FFF];
    sz = angleSinTable[z & 0x3FFF];
    gte_mtc2(cx, 8);
    gte_mtc2(sz, 9);
    gte_mtc2(sy, 10);
    gte_mtc2(cy, 11);
    sx = angleSinTable[x & 0x3FFF];
    gte_gpf0_b();
    cz = angleSinTable[(z & 0x3FFF) + 0x1000];
    gte_mfc2(cxsz, 25);
    gte_mfc2(cxsy, 26);
    gte_mfc2(cxcy, 27);
    gte_mtc2(cz, 8);
    gte_mtc2(cx, 9);
    gte_mtc2(cy, 10);
    gte_mtc2(sy, 11);
    arg1->m[0][1] = -cxsz >> 14;
    gte_gpf0_b();
    arg1->m[2][0] = -cxsy >> 14;
    arg1->m[2][1] = sx;
    gte_mfc2(czcx, 25);
    gte_mfc2(czcy, 26);
    gte_mfc2(czsy, 27);
    gte_mtc2(sz, 8);
    gte_mtc2(cy, 9);
    gte_mtc2(sy, 10);
    arg1->m[2][2] = cxcy >> 14;
    gte_gpf0_b();
    r = czsy >> 14;
    czcx >>= 14;
    p = czcy >> 14;
    arg1->m[1][1] = czcx;
    gte_mfc2(szsy, 26);
    gte_mfc2(szcy, 25);
    q = szsy >> 14;
    gte_mtc2(sx, 8);
    gte_mtc2(r, 9);
    gte_mtc2(p, 10);
    gte_mtc2(q, 11);
    gte_gpf0();
    r = szcy >> 14;
    gte_mfc2(u, 25);
    gte_mfc2(v, 26);
    gte_mfc2(w, 27);
    gte_mtc2(sx, 8);
    gte_mtc2(r, 9);
    arg1->m[0][0] = (czcy - w) >> 14;
    gte_gpf0_b();
    arg1->m[1][0] = (szcy + u) >> 14;
    arg1->m[1][2] = (szsy - v) >> 14;
    gte_mfc2_n(k, 25);
    arg1->m[0][2] = (czsy + k) >> 14;
}

int angleAtan2(int a0, int a1)
{
    int i = 0;
    int oct = 0;
    int flip = 0;
    int tbl[8] = { 0, 0x1000, 0x2000, 0x1000, 0x4000, 0x3000, 0x2000, 0x3000 };
    int v;

    if (a1 == 0 && a0 == 0) {
        return 0;
    }
    if (a0 < 0) {
        oct += 4;
        a0 = -a0;
        flip ^= 1;
    }
    if (a1 < 0) {
        oct += 2;
        a1 = -a1;
        flip ^= 1;
    }
    if (a0 < a1) {
        if (a1 != 0) {
            i = (a0 << 11) / a1;
        }
    } else {
        if (a1 != a0) {
            oct += 1;
            flip ^= 1;
        }
        if (a0 != 0) {
            i = (a1 << 11) / a0;
        }
    }
    v = angleAtanTable[i];
    if (flip) {
        v = -v;
    }
    v += tbl[oct];
    if (v >= 0x2000) {
        v -= 0x4000;
    }
    return v;
}

int angleAsin(int a0)
{
    int a1;
    int t;

    a1 = a0;
    t = a0;
    if (t < 0)
        t = -t;
    if (t >= 0x4001)
        t = 0x4000;
    t = angleAsinTable[t];
    if (a1 < 0)
        t = -t;
    return t;
}

void rotateVectorByAngles(VECTOR *m, SVECTOR *r, VECTOR *v)
{
    MATRIX buf;

    buildYxzRotationQ14(r, &buf);
    ApplyMatrixLV(&buf, m, v);
    v->vx = v->vx >> 2;
    v->vy = v->vy >> 2;
    v->vz = v->vz >> 2;
}

static const VECTOR orientationForward = {0, 0, 0x4000, 0};
static const VECTOR orientationUp = {0, -0x4000, 0, 0};

#define ABS(v) ((v) >= 0 ? (v) : -(v))

/* Turns the orientation rot by the small rotation delta and writes the
   resulting angles back. Two reference vectors go through delta's matrix and
   then rot's; the new pitch and yaw come from the first, the roll from the
   second after undoing pitch and yaw, and all three are folded back into
   range. Near the poles (|pitch| close to 0x1000) small pitch and yaw steps
   are doubled, up to three times. */
void applyOrientationDelta(SVECTOR *rot, SVECTOR *delta)
{
    MATRIX m;
    SVECTOR sv;
    VECTOR forward = orientationForward;
    VECTOR up = orientationUp;
    VECTOR turnedForward;
    VECTOR turnedUp;
    s32 x;
    s32 y;
    s32 z;
    s32 r;

    sv.vx = delta->vx;
    sv.vy = delta->vy;
    sv.vz = delta->vz;
    if (ABS(rot->vx) > 0xF90 && ABS(sv.vx) < 8) {
        sv.vx <<= 1;
    }
    if (ABS(rot->vx) > 0xF88 && ABS(sv.vy) < 8) {
        sv.vy <<= 1;
    }
    if (ABS(rot->vx) > 0xFC8 && ABS(sv.vx) < 12) {
        sv.vx <<= 1;
    }
    if (ABS(rot->vx) > 0xFC0 && ABS(sv.vy) < 12) {
        sv.vy <<= 1;
    }
    if (ABS(rot->vx) > 0xFE0 && ABS(sv.vx) < 16) {
        sv.vx <<= 1;
    }
    if (ABS(rot->vx) > 0xFDA && ABS(sv.vy) < 16) {
        sv.vy <<= 1;
    }
    buildYxzRotationQ14(&sv, &m);
    gte_SetRotMatrix(&m);
    ApplyRotMatrixLV(&forward, &turnedForward);
    ApplyRotMatrixLV(&up, &turnedUp);
    buildYxzRotationQ14(rot, &m);
    gte_SetRotMatrix(&m);
    ApplyRotMatrixLV(&turnedForward, &turnedForward);
    ApplyRotMatrixLV(&turnedUp, &turnedUp);
    turnedUp.vx >>= 4;
    turnedUp.vy >>= 4;
    turnedUp.vz >>= 4;
    x = angleAsin(-turnedForward.vy >> 4);
    r = angleAtan2(-turnedForward.vx, turnedForward.vz);
    y = -r;
    sv.vx = -x;
    sv.vy = r;
    sv.vz = 0;
    buildZxyRotationQ14(&sv, &m);
    gte_SetRotMatrix(&m);
    ApplyRotMatrixLV(&turnedUp, &turnedUp);
    turnedUp.vx >>= 2;
    turnedUp.vy >>= 2;
    turnedUp.vz >>= 2;
    z = angleAtan2(turnedUp.vx, -turnedUp.vy);
    if (x > 0x1000) {
        x = 0x2000 - x;
        y += 0x2000;
        z += 0x2000;
    }
    if (x < -0x1000) {
        x = -0x2000 - x;
        y += 0x2000;
        z += 0x2000;
    }
    if (y >= 0x2000) {
        y -= 0x4000;
    }
    if (y < -0x2000) {
        y += 0x4000;
    }
    if (z >= 0x2000) {
        z -= 0x4000;
    }
    if (z < -0x2000) {
        z += 0x4000;
    }
    rot->vx = x;
    rot->vy = y;
    rot->vz = z;
}

/* applyOrientationDelta with the result written to out instead of back to rot. */
void composeOrientationDelta(SVECTOR *rot, SVECTOR *delta, SVECTOR *out)
{
    MATRIX m;
    SVECTOR sv;
    VECTOR forward = orientationForward;
    VECTOR up = orientationUp;
    VECTOR turnedForward;
    VECTOR turnedUp;
    s32 x;
    s32 y;
    s32 z;
    s32 r;

    sv.vx = delta->vx;
    sv.vy = delta->vy;
    sv.vz = delta->vz;
    if (ABS(rot->vx) > 0xF90 && ABS(sv.vx) < 8) {
        sv.vx <<= 1;
    }
    if (ABS(rot->vx) > 0xF88 && ABS(sv.vy) < 8) {
        sv.vy <<= 1;
    }
    if (ABS(rot->vx) > 0xFC8 && ABS(sv.vx) < 12) {
        sv.vx <<= 1;
    }
    if (ABS(rot->vx) > 0xFC0 && ABS(sv.vy) < 12) {
        sv.vy <<= 1;
    }
    if (ABS(rot->vx) > 0xFE0 && ABS(sv.vx) < 16) {
        sv.vx <<= 1;
    }
    if (ABS(rot->vx) > 0xFDA && ABS(sv.vy) < 16) {
        sv.vy <<= 1;
    }
    buildYxzRotationQ14(&sv, &m);
    gte_SetRotMatrix(&m);
    ApplyRotMatrixLV(&forward, &turnedForward);
    ApplyRotMatrixLV(&up, &turnedUp);
    buildYxzRotationQ14(rot, &m);
    gte_SetRotMatrix(&m);
    ApplyRotMatrixLV(&turnedForward, &turnedForward);
    ApplyRotMatrixLV(&turnedUp, &turnedUp);
    turnedUp.vx >>= 4;
    turnedUp.vy >>= 4;
    turnedUp.vz >>= 4;
    x = angleAsin(-turnedForward.vy >> 4);
    r = angleAtan2(-turnedForward.vx, turnedForward.vz);
    y = -r;
    sv.vx = -x;
    sv.vy = r;
    sv.vz = 0;
    buildZxyRotationQ14(&sv, &m);
    gte_SetRotMatrix(&m);
    ApplyRotMatrixLV(&turnedUp, &turnedUp);
    turnedUp.vx >>= 2;
    turnedUp.vy >>= 2;
    turnedUp.vz >>= 2;
    z = angleAtan2(turnedUp.vx, -turnedUp.vy);
    if (x > 0x1000) {
        x = 0x2000 - x;
        y += 0x2000;
        z += 0x2000;
    }
    if (x < -0x1000) {
        x = -0x2000 - x;
        y += 0x2000;
        z += 0x2000;
    }
    if (y >= 0x2000) {
        y -= 0x4000;
    }
    if (y < -0x2000) {
        y += 0x4000;
    }
    if (z >= 0x2000) {
        z -= 0x4000;
    }
    if (z < -0x2000) {
        z += 0x4000;
    }
    out->vx = x;
    out->vy = y;
    out->vz = z;
}

s32 getTargetAnglesWithRoll(s32 *a0, VECTOR *a1, s16 *out)
{
    MATRIX m;
    VECTOR v;
    s32 x;
    s32 y;
    s32 z;
    s32 len;
    s32 a;
    s32 b;
    s32 sh;

    buildTransposedYxzRotationQ12((SVECTOR *)(a0 + 4), &m);
    gte_SetRotMatrix(&m);
    x = (a0[0] - a1->vx) >> 12;
    y = (a0[1] - a1->vy) >> 12;
    z = (a0[2] - a1->vz) >> 12;
    a = x >= 0 ? x : -x;
    a += y >= 0 ? y : -y;
    a += z >= 0 ? z : -z;
    if (a > 0xAFFF) {
        len = 0x100000;
    } else {
        len = gteVectorLength(x, y, z);
    }
    v.vx = x;
    v.vy = y;
    v.vz = z;
    ApplyRotMatrixLV(&v, &v);
    x = v.vx;
    y = v.vy;
    z = v.vz;
    a = (x >= 0 ? x : -x) + (z >= 0 ? z : -z);
    if (a > 0x57FFF) {
        b = 0x100000;
    } else {
        sh = 3;
        if (a <= 0xAFFF) {
            sh = 0;
        }
        b = gteVectorLength(x >> sh, 0, z >> sh) << sh;
    }
    out[0] = angleAtan2(y, b);
    out[1] = -angleAtan2(x, -z);
    out[2] = -angleAtan2(x, y);
    if ((out[1] >= 0 ? out[1] : -out[1]) > 0x1000) {
        len = -len;
    }
    return len;
}

/* The angles from a0 (a position, then a rotation at +0x10) toward the point
   a1, taking only the first two of a0's own angles: the offset in 1/4096
   units goes through the inverse rotation, and pitch, yaw and a third angle
   come from angleAtan2. Returns the distance (0x100000 when out of range
   for the square root), negated when the yaw is past a quarter turn.
   getTargetAnglesWithRoll is the same with all three of a0's angles. */
s32 getTargetAnglesIgnoringRoll(s32 *a0, s32 *a1, s16 *out)
{
    MATRIX m;
    VECTOR v;
    SVECTOR sv;
    s32 x;
    s32 y;
    s32 z;
    s32 len;
    s32 a;
    s32 b;
    s32 sh;

    sv.vx = ((SVECTOR *)(a0 + 4))->vx;
    sv.vy = ((SVECTOR *)(a0 + 4))->vy;
    sv.vz = 0;
    buildTransposedYxzRotationQ12(&sv, &m);
    gte_SetRotMatrix(&m);
    x = (a0[0] - a1[0]) >> 12;
    y = (a0[1] - a1[1]) >> 12;
    z = (a0[2] - a1[2]) >> 12;
    a = x >= 0 ? x : -x;
    a += y >= 0 ? y : -y;
    a += z >= 0 ? z : -z;
    if (a > 0xAFFF) {
        len = 0x100000;
    } else {
        len = gteVectorLength(x, y, z);
    }
    v.vx = x;
    v.vy = y;
    v.vz = z;
    ApplyRotMatrixLV(&v, &v);
    x = v.vx;
    y = v.vy;
    z = v.vz;
    a = (x >= 0 ? x : -x) + (z >= 0 ? z : -z);
    if (a > 0x57FFF) {
        b = 0x100000;
    } else {
        sh = 3;
        if (a <= 0xAFFF) {
            sh = 0;
        }
        b = gteVectorLength(x >> sh, 0, z >> sh) << sh;
    }
    out[0] = angleAtan2(y, b);
    out[1] = -angleAtan2(x, -z);
    out[2] = -angleAtan2(x, y);
    if ((out[1] >= 0 ? out[1] : -out[1]) > 0x1000) {
        len = -len;
    }
    return len;
}

void vectorToPitchYaw(VECTOR *v, SVECTOR *out)
{
    int x, y, z;
    int s, horizontal, shift, pitch, yaw;
    int lim;

    lim = 0xAFFFF;
    x = v->vx;
    z = v->vz;
    y = v->vy;

    s = abs(x) + abs(z);
    if (s <= lim) {
        int px = x;
        int pz = z;
        shift = 0;
        if (s > 0xB000) {
            px = x >> 4;
            pz = z >> 4;
            shift = 4;
        }
        horizontal = gteVectorLength(px, 0, pz) << shift;
    } else {
        horizontal = 0x100000;
    }
    pitch = angleAtan2(-y, horizontal);
    yaw = angleAtan2(x, z);
    if (pitch > 0x1000) {
        pitch = 0x2000 - pitch;
        yaw += 0x2000;
    }
    if (pitch < -0x1000) {
        pitch = -0x2000 - pitch;
        yaw += 0x2000;
    }
    if (yaw >= 0x2000)
        yaw -= 0x4000;
    if (yaw < -0x2000)
        yaw += 0x4000;
    out->vx = pitch;
    out->vy = yaw;
    out->vz = 0;
}

void q12VectorToPitchYaw(int *v, short *out)
{
    int a, b, c, x, y, z, s, shift, d, pitch, yaw, ax, az;

    a = v[0];
    b = v[1];
    c = v[2];
    x = a >> 12;
    y = b >> 12;
    z = c >> 12;
    s = abs(x) + abs(z);
    if (s <= 0xAFFFF) {
        ax = x;
        az = z;
        shift = 0;
        if (s > 0xB000) {
            ax = a >> 16;
            az = c >> 16;
            shift = 4;
        }
        d = gteVectorLength(ax, 0, az) << shift;
    } else {
        d = 0x100000;
    }
    pitch = angleAtan2(-y, d);
    yaw = angleAtan2(x, z);
    if (pitch > 0x1000) {
        pitch = 0x2000 - pitch;
        yaw += 0x2000;
    }
    if (pitch < -0x1000) {
        pitch = -0x2000 - pitch;
        yaw += 0x2000;
    }
    if (yaw >= 0x2000) {
        yaw -= 0x4000;
    }
    if (yaw < -0x2000) {
        yaw += 0x4000;
    }
    out[0] = pitch;
    out[1] = yaw;
    out[2] = 0;
}

int evaluateNegatedQ12Ramp(int value)
{
    int delta;

    value = (s32)(0u - (u32)value) >> 12;
    if (value < 0)
        value = 0;
    if (value > 55000)
        value = 55000;
    delta = 30873;
    delta = value * delta / 55000;
    return 232307 - delta;
}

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

void initStageDrawBuffersAndReplay(s32 arg0)
{
    int i;
    int off;
    Unk800BCE4C **p;
    Unk800BCE4C *q;
    s32 v;

    setResidentArenaCursor(arg0);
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

void allocateStageDrawBuffers(u32 arg0)
{
    int i;

    setResidentArenaCursor(arg0);
    i = 0;
    do {
        int o = i << 2;
        *(void **)((char *)stageScene + o + 0x18) = allocResidentBytes(0x4000);
        *(void **)((char *)stageScene + o + 0x20) = allocResidentBytes(0x1B800);
        i++;
    } while (i < 2);
}
