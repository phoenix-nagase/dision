#include "types.h"

extern int initConsoleScene(void);
extern int stepConsoleScene(void);

int (*overlay4SceneHandlers[2])(void) = {
    initConsoleScene, stepConsoleScene,
};

#define LITERAL(name, text) const char name[] __attribute__((aligned(4))) = text

LITERAL(missionMessagePath, "sim:\\mescv\\data\\bfdftm\\fhm\\m%02d.fhm");
LITERAL(extraMessagePath, "sim:\\mescv\\data\\bfdftm\\fhm\\m36.fhm");
LITERAL(networkMessagePath, "sim:\\mescv\\data\\message\\fhm\\net.fhm");
LITERAL(titleMessagePath, "sim:\\mescv\\data\\message\\fhm\\title.fhm");
LITERAL(consoleFileError, "Can't open %s\n");
LITERAL(consoleFont0, "asc_1_2.tim");
LITERAL(consoleFont1, "asc_3_4.tim");
LITERAL(consoleFont2, "asc_9.tim");
LITERAL(consoleFont3, "asc_ed.tim");

#undef LITERAL
