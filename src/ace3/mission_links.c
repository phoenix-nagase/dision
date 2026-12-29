#include "ace3/mission_objects.h"

s32 *missionObjectLinkFlags;
ObjectLinkDef *objectLinkDefs;
u8 *terrainTileChangeStarts;
TerrainTileChange *terrainTileChanges;
u8 objectLinkCount;
u8 secondaryObjectCount;
u8 primaryObjectCount;
PrimaryObjectDef *primaryObjectDefs;
PrimaryFlightProfile *primaryFlightProfiles;
PrimaryBehaviorProfile *primaryBehaviorProfiles;
PrimaryLauncherProfile *primaryLauncherProfiles;
PrimaryGunProfile *primaryGunProfiles;
MissionObjectStep *missionObjectSteps;
SecondaryObjectDef *secondaryObjectDefs;
ObjectKindProfile *objectKindProfiles;
SecondaryAttackProfile *secondaryAttackProfiles;
SecondaryMotionProfile *secondaryMotionProfiles;
SecondaryFrameSequence *secondaryFrameSequences;
SecondaryObjectBinding *secondaryObjectBindings;

typedef struct { u8 phase; u8 glyphIndex; s16 phaseTick; s16 x; s16 y; } Unk800BCFEC_8;
/* The primitives of one frame: 0x800BCFEC has one for each draw buffer. */
typedef struct {
    SPRT sprites[0x20];
    POLY_FT4 quads[0x20];
    DR_TPAGE drawTPage;
} MessagePacketBuffer;
typedef struct {
    MessagePacketBuffer *packetBuffers[2];
    Unk800BCFEC_8 glyphs[0x20];
    s32 quadCount;
    s32 spriteCount;
    s32 glyphCount;
    s32 holdTicks;
    s32 clutOffset;
    s32 messageId;
} DisplayMessageState;

static MessagePacketBuffer *messagePacketBuffer;
static DisplayMessageState *displayMessageState;

void markActiveMissionLinks(void)
{
    ObjectLinkDef *p;
    s32 i;

    for (i = 0; i < objectLinkCount; i++) {
        if (missionObjectLinkFlags[i] & 1) {
            p = &objectLinkDefs[i];
            objectSlotFlags[p->sourceSlot] |= 0x200000;
            objectSlotFlags[p->destinationSlot] |= 0x400000;
        }
    }
}

void applyMissionObjectLinks(void)
{
    Unk800BCE4C *src;
    Unk800BCE4C *dst;
    s32 i;
    s32 angle, heading, pitch, cosPitch;
    s32 x, z, productX, productZ;
    s32 target;
    extern PlayerFlightState *playerFlightState;

    for (i = 0; i < objectLinkCount; i++) {
        if (!(missionObjectLinkFlags[i] & 1)) {
            continue;
        }
        src = sceneObjectSlots[objectLinkDefs[i].sourceSlot];
        dst = sceneObjectSlots[objectLinkDefs[i].destinationSlot];
        if (objectLinkDefs[i].linkType == 3) {
            if (objectLinkDefs[i].sourceSlot == 0) {
                dst->modelIndex = 0;
                dst->modelFlags |= 1;
            }
            dst->position.vx = src->position.vx;
            dst->position.vy = -0x42000 - (u32)src->position.vy;
            dst->position.vz = src->position.vz;
            dst->rotation.vx = -src->rotation.vx;
            dst->rotation.vy = src->rotation.vy;
            dst->rotation.vz = 0x2000 - src->rotation.vz;
            if (~src->flags & 0x10000) {
                dst->flags &= ~0x10000;
            }
        } else if (objectLinkDefs[i].linkType == 4) {
            transformLocalPoint((ObjectPose *)&src->position, &objectLinkDefs[i].offset,
                                &dst->position);
            dst->rotation.vx = src->rotation.vx;
            dst->rotation.vy = src->rotation.vy;
            dst->rotation.vz = src->rotation.vz + 0x1FFF;
            dst->velocity = src->velocity;
            dst->motionAndHitFlags &= 0x7FFFFFFF;
        } else if (objectLinkDefs[i].linkType == 5) {
            angle = (dst->rotation.vy - src->rotation.vy) & 0x3FFF;
            if (angle > 0x1C00 && angle < 0x2400) {
                missionObjectLinkFlags[i] ^= 0x10;
            }
            /* Use the new side immediately, before copying the source yaw. */
            angle = (src->rotation.vy + 0x1000) & 0x3FFF;
            if (missionObjectLinkFlags[i] & 0x10) {
                angle = (angle + 0x2000) & 0x3FFF;
            }

            heading = angle & 0x3FFF;
            x = angleSinTable[heading];
            angle = src->rotation.vx;
            pitch = angle & 0x3FFF;
            cosPitch = angleSinTable[pitch + 0x1000];
            z = angleSinTable[heading + 0x1000];
            productX = x * cosPitch;
            productZ = z * cosPitch;
            x = productX >> 9;
            z = productZ >> 9;
            dst->position.vx = (u32)src->position.vx + x;
            dst->position.vy = (u32)src->position.vy + angleSinTable[pitch] * 32;
            dst->position.vz = (u32)src->position.vz + z;
            dst->rotation = src->rotation;
            if (src->modelFlags & 8) {
                dst->modelFlags |= 8;
            } else {
                dst->modelFlags &= ~8;
            }

            if (playerFlightState->flightEventFlags & 0x4000) {
                /* The lock gates the shot target. The selection supplies the slot. */
                target = -1;
                if (sharedHudState.lockedTargetSlot != 0xFF) {
                    target = sceneObjectSlots[sharedHudState.targetSlot]->flags;
                }
                spawnPresetMissile(src->flags, &dst->position, &src->velocity, target, 0x102);
            }
        } else if (objectLinkDefs[i].linkType == 6) {
            transformLocalPoint((ObjectPose *)&src->position, &objectLinkDefs[i].offset,
                                &dst->position);
            dst->rotation = src->rotation;
            dst->rotation.vz = (stageScene->sceneTicks & 0x3F) << 8;
        } else {
            transformLocalPoint((ObjectPose *)&src->position, &objectLinkDefs[i].offset,
                                &dst->position);
            dst->rotation = src->rotation;
        }
    }
}

