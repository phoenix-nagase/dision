#ifndef ACE3_STREAM_HUD_H
#define ACE3_STREAM_HUD_H

#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"
#include "ace3/terrain_draw.h"

void *movieDisplayState;
#define streamDisplay ((StreamDisplay *)movieDisplayState)

MovieInputState *movieInputState;
DisplayControl *displayControl;

#endif
