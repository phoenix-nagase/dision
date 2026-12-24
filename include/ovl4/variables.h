#ifndef OVL4_VARIABLES_H
#define OVL4_VARIABLES_H

/* Globals of overlay 4 (ACE.BPB entry 4), by address. */

#include "structs.h"

extern Ovl4Context *gameDisplayState;
extern Ovl4Player *samplePlayer;
extern int purgeIndex;
extern int consoleFade;
extern int transitionStep;
extern Ovl4Text *consoleTextState;

#endif /* OVL4_VARIABLES_H */
