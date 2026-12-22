#include "common.h"
#include "sdk_internal.h"

/* Driver callbacks followed by the active port array and polling state. */
PadPort *(*D_80194EBC)(int) = 0;
int (*D_80194EC0)(PadPort *) = 0;
int (*D_80194EC4)(PadPort *) = 0;
void (*D_80194EC8)(PadPort *) = 0;
void (*D_80194ECC)(PadPort *) = 0;
void (*D_80194ED0)(void) = 0;
void (*D_80194ED4)(void) = 0;
void (*D_80194ED8)(void) = 0;
PadPort *D_80194EDC = 0;
int D_80194EE0 = 0;
int D_80194EE4 = 0;
int D_80194EE8 = 0;
int D_80194EEC = 0;
int D_80194EF0 = 0;
int D_80194EF4 = 0;
