#include "common.h"
#include "ovl4/variables.h"

const char consoleFontPath[] __attribute__((aligned(4))) = "sim:pm\\font\\%s";
const char consoleMessageFile[] __attribute__((aligned(4))) = "sim:font\\message.txt";

/* The browser reads one 32 KiB file and converts byte offsets to word indices. */
s32 consoleBank[32768 / sizeof(s32)] = {0};
Ovl4Text *consoleTextState = 0;
