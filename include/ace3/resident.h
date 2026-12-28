#ifndef ACE3_RESIDENT_H
#define ACE3_RESIDENT_H

#include "types.h"
#include "../structs.h"

/* Entry points in ACE3.BIN also called from the overlay slot. */
int sprintf(char *dst, const char *fmt, ...);
void resetPadProfiles(PadProfile *profiles);
void uploadTimList(void *images, s32 count);
void *allocResidentBytes(s32 bytes);
u32 setResidentArenaCursor(u32 address);
s32 ignoreMenuBundleEntry(int unused);
void applyOrientationDelta(SVECTOR *rot, SVECTOR *delta);

s32 acquireStreamChunk(u_int **data, StreamSectorHeader **header);
int releaseStreamChunk(StreamSectorHeader *header);

void pumpStreamQueue(void);
void clearAssetReadPending(s32 result);
int streamReadListSize(int *ids, int count);
void enqueueStreamReadList(int *ids, int count, int address, void (*done)(s32));

int relocateOffsets(int add, int *arr, int n);
s32 formatTextBuffer(char *buf, const char *fmt, void *ap);
s32 getStreamReadProgress(u32 *position);
u_long *updateAndDrawInputSprites(u_long *ot, u_long *cursor);
void drawFarModels(void *arg0, SceneDrawScratch *arg1);
void drawPlainModels(void *arg0, SceneDrawScratch *arg1);
void drawModelParts(DrawParts *entry, SceneDrawScratch *work);
void resolveFarModelFrames(DrawFar *arg0, SceneDrawScratch *arg1);
void resolvePlainModelFrames(DrawPlain *arg0, SceneDrawScratch *arg1);
void blendFilteredPartVertices(DrawParts *arg0, SceneDrawScratch *arg1);
void initCamera(Unk800BCE54_28 *arg0, s32 arg1, s32 arg2, s32 arg3, SVECTOR *arg4);
void enqueueStreamPlayback(int, int, int, int, void (*)(s32));
void uploadTim(void *tim);
#endif
