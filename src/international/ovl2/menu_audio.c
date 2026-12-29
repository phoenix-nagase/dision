#include "common.h"
#include "psyq/libspu.h"

typedef struct {
    short track, f2, f4, f6;
    int f8;
} MenuTrack;

typedef struct {
    int flags;
    SpuDecodedData samples;
    MenuTrack request;
} InternationalMenuAudio;

extern InternationalMenuAudio *menuAudio;
extern int syncStreamQueue(int);
extern void requestStreamReset(void *, void (*)(s32));
extern void enqueueStreamTrackList(void *, int, void (*)(s32));
extern int isDiscResourceAvailable(int);

void initMenuAudio(void)
{
    MenuTrack *request = &menuAudio->request;

    menuAudio->flags = 0;
    request->track = 0;
    request->f2 = 0;
    request->f4 = 0;
    request->f6 = 0;
    request->f8 = 0;
}

void setMenuTrack(int track)
{
    menuAudio->request.track = track;
}

void enableMenuTrack(void)
{
    menuAudio->flags |= 1;
}

void resetMenuTrack(void)
{
    menuAudio->flags &= ~1;
    requestStreamReset(0, 0);
}

void updateMenuTrack(void)
{
    short *track = &menuAudio->request.track;

    if ((menuAudio->flags & 1) && isDiscResourceAvailable(*track) == 1 && !syncStreamQueue(1))
        enqueueStreamTrackList(track, 1, 0);
}

short *readMenuCdChannel(int right)
{
    int side = SpuReadDecodedData(&menuAudio->samples, 5);
    short *l, *r;

    SpuIsTransferCompleted(1);
    if (!side) {
        l = &menuAudio->samples.cd_left[100];
        r = &menuAudio->samples.cd_right[100];
    } else {
        l = menuAudio->samples.cd_left;
        r = menuAudio->samples.cd_right;
    }
    if (right)
        return r;
    return l;
}

short measureMenuCdLevel(void)
{
    int left = 0, right = 0, i;
    short *l = readMenuCdChannel(0);
    short *r = readMenuCdChannel(1);

    for (i = 0; i < 100; i++) {
        left += __builtin_abs(*l++);
        right += __builtin_abs(*r++);
    }
    left /= 100;
    right /= 100;
    return (left + right) / 2;
}
