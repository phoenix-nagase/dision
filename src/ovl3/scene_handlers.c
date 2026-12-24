#include "common.h"
#include "ovl3/functions.h"

/* The resident scene descriptor at 0x800B01A4 selects this table
   while overlay 3 occupies the shared slot. */
extern int initCreditsScene(void);
extern int tickCreditsScene(void);

int (*overlay3SceneHandlers[2])(void) = {
    initCreditsScene, tickCreditsScene,
};
