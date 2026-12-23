#include "common.h"

/* The stream reader and fade code share the frame countdown. */
u32 D_800BCF60;
int D_800BCF64;
union { int value; u16 low; } D_800BCF68;
int D_800BCF6C;
int movieSkipRequested;
unsigned short D_800BCF74;
volatile int D_800BCF78;