void enableMissionObjectLink(s32 arg0)
{
    ObjectLinkDef *p;
    s32 *t = objectSlotFlags;
    /* FAKE(expr): both addresses are summed as integers, index first; as
       pointer arithmetic the sums come out base first. */
    s32 *q = (s32 *)(arg0 * 4 + (s32)missionObjectLinkFlags);

    *q |= 1;
    p = (ObjectLinkDef *)(arg0 * 0x14 + (s32)objectLinkDefs);
    t[p->sourceSlot] |= 0x200000;
    t[p->destinationSlot] |= 0x400000;
}

void disableMissionObjectLink(s32 arg0)
{
    /* FAKE(expr): both addresses are summed as integers, index first, as
       in enableMissionObjectLink. */
    s32 *q = (s32 *)(arg0 * 4 + (s32)missionObjectLinkFlags);

    if (*q & 1) {
        ObjectLinkDef *p;
        s32 *t = objectSlotFlags;

        *q &= ~1;
        p = (ObjectLinkDef *)(arg0 * 0x14 + (s32)objectLinkDefs);
        t[p->sourceSlot] &= ~0x200000;
        t[p->destinationSlot] &= ~0x400000;
    }
}

void propagateLinkedObjectDestruction(void)
{
    Unk800BCE4C *ea;
    Unk800BCE4C *eb;
    s32 i;
    s32 a;
    s32 b;

    for (i = 0; i < objectLinkCount; i++) {
        if (missionObjectLinkFlags[i] & 1) {
            a = objectLinkDefs[i].sourceSlot;
            b = objectLinkDefs[i].destinationSlot;
            ea = sceneObjectSlots[a];
            eb = sceneObjectSlots[b];
            if (ea->hitPoints <= 0 && eb->hitPoints > 0) {
                if ((~objectSlotFlags[b] & 1) && (eb->flags & 0x10000)) {
                    if (b < 0x20) {
                        startObjectRemovalCountdown(b);
                    } else {
                        activateSecondaryObject(b - 0x20);
                    }
                }
                eb->hitPoints = 0;
                if (objectLinkDefs[i].linkType == 5) {
                    disableMissionObjectLink(i);
                }
            }
            if ((stageScene->sceneState & 0xE) && b < 0x20) {
                if ((objectSlotFlags[a] & 4) && (~objectSlotFlags[b] & 4)) {
                    startObjectRemovalCountdown(b);
                }
                if ((~ea->flags & 0x4000) && (eb->flags & 0x4000)) {
                    eb->flags &= ~0x4000;
                }
            }
        }
    }
}

