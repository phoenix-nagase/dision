#ifndef OVL1_MENU_AUDIO_H
#define OVL1_MENU_AUDIO_H

#include "psyq/libspu.h"

typedef struct {
    int fields[6];
    SpuDecodedData samples;
    int tail;
} MenuAudio;

extern MenuAudio *D_800DDA60;

#endif
