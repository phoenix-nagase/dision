#include "ace3/sound_stream.h"

StreamCursor *streamCursorPtr;
CdDriveState *cdDriveStatePtr;
CdReadRequest *cdReadRequestPtr;
StreamChannels *streamChannelsPtr;

/* These pointers use GP-relative addressing in this unit. */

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
/* The target reaches these bytes with %gp_rel, so they must be small-data
   objects known to this compilation unit, not mere extern declarations
   (which gcc 2.8.1 addresses with lui/%lo). Tentative definitions put them
   in .sbss and give the $gp-relative form without emitting text bytes. */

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
            REQ->estimatedSector = REQ->lastSector + TICK_SECTORS(*CDS->tick - REQ->lastSectorTick);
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

s32 submitCdIndexEntry(u32 *entry, s32 destinationAddress, s32 ringSize, void (*done)(s32), s32 flags)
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
    REQ->callbackStatus = 0;
    REQ->complete = done;
    kind = (entry[0] >> 27) & 3;
    tick = *CDS->tick;
    switch (kind) {
    case 0:
        REQ->advance = advanceCdRead;
        REQ->poll = 0;
        REQ->readCursor = destinationAddress;
        REQ->remaining = entry[0] & 0x7FFFF;
        REQ->endSector = REQ->startSector + (s32)((entry[0] & 0x7FFFF) - 1) / 512;
        break;
    case 1:
        REQ->advance = advanceCdStream;
        REQ->poll = pollCdStream;
        REQ->readCursor = destinationAddress;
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
        initStreamRing((s32 *)destinationAddress, ringSize, wait);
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
        REQ->readCursor = destinationAddress;
        REQ->filterByte0 = 1;
        REQ->channel = (entry[0] >> 19) & 0x1F;
        REQ->remaining = (entry[0] & 0x7FFFF) << ((entry[0] >> 24) & 7);
        if (flags & 0x2000) {
            wait = 1;
        } else {
            wait = 0;
        }
        REQ->endSector = REQ->startSector + REQ->remaining - 1;
        initStreamRing((s32 *)destinationAddress, ringSize, wait);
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
