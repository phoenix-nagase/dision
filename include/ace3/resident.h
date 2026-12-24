#ifndef ACE3_RESIDENT_H
#define ACE3_RESIDENT_H

#include "types.h"
#include "../structs.h"

/* Entry points in ACE3.BIN also called from the overlay slot. */
int sprintf(char *dst, const char *fmt, ...);
void uploadTimList(void *images, s32 count);
void *allocResidentBytes(s32 bytes);
u32 setResidentArenaCursor(u32 address);
s32 ignoreMenuBundleEntry(int unused);
void applyOrientationDelta(SVECTOR *rot, SVECTOR *delta);

s32 acquireStreamChunk(u_int **data, Unk8002B9EC **header);
int releaseStreamChunk(Unk8002B9EC *header);

void pumpStreamQueue(void);
void clearAssetReadPending(s32 result);
int streamReadListSize(int *ids, int count);
void enqueueStreamReadList(int *ids, int count, int address, void (*done)(s32));

int relocateOffsets(int add, int *arr, int n);
s32 func_8002877C(char *buf, const char *fmt, void *ap);
s32 getStreamReadProgress(u32 *position);
u_long *updateAndDrawInputSprites(u_long *ot, u_long *cursor);
void func_800626E0(void *arg0, Unk1F800000 *arg1);
void func_80062BD4(void *arg0, Unk1F800000 *arg1);
void drawModelParts(DrawParts *entry, Unk1F800000 *work);
void func_80066C80(DrawFar *arg0, Unk1F800000 *arg1);
void func_80066DCC(DrawPlain *arg0, Unk1F800000 *arg1);
void func_80067088(DrawParts *arg0, Unk1F800000 *arg1);
void initCamera(Unk800BCE54_28 *arg0, s32 arg1, s32 arg2, s32 arg3, SVECTOR *arg4);
void enqueueStreamPlayback(int, int, int, int, void (*)(s32));
void uploadTim(void *tim);
#endif