void copyLinkedTargetRanges(void)
{
    Unk800BCE4C *ea;
    Unk800BCE4C *eb;
    ObjectSlotState *dst;
    s32 i;
    s32 a;
    s32 b;

    for (i = 0; i < objectLinkCount; i++) {
        if (missionObjectLinkFlags[i] & 1) {
            b = objectLinkDefs[i].destinationSlot;
            a = objectLinkDefs[i].sourceSlot;
            dst = objectSlotState[b];
            if (a == 0) {
                dst->playerDistance = 1;
            } else {
                *dst = *objectSlotState[a];
            }
            ea = sceneObjectSlots[a];
            if (!(~ea->flags & 0x4000)) {
                eb = sceneObjectSlots[b];
                if (!(~eb->flags & 0x4000) && (ea->flags & 0x2000)) {
                    eb->flags |= 0x2000;
                }
            }
        }
    }
}

void initDisplayMessageBuffers(void)
{
    s32 i;
    s32 j;

    displayMessageState = (DisplayMessageState *)allocResidentBytes(sizeof(DisplayMessageState));
    for (i = 0; i < 2; i++) {
        messagePacketBuffer = (MessagePacketBuffer *)allocResidentBytes(sizeof(MessagePacketBuffer));
        displayMessageState->packetBuffers[i] = messagePacketBuffer;
        for (j = 0; j < 0x20; j++) {
            setPolyFT4(&messagePacketBuffer->quads[j]);
        }
        for (j = 0; j < 0x20; j++) {
            setSprt(&messagePacketBuffer->sprites[j]);
        }
        setlen(&messagePacketBuffer->drawTPage, 1);
        messagePacketBuffer->drawTPage.code[0] = 0xE1000656;
    }
    for (j = 0; j < 0x20; j++) {
        displayMessageState->glyphs[j].phase = 0;
    }
    displayMessageState->spriteCount = 0;
    displayMessageState->quadCount = 0;
    displayMessageState->glyphCount = 0;
    displayMessageState->holdTicks = 0;
    displayMessageState->clutOffset = 0;
    displayMessageState->messageId = 0xFF;
}

void beginDisplayMessageFrame(void)
{
    displayMessageState->spriteCount = 0;
    displayMessageState->quadCount = 0;
    messagePacketBuffer = displayMessageState->packetBuffers[gameDisplayState->displayBufferIndex];
}

s32 getDisplayMessageId(void)
{
    return displayMessageState->messageId;
}

void submitDisplayMessagePrimitives(void)
{
    u_long *ot = stageScene->activeOrderingTable;
    s32 i;

    for (i = 0; i < displayMessageState->quadCount; i++) {
        addPrim(ot, &messagePacketBuffer->quads[i]);
    }
    for (i = 0; i < displayMessageState->spriteCount; i++) {
        addPrim(ot, &messagePacketBuffer->sprites[i]);
    }
    addPrim(ot, &messagePacketBuffer->drawTPage);
}

void updateAndDrawDisplayMessage(void)
{
    if (!(stageScene->sceneState & 0x2C0E)) {
        if (displayMessageState->messageId != 0xFF) {
            clearDisplayMessage();
        }
    } else {
        beginDisplayMessageFrame();
        buildAndStepMessageGlyphs();
        if (~gameDisplayState->flags & 0x20000000) {
            submitDisplayMessagePrimitives();
        }
    }
}

