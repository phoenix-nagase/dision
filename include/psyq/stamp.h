#ifndef DISION_PSYQ_STAMP_H
#define DISION_PSYQ_STAMP_H

#include "types.h"

/* The library number is stable across releases. Keep the three
 * intermediate bytes opaque, including the two different boot marks. */
typedef struct {
    u8 magic[2];
    u8 library;
    u8 mark[3];
    u8 release;
    u8 variant;
} PsyqStamp;

#endif
