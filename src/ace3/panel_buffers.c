#include "common.h"

/* Two display buffer pairs and the 30-frame counter. */
int *targetPacketLists;
int targetPacketBase;
u8 panelSelectionTicks;
int *panelPacketLists;
int panelPacketBase;
