#include "common.h"

/* The stream reader and fade code share the frame countdown. */
u32 movieFrameAddress;
int movieTransitionState;
union { int value; u16 low; } movieLastFrame;
int movieStreamPrimed;
int movieSkipRequested;
unsigned short movieFramesLeft;
volatile int movieReadComplete;