void buildAndStepMessageGlyphs(void)
{
    Unk800BCFEC_8 *e;
    u8 *g;
    SPRT *sprt;
    POLY_FT4 *poly;
    s32 i;
    s32 active = 0;
    u16 clut = displayMessageState->clutOffset + 0x7F58;
    s32 w, h;

    for (i = 0; i < displayMessageState->glyphCount; i++) {
        e = &displayMessageState->glyphs[i];
        g = messageGlyphRects[e->glyphIndex];
        if (e->phase == 0) {
            continue;
        }
        if (e->phase == 1) {
            sprt = &messagePacketBuffer->sprites[displayMessageState->spriteCount];
            sprt->r0 = 0x80;
            sprt->g0 = 0x80;
            sprt->b0 = 0x80;
            setSemiTrans(sprt, 1);
            sprt->x0 = e->x;
            sprt->y0 = e->y;
            sprt->u0 = g[0];
            sprt->v0 = g[1];
            sprt->clut = clut;
            sprt->w = g[2];
            sprt->h = g[3];
            displayMessageState->spriteCount++;
            if (~gameDisplayState->flags & 0x20000000) {
                e->phaseTick++;
            }
            if (e->phaseTick >= displayMessageState->holdTicks) {
                e->phase = 3;
                e->phaseTick = 0;
            }
        } else if (e->phase == 2) {
            s32 x = e->x;
            s32 y = e->y;
            s32 pw = g[2];
            s32 ph = g[3];
            s32 c;

            poly = &messagePacketBuffer->quads[displayMessageState->quadCount];
            setXYWH(poly, x, y, pw, ph);
            setSemiTrans(poly, 1);
            setUVWH(poly, g[0], g[1], g[2], g[3]);
            poly->clut = clut;
            poly->tpage = 0x56;
            c = e->phaseTick << 5;
            poly->r0 = c;
            poly->g0 = c;
            poly->b0 = c;
            displayMessageState->quadCount++;
            if (~gameDisplayState->flags & 0x20000000) {
                e->phaseTick++;
            }
            if (e->phaseTick >= 8) {
                e->phase = 1;
                e->phaseTick = 0;
            }
        } else if (e->phase == 3) {
            s32 x, y;
            w = g[2] >> e->phaseTick;
            h = g[3] >> e->phaseTick;
            x = e->x + ((g[2] - w) >> 1);
            y = e->y + ((g[3] - h) >> 1);
            poly = &messagePacketBuffer->quads[displayMessageState->quadCount];
            poly->r0 = 0x80;
            poly->g0 = 0x80;
            poly->b0 = 0x80;
            setXYWH(poly, x, y, w, h);
            setSemiTrans(poly, 1);
            setUVWH(poly, g[0], g[1], g[2], g[3]);
            poly->clut = clut;
            poly->tpage = 0x56;
            displayMessageState->quadCount++;
            if (~gameDisplayState->flags & 0x20000000) {
                e->phaseTick++;
            }
            if (w == 0 && h == 0) {
                e->phase = 0;
                e->phaseTick = 0;
            }
        }
        if (e->phase != 0) {
            active++;
        }
    }
    if (active == 0) {
        displayMessageState->glyphCount = 0;
        displayMessageState->messageId = 0xFF;
    }
}

void clearDisplayMessage(void)
{
    displayMessageState->glyphCount = 0;
    displayMessageState->messageId = 0xFF;
}

#ifdef REGION_EUR
typedef struct {
    u8 x, y;
    s16 offset;
} LocalizedLine;

typedef struct {
    s32 lineCount;
    LocalizedLine lines[2];
} LocalizedMessage;

typedef struct {
    u8 flags, holdTicks, clutOffset, pad;
} MessageTiming;

extern MessageLine localizedMessageLines[2];

#endif

void selectDisplayMessage(s32 id)
{
    s32 i;
#ifdef REGION_EUR
    u8 *base;
    MessageTiming *timing;
    LocalizedMessage *messages, *r;
    u8 *text;
#else
    DisplayMessage *r;
#endif

    if (id == 0xFF)
        return;
    if (displayMessageState->messageId == id)
        return;
#ifdef REGION_EUR
    displayMessageState->messageId = id;
    base = (u8 *)missionBlock + missionBlock->displayMessagesOffset;
    timing = (MessageTiming *)(base + *(s32 *)base);
    messages = (LocalizedMessage *)(base + ((s32 *)base)[gameDisplayState->languageId + 1]);
    displayMessageState->holdTicks = timing[id].holdTicks;
    displayMessageState->clutOffset = timing[id].clutOffset;
    displayMessageState->glyphCount = 0;
    text = (u8 *)(messages + 55);
    if (id == 6 || id == 7)
        playGameSample(id == 7 ? 0x67 : 0x66);
    /* GCC 2.8.1 places the scaled index first in the PSX address add. */
    r = (LocalizedMessage *)(id * 12 + (s32)messages);
    localizedMessageLines[0].x = r->lines[0].x;
    localizedMessageLines[0].y = r->lines[0].y;
    localizedMessageLines[0].text = text + r->lines[0].offset;
    appendMessageLine(&localizedMessageLines[0]);
    if (r->lineCount == 2) {
        localizedMessageLines[1].x = r->lines[1].x;
        localizedMessageLines[1].y = r->lines[1].y;
        localizedMessageLines[1].text = text + r->lines[1].offset;
        appendMessageLine(&localizedMessageLines[1]);
    }
#else
    r = &displayMessages[id];
    displayMessageState->messageId = id;
    displayMessageState->holdTicks = r->holdTicks;
    displayMessageState->clutOffset = r->clutOffset;
    displayMessageState->glyphCount = 0;
    if (r->flags & 1) {
        scheduleGameSample((u8)r->selector, 0x1E);
    } else if (r->flags & 2) {
        requestStreamFadeOut(0);
        enqueueStreamTrackList(&messageStreamCommands[r->selector], 0, 0);
    }
    for (i = 0; i < r->lineCount; i++) {
        appendMessageLine(&r->lines[i]);
    }
#endif
    for (i = displayMessageState->glyphCount; i < 0x20; i++) {
        displayMessageState->glyphs[i].phase = 0;
    }
    for (i = 0; i < displayMessageState->glyphCount; i++) {
        displayMessageState->glyphs[i].phase = 2;
    }
}

