#include "common.h"
#include "ovl2/variables.h"

unsigned char *saveMenuState = 0;
char *textureViewer = 0;
char *menuText = 0;
u8 *menuLists = 0;
char *menuReplay = 0;
Ovl2Snd *menuSoundState = 0;
long *menuPicker = 0;

/* The stream reader returns a header separately from the decoder workspace. */
StreamSectorHeader *menuStreamHeader = 0;
MenuMovieDecoder *menuMovieDecoder = 0;
unsigned char *recordPageState = 0;
