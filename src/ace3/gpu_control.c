#include "common.h"
#include "gpu_ports.h"

/* The last low byte written through _ctl for each GP1 command. */
unsigned char gpuControlBytes[256];
