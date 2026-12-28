#ifndef ACE3_VIEWPORT_H
#define ACE3_VIEWPORT_H

#include "region.h"

#ifdef REGION_EUR
enum { RENDER_CENTER_Y = 128 };
#else
enum { RENDER_CENTER_Y = 120 };
#endif

/* GPU packets store Y or height in the upper halfword. */
enum { RENDER_HEIGHT = 2 * RENDER_CENTER_Y };
#define RENDER_ORIGIN_XY (((0u - RENDER_CENTER_Y) << 16) | 0xFF60u)
#define RENDER_SIZE_WH ((RENDER_HEIGHT << 16) | 320)

#endif