void appendMessageLine(MessageLine *line)
{
    Unk800BCFEC_8 *q;
    s32 x = line->x;
    s32 y = line->y;
    s32 i = 0;
    s32 g;
#ifdef REGION_INTERNATIONAL
    enum { SPACE = 0x80 };
#else
    enum { SPACE = 0x50 };
    s32 n;
#endif

    while (1) {
        if (line->text[i] == 0) {
            break;
        }
        g = messageGlyphIndex(line->text[i++]);
        if (g == SPACE) {
            x += 10;
            continue;
        }
        if (g == -1) {
            break;
        }
#ifdef REGION_INTERNATIONAL
        /* A composite code emits the accent first, centered over the base glyph. */
        if (g & 0xFF00) {
            int accent;

            q = &displayMessageState->glyphs[displayMessageState->glyphCount++];
            accent = g >> 8;
            q->glyphIndex = accent;
            g &= 255;
            q->phase = 0;
            q->phaseTick = 0;
            q->x = x + ((messageGlyphRects[g][2] - messageGlyphRects[(u8)accent][2]) >> 1);
            q->y = y - messageGlyphRects[(u8)accent][3] + 4;
        }
        q = &displayMessageState->glyphs[displayMessageState->glyphCount++];
#else
        n = displayMessageState->glyphCount;
        displayMessageState->glyphCount = n + 1;
        q = &displayMessageState->glyphs[n];
#endif
        q->phase = 0;
        q->glyphIndex = g;
        q->phaseTick = 0;
        q->x = x;
        q->y = y;
        x = messageGlyphRects[g][2] + x - 1;
    }
}

s32 messageGlyphIndex(u8 c)
{
    if ((u8)(c - 'A') < 26) {
        return c - 'A';
    }
#ifdef REGION_INTERNATIONAL
    if (c == '.')
        return 0x1A;
    if (c == '!')
        return 0x1B;
    if (c == '?')
        return 0x1C;
    if (c == '\'')
        return 0x1D;
    if (c == ' ')
        return 0x80;
    if (c == '-')
        return 0x1E;
    /* High byte selects an accent, low byte the base letter. */
    if (c == 0xC0)
        return 0x1F00;
    if (c == 0xC1)
        return 0x2000;
    if (c == 0xC2)
        return 0x2100;
    if (c == 0xC4)
        return 0x2200;
    if (c == 0xC8)
        return 0x1F04;
    if (c == 0xC9)
        return 0x2004;
    if (c == 0xCA)
        return 0x2104;
    if (c == 0xD3)
        return 0x200E;
    if (c == 0xD6)
        return 0x220E;
    if (c == 0xDC)
        return 0x2214;
#else
    if ((u8)(c - '0') < 10) {
        return c - 0x13;
    }
    if (c == '.') {
        return 0x1A;
    }
    if (c == '!') {
        return 0x1B;
    }
    if (c == '?') {
        return 0x1C;
    }
    if (c == ' ') {
        return 0x50;
    }
#endif
    return -1;
}

typedef struct {
    s32 groupCount, linkCount, primaryCount, secondaryCount;
    /* Remaining offsets are in words from the start of this section. */
    s32 groups, links, primaryDefsOffset, kindProfilesOffset, missionStepsOffset, primaryBehaviorOffset, primaryLauncherOffset, primaryGunOffset, secondaryDefsOffset, secondaryAttackOffset, secondaryMotionOffset, secondarySequencesOffset;
    s32 stepTable, pathTable;
} ObjectSectionHeader;

