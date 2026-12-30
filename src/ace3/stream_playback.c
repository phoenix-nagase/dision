#include "ace3/sound_stream.h"

StreamQueue *streamQueuePtr;
InputSpriteCodes inputSpriteCodes;
InputSpriteState *inputSpriteState;
s32 lastInputStreamWord;
u8 inputSpritesEnabled;
u8 inputPortraitCode;
u8 inputStreamBits2To4;
StreamCursor *streamCursorPtr;
CdDriveState *cdDriveStatePtr;
CdReadRequest *cdReadRequestPtr;
StreamChannels *streamChannelsPtr;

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
        src = (s32 *)&e->entrySlotAndCommand;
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

void setStreamMono(s32 mono)
{
    streamQueuePtr->mono = mono;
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

void recordStreamReadResult(int result)
{
    streamQueuePtr->readDone = 1;
    streamQueuePtr->readResult = result;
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

void enqueueStreamTrackList(void *data, int allowChannel0Read, void (*done)(s32))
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
    cmd->f8 = allowChannel0Read;
    cmd->complete = done;
    cmd->stage = 0;
}

void enqueueStreamPlayback(int id, int data, int ringBytes, int flags, void (*callback)(s32))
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
    cmd->f8 = ringBytes;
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

s32 getStreamReadProgress(u32 *cursor)
{
    u32 base = streamQueuePtr->readBase;
    u32 end = streamQueuePtr->readEnd;
    u32 cur = getCdReadCursor();
    u32 pos;
    u32 len;
    s32 ret;

    if (cursor != 0) {
        *cursor = cur;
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
    inputSpriteCodes.secondSpriteCode = 0;
    inputSpriteCodes.firstSpriteCode = 0;
    inputStreamBits2To4 = 0;
    inputPortraitCode = 0;
    inputSpriteState = &inputState;
    for (i = 0; i < 3; i++) {
        inputSpriteState->input.slots.held[i] = 0;
        inputSpriteState->input.slots.previous[i] = 0;
        inputSpriteState->input.slots.frames[i] = 0;
    }
    inputSpriteState->f1E = 0x4A16;
    inputSpriteState->texturePage = 0x3A;
    return 0;
}

int setInputSpriteLayout(int id, int x, int y)
{
    int i;
    InputLayout *entry;

    inputSpriteCodes.f2 = 0;
    inputSpriteCodes.secondSpriteCode = 0;
    inputSpriteCodes.firstSpriteCode = 0;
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
    inputSpriteState->layoutId = id;
    inputSpriteState->layoutX = x;
    inputSpriteState->layoutY = y;
    inputSpriteState->f18 = entry->rows * 4;
    inputSpriteState->f1A = entry->rows * 6;
    inputSpriteState->texturePage = ((entry->source & 0x3FF) >> 6) | 0x30;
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
            if (inputSpriteState->input.slots.frames[i] < inputLayouts[inputSpriteState->layoutId].duration * 30) {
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
    e = &inputLayouts[inputSpriteState->layoutId];
    if (inputSpriteState->layoutId == 0 && gameDisplayState->sceneIndex == 2 && (stageScene->flags & 1)) {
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
            if (inputSpriteState->layoutId == 6 && i == 1) {
                sprite->h = 0x8A;
            }
            inputSpriteState->f1E = 0x4A16;
            sprite->clut = palette + 0x4A16;
            sprite->v0 = v;
            addPrim(ot, sprite);
            out = (u_long *)(sprite + 1);
            setlen(out, 1);
            ((DR_TPAGE *)out)->code[0] =
                (((u16)inputSpriteState->texturePage + page) & 0x9FF) | 0xE1000200;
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
    InputLayout *e = &inputLayouts[inputSpriteState->layoutId];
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
            p->tpage = inputSpriteState->texturePage + page;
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

u_long *updateAndDrawInputSprites(u_long *ot, u_long *prim)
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
    m = inputSpriteState->layoutId;
    if (m < 2 || m == 7 || m == 10 || m == 9) {
        if (gameDisplayState->inputPanelEnabled != 1) {
            return prim;
        }
    }
    if (inputSpritesEnabled != 1) {
        return prim;
    }
    if (inputSpriteState->layoutId == 9) {
        return appendInputVramCopy(ot, prim);
    } else if (inputSpriteState->layoutId != 10) {
        return queueHeldInputSprites(ot, prim);
    } else {
        return queueInputSpriteQuads(ot, prim);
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
    s32 index = inputSpriteState->layoutId;

    setSprt(out);
    e = &inputLayouts[index];
    sprite = (SPRT *)out;
    setSemiTrans(sprite, e->semi);
    sprite->r0 = e->r;
    sprite->g0 = e->g;
    sprite->b0 = e->b;
    if (inputSpriteState->layoutId == 0) {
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
