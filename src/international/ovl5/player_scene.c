#include "types.h"

extern int initPlayerScene(void);
extern int stepPlayerScene(void);

int (*overlay5SceneHandlers[2])(void) = {
    initPlayerScene, stepPlayerScene,
};

/* drawMusicPlayer copies these four pointers before selecting the mode. */
extern char playerStatusText[4][4];
char *const playerStatus[4] = {
    playerStatusText[0], playerStatusText[1], playerStatusText[2], playerStatusText[3],
};
