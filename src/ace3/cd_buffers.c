#include "common.h"
#include "ace3/structs.h"

extern StreamCursor streamCursor;
extern StreamQueue streamQueue;

/* Two consecutive four-sector reads use separate halves of the same arena. */
static u_long cdReadBuffers[2][4 * 2048 / sizeof(u_long)];

StreamCursor *streamCursorPtr = &streamCursor;
char *D_800BCBB8 = (char *)cdReadBuffers;
StreamQueue *streamQueuePtr = &streamQueue;
