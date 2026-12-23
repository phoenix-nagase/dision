#ifndef ACE3_GAME_FRAME_H
#define ACE3_GAME_FRAME_H

#include "psyq/libgpu.h"

typedef struct {
    DRAWENV *draw;
    DISPENV *display;
    u_long ot[3];
    u_long packets[1024];
} GameFrame;

#endif
