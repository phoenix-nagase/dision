#ifndef DISION_BOOT_H
#define DISION_BOOT_H

#include "types.h"

typedef struct { char path[12]; } BootPath;
typedef struct { u8 row[31]; } BootRowOrder;
extern const BootRowOrder bootRowOrder;
extern const BootPath bootExecutablePath;
extern const int bootPhaseFrames[3];
extern u_long bootHeaderSector[512];

#endif
