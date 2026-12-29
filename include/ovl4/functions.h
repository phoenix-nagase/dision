#ifndef OVL4_FUNCTIONS_H
#define OVL4_FUNCTIONS_H

/* Prototypes of the functions of overlay 4 (ACE.BPB entry 4). */

#include "structs.h"

extern void enqueueStreamTrackList(void *, int, void (*)(s32));
extern void moveConsoleCursorBack(void);
extern void writeConsoleChar(int);
extern void advanceConsoleLine(void);
extern void consoleCarriageReturn(void);
extern void consoleBackspace(void);
extern void handleConsoleControl(int arg);

#ifdef REGION_INTERNATIONAL
extern void loadConsolePages(int number);
extern int drawConsoleMessages(int font, int prim);
#endif

#endif /* OVL4_FUNCTIONS_H */
