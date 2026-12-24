#include "common.h"
#include "ovl1/functions.h"

/* The resident scene descriptor at 0x800B0174 selects this table
   while overlay 1 occupies the shared slot. */
extern int beginAccountMenuLoad(void);
extern int pollAccountMenuLoad(void);
extern int initMenuSceneState(void);
extern int updateMenuScene(void);

int (*overlay1SceneHandlers[4])(void) = {
    beginAccountMenuLoad, pollAccountMenuLoad, initMenuSceneState, updateMenuScene,
};
