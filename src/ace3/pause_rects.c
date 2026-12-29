#include "common.h"
#include "psyq/libgpu.h"

#ifdef REGION_INTERNATIONAL
RECT pauseFrame[1] = {{64, 88, 192, 63}};
RECT pauseHighlight[1] = {{66, 88, 188, 16}};
#else
RECT pauseFrame[1] = {{84, 88, 152, 63}};
RECT pauseHighlight[1] = {{86, 88, 148, 16}};
#endif
RECT confirmFrame[1] = {{84, 104, 152, 31}};
RECT confirmHighlight[1] = {{86, 104, 148, 16}};