void initPrimaryObjectBindings(void);
void initSecondaryObjectBindings(void);

void initMissionObjects(void)
{
    MissionBlock *base = missionBlock;
    s32 *p = (s32 *)((u8 *)base + base->objectOffset);
    ObjectSectionHeader *hdr = (ObjectSectionHeader *)p;
    s32 *q;
    Unk80050FA8 *steps;
    s32 i;

    objectGroupCount = hdr->groupCount;
    objectLinkCount = hdr->linkCount;
    primaryObjectCount = hdr->primaryCount;
    secondaryObjectCount = hdr->secondaryCount;
    objectGroupDefs = (ObjectGroupDef *)(p + hdr->groups);
    objectLinkDefs = (ObjectLinkDef *)(p + hdr->links);
    primaryObjectDefs = (PrimaryObjectDef *)(p + hdr->primaryDefsOffset);
    objectKindProfiles = (ObjectKindProfile *)(p + hdr->kindProfilesOffset);
    missionObjectSteps = (MissionObjectStep *)(p + hdr->missionStepsOffset);
    primaryBehaviorProfiles = (PrimaryBehaviorProfile *)(p + hdr->primaryBehaviorOffset);
    primaryLauncherProfiles = (PrimaryLauncherProfile *)(p + hdr->primaryLauncherOffset);
    primaryGunProfiles = (PrimaryGunProfile *)(p + hdr->primaryGunOffset);
    secondaryObjectDefs = (SecondaryObjectDef *)(p + hdr->secondaryDefsOffset);
    secondaryAttackProfiles = (SecondaryAttackProfile *)(p + hdr->secondaryAttackOffset);
    secondaryMotionProfiles = (SecondaryMotionProfile *)(p + hdr->secondaryMotionOffset);
    secondaryFrameSequences = (SecondaryFrameSequence *)(p + hdr->secondarySequencesOffset);

    q = p + hdr->stepTable;
    steps = (Unk80050FA8 *)(q + 0x10);
    for (i = 0; i < 0x10; i++) {
        if (q[i] != -1) {
            objectSteps[i] = &steps[q[i]];
        } else {
            objectSteps[i] = 0;
        }
    }

    p += hdr->pathTable;
    for (i = 0; i < 4; i++) {
        if (p[i] != -1) {
            objectPaths[i] = (Unk800C6E90 *)((u8 *)p + p[i]);
        } else {
            objectPaths[i] = 0;
        }
    }

    objectGroupStates = (GroupState *)allocResidentBytes(objectGroupCount * sizeof(GroupState));
    for (i = 0; i < objectGroupCount; i++) {
        objectGroupStates[i].flags = 1;
        objectGroupStates[i].memberCount = objectGroupDefs[i].memberCount;
        objectGroupStates[i].leaderSlot = objectGroupDefs[i].memberSlots[0];
        objectGroupStates[i].breakawayMode = 0;
        objectGroupStates[i].modeTicks = 0;
    }

    missionObjectLinkFlags = (s32 *)allocResidentBytes(objectLinkCount * sizeof(s32));
    for (i = 0; i < objectLinkCount; i++) {
        if (objectLinkDefs[i].linkType == 4) {
            missionObjectLinkFlags[i] = 0;
        } else {
            missionObjectLinkFlags[i] |= 1;
        }
    }

    primaryFlightProfiles = (PrimaryFlightProfile *)((u8 *)base + base->primaryFlightProfilesOffset);
    initPrimaryObjectBindings();
    initSecondaryObjectBindings();
    for (i = 0; i < 0x40; i++) {
        targetMarkerSlots[i] = 0;
        objectSlotState[i] = 0;
    }

    terrainTileChangeStarts = stageScene->objectIndices;
    terrainTileChanges = (TerrainTileChange *)(stageScene->objectIndices + 0x20);
    initMissionTerrainTiles();
}

