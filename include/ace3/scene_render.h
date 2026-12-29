#ifndef ACE3_SCENE_RENDER_H
#define ACE3_SCENE_RENDER_H

#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"
#include "psyq/inline_c.h"
#include "psyq/libetc.h"
#include "psyq/libgpu.h"
#include "ace3/packets.h"

/* A byte and a halfword of a packet, signed and not. */
#define PKT_B(p, n) (((u8 *)(p))[n])
#define PKT_H(p, n) (((s16 *)(p))[n])
#define PKT_UH(p, n) (((u16 *)(p))[n])

#endif
