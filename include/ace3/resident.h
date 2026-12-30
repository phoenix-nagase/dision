#ifndef ACE3_RESIDENT_H
#define ACE3_RESIDENT_H

#include "types.h"
#include "../structs.h"

/* Entry points in ACE3.BIN also called from the overlay slot. */
/* Return the first byte past the output. Chained stage blocks do not
 * round this address between streams. */
void *decodeUlz(const void *source, void *destination);
int _card_format(int channel);
int lseek(int fd, int offset, int whence);
int rand(void);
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
void drawFarModels(void *arg, SceneDrawScratch *scratch);
void drawPlainModels(void *drawEntries, SceneDrawScratch *scratch);
void drawModelParts(DrawParts *entry, SceneDrawScratch *work);
void resolveFarModelFrames(DrawFar *entry, SceneDrawScratch *scratch);
void resolvePlainModelFrames(DrawPlain *entry, SceneDrawScratch *scratch);
void blendFilteredPartVertices(DrawParts *part, SceneDrawScratch *work);
void initCamera(StageCamera *camera, s32 projectionScale, s32 depthCueNear, s32 depthCueFar, SVECTOR *boom);
void enqueueStreamPlayback(int, int, int, int, void (*)(s32));
void uploadTim(void *tim);
#endif