void initPrimaryObjectBindings(void)
{
    s32 i;

    primaryObjectBindings = (PrimaryObjectBinding *)allocResidentBytes(primaryObjectCount * sizeof(PrimaryObjectBinding));
    objectControllers = (ObjectController *)allocResidentBytes(0x20 * sizeof(ObjectController));
    for (i = 0; i < primaryObjectCount; i++) {
        primaryObjectBindings[i].sceneObject = sceneObjectSlots[i];
        primaryObjectBindings[i].controller = &objectControllers[i];
        primaryObjectBindings[i].definition = &primaryObjectDefs[i];
        primaryObjectBindings[i].kindParams = &objectKindProfiles[primaryObjectDefs[i].kindProfileIndex];
        primaryObjectBindings[i].flightParams = &primaryFlightProfiles[primaryObjectDefs[i].flightProfileIndex];
        primaryObjectBindings[i].behaviorParams = &primaryBehaviorProfiles[primaryObjectDefs[i].behaviorProfileIndex];
        if (primaryObjectDefs[i].launcherProfileIndex == 0xFF) {
            primaryObjectBindings[i].launcherParams = 0;
        } else {
            primaryObjectBindings[i].launcherParams = &primaryLauncherProfiles[primaryObjectDefs[i].launcherProfileIndex];
        }
        if (primaryObjectDefs[i].gunProfileIndex == 0xFF) {
            primaryObjectBindings[i].gunParams = 0;
        } else {
            primaryObjectBindings[i].gunParams = &primaryGunProfiles[primaryObjectDefs[i].gunProfileIndex];
        }
        primaryObjectBindings[i].stepIndex = 0;
        /* Two words copied into bytes: the stores are through a cast, which
           is why every global is loaded again after them. */
        *(s32 *)&primaryObjectBindings[i].stepIds[0] = primaryObjectDefs[i].stepIds0To3;
        *(s32 *)&primaryObjectBindings[i].stepIds[4] = primaryObjectDefs[i].stepIds4To7;
        primaryObjectBindings[i].positiveArgOnScreenScript = 0;
        primaryObjectBindings[i].onScreenScript = 0;
        primaryObjectBindings[i].destructionScript = 0;
        primaryObjectBindings[i].activeStep = &missionObjectSteps[primaryObjectBindings[i].stepIds[0]];
    }
}

void initSecondaryObjectBindings(void)
{
    s32 i;

    secondaryObjectBindings = (SecondaryObjectBinding *)allocResidentBytes(secondaryObjectCount * sizeof(SecondaryObjectBinding));
    for (i = 0; i < secondaryObjectCount; i++) {
        secondaryObjectBindings[i].sceneObject = extendedSceneObjects[i];
        secondaryObjectBindings[i].definition = &secondaryObjectDefs[i];
        secondaryObjectBindings[i].kindParams = &objectKindProfiles[secondaryObjectDefs[i].kindProfileIndex];
        if (secondaryObjectDefs[i].attackProfileIndex == 0xFF) {
            secondaryObjectBindings[i].attackParams = 0;
        } else {
            secondaryObjectBindings[i].attackParams = &secondaryAttackProfiles[secondaryObjectDefs[i].attackProfileIndex];
        }
        secondaryObjectBindings[i].movementParams = &secondaryMotionProfiles[secondaryObjectDefs[i].motionProfileIndex];
        if (secondaryObjectDefs[i].frameSequenceIndex == 0xFF) {
            secondaryObjectBindings[i].sequenceParams = 0;
        } else {
            secondaryObjectBindings[i].sequenceParams = &secondaryFrameSequences[secondaryObjectDefs[i].frameSequenceIndex];
        }
        secondaryObjectBindings[i].positiveArgOnScreenScript = 0;
        secondaryObjectBindings[i].onScreenScript = 0;
        secondaryObjectBindings[i].destructionScript = 0;
    }
}

void resetPlayerFlightFromMissionPose(s32 unused)
{
    PrimaryObjectDef *p = primaryObjectBindings->definition;
    ObjectPose v;

    v.position = p->position;
    v.rotation = p->rotation;
    resetPlayerFlightAtPose(&v);
}

s32 resetObjectSlotState(s32 arg0)
{
    ObjectSlotState *p = objectSlotState[arg0];

    p->trackingFlags = 0;
    p->playerDistance = 0x100000;
    p->playerLocalZ = 0;
    p->playerLocalY = 0;
    p->playerLocalX = 0;
    p->angleFromForward = 0;
    p->tracking04Ticks = 0;
    p->tracking08Ticks = 0;
    p->tracking40Ticks = 0;
    p->projectionFlags = 0;
    p->onScreenTicks = 0;
    return 0;
}

