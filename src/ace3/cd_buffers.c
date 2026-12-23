#include "common.h"
#include "ace3/structs.h"

extern Unk800BCBB4 streamCursor;
extern Unk800BCBBC streamQueue;

/* Two consecutive four-sector reads use separate halves of the same arena. */
static u_long cdReadBuffers[2][4 * 2048 / sizeof(u_long)];

Unk800BCBB4 *D_800BCBB4 = &streamCursor;
char *D_800BCBB8 = (char *)cdReadBuffers;
Unk800BCBBC *D_800BCBBC = &streamQueue;
