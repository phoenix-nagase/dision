#include "common.h"
#include "ovl4/structs.h"

const char consolePagePath[] __attribute__((aligned(4))) = "sim:pm\\sky\\end%02d%02d.tim";
const char consoleOpenError[] __attribute__((aligned(4))) = "can't open %s!\n";
const char consoleMessageCount[] __attribute__((aligned(4))) = "%d / %d\n";

/* loadConsolePages uses indices 1 through 9. */
ConsolePosition consolePositions[10] = {
    {0, 0}, {448, 0}, {512, 0}, {576, 0}, {640, 0},
    {960, 256}, {832, 0}, {896, 0}, {960, 0}, {896, 256},
};
int consoleFile = 1;
int consoleLine = 0;
int consoleBackground = 0;
int consoleFont = 0;