void initPrimaryObjectSlots(void)
{
    /* Members the shared structs leave as padding: the first three bytes of a
       primaryObjectDefs record and the two words before f14 of a objectControllers record. */
    typedef struct { u8 targetGroup; u8 objectTypeId; u8 modelIndex; u8 f3; VECTOR position; SVECTOR rotation; } Unk800BCF00_x;
    typedef struct { s32 f0; s16 f4; s16 f6; s16 f8; s32 fC; s32 f10; s32 f14; } Unk800BCEC0_x;
    Unk800BCE4C *obj;
    Unk800BCF00_x *rec;
    ObjectKindProfile *kind;
    MissionObjectStep *init;
    ObjectController *c;
    s32 i;

    for (i = 2; i < 0x20; i++) {
        obj = sceneObjectSlots[i];
        obj->flags = i;
        objectSlotFlags[i] = 0;
    }
    for (i = 2; i < primaryObjectCount; i++) {
        obj = sceneObjectSlots[i];
        rec = (Unk800BCF00_x *)primaryObjectBindings[i].definition;
        kind = primaryObjectBindings[i].kindParams;
        init = primaryObjectBindings[i].activeStep;
        obj->flags |= 0x4000;
        targetMarkerSlots[i] = (TargetMarkerSlot *)allocResidentBytes(sizeof(TargetMarkerSlot));
        objectSlotState[i] = (ObjectSlotState *)allocResidentBytes(sizeof(ObjectSlotState));
        resetObjectSlotState(i);
        if (rec->targetGroup == 0) {
            obj->flags |= 0x40;
        } else if (rec->targetGroup == 1) {
            obj->flags |= 0x80;
        } else if (rec->targetGroup == 2) {
            obj->flags |= 0x100;
        }
        obj->modelIndex = rec->modelIndex;
        obj->hitPoints = kind->initialHitPoints;
        obj->objectTypeId = rec->objectTypeId;
        obj->position = rec->position;
        obj->rotation = rec->rotation;
        objectSlotState[i]->playerDistance = worldDistance(&obj->position, &sceneObjectSlots[0]->position);
        obj->localVelocity.vx = 0;
        obj->localVelocity.vy = 0;
        obj->localVelocity.vz = primaryObjectBindings[i].flightParams->cruiseSpeed;
        obj->orientationDelta.vx = 0;
        obj->orientationDelta.vy = 0;
        obj->orientationDelta.vz = 0;
        obj->velocity.vx = 0;
        obj->velocity.vy = 0;
        obj->velocity.vz = 0;
        obj->motionAndHitFlags = 0x80200000;
        c = &objectControllers[i];
        c->flags = 0;
        c->taskId = init->task;
        c->taskPhase = 0;
        c->f1E = 0;
        c->taskCounter = 0;
        c->stepTargetSlot = init->targetSlot;
        c->stepTargetPoint = init->targetPoint;
        c->outerHalfWidth = init->outerHalfWidth;
        c->innerHalfWidth = init->innerHalfWidth;
        c->currentActionId = 0xFF;
        c->requestedActionId = 0xFF;
        c->actionPhase = 0;
        c->actionCounter = 0;
        c->currentSteeringId = 0xFF;
        c->requestedSteeringId = 0xFF;
        c->steeringPhase = 0;
        c->actionTargetSlot = 0xFF;
        c->pursuitTargetSlot = 0xFF;
        c->speedMode = 0;
        c->steeringTicks = 0;
        c->closeTargetCounter = 0;
        c->pitchRate = 0;
        c->yawRate = 0;
        c->rollRate = 0;
        ((Unk800BCEC0_x *)c)->fC = 0;
        ((Unk800BCEC0_x *)c)->f10 = 0;
        c->forwardAcceleration = 0;
        c->pendingTurn.vx = 0;
        c->pendingTurn.vy = 0;
        c->pendingTurn.vz = 0;
    }
}

void applyPrimaryObjectEvents(void)
{
    PrimaryObjectDef *q;
    Unk800BCE4C *e;
    s32 i;
    u8 b = objectEventMasks[stageScene->sceneArgument];

    for (i = 2; i < 0x20; i++) {
        e = sceneObjectSlots[i];
        if (!(~e->flags & 0x4000) && e->hitPoints > 0) {
            q = primaryObjectBindings[i].definition;
            if (q->modelEnableEvent == b || q->modelEnableEvent == (b & 0xF0)) {
                enablePrimaryObjectModel(i);
            }
            if (q->activationEvent == b || q->activationEvent == (b & 0xF0)) {
                activatePrimaryObject(i);
            }
        }
    }
}
