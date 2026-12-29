#include "common.h"
#include "psyq/libapi.h"
#include "ovl2/functions.h"
#include "ovl2/international_card.h"

extern const char menuCardDirectoryPattern[];

int scanMenuCardDirectory(int port)
{
    char name[16];
    struct DIRENTRY ent;
    int n;

    if (stopMenuCardPollingAndCheckIdle() == 0)
        return -1;
    n = 0;
    sprintf(name, menuCardDirectoryPattern, (menuSaveState->freeBlocks[port] = 0xF, port));
    if (firstfile(name, &ent)) {
        do {
            strcpy(menuSaveState->directoryNames[port][n], ent.name);
            menuSaveState->freeBlocks[port] -= (ent.size + 0x1FFF) / 0x2000;
            n++;
        } while (nextfile(&ent));
    }
    menuSaveState->directoryEntryCount[port] = n;
    resetMenuCardPorts();
    return (short)menuSaveState->freeBlocks[port];
}

int stepSaveFileCreation(int port)
{
    int fd;

    if (stopMenuCardPollingAndCheckIdle() == 0) {
        return 0;
    }
    /* International requests one block. Japan requests two. */
    fd = open(menuSaveState->saveFilePaths[port], 0x10200);
    menuSaveState->fileDescriptor = fd;
    if (fd == -1) {
        close(-1); /* Retail closes the failed descriptor too. */
        resetMenuCardPorts();
        return -1;
    }
    close(fd);
    resetMenuCardPorts();
    return 1;
}
