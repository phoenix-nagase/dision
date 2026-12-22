#include "common.h"

/* VRAM copy tag, command, source, destination and extent. */
u32 gpuMovePacket[5] = {0x04FFFFFF, 0x80000000, 0, 0, 0};

/* Both ordering-table clears link these four-word GPU packets at the end. */
u_long gpuOrderEnd[5] = {0x04FFFFFF, 0, 0, 0, 0};
u_long gpuOrderLink[5] = {0, 0x80000000, 0, 0, 0x00010002};
