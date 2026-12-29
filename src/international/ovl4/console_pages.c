#include "common.h"
#include "ace3/resident.h"
#include "ovl4/variables.h"
#include "ovl4/functions.h"
#include "psyq/libapi.h"
#include "psyq/stdio.h"

typedef struct {
    u32 size;
    RECT rect;
} TimBlockHeader;

extern const char consolePagePath[];

void loadConsolePages(int number)
{
    char file[256];
    u32 image[4936];
    int i, fd;
    TimBlockHeader *block;
    u32 *buffer = image;

    for (i = 1; i < 10; i++) {
        sprintf(file, consolePagePath, number, i);
        fd = open(file, 1);
        /* Retail logs a failed open and continues with the same descriptor. */
        if (fd == -1)
            printf(consoleOpenError, file);
        read(fd, image, sizeof(image));
        close(fd);

        /* The CLUT follows the two TIM header words. Its byte size includes
         * the block header and locates the pixel block in whole words. */
        block = (TimBlockHeader *)(buffer + 2);
        block->rect.x = 704;
        block->rect.y = 511;
        block = (TimBlockHeader *)(buffer + (2 + block->size / sizeof(u32)));
        block->rect.x = consolePositions[i].x;
        block->rect.y = consolePositions[i].y;
        uploadTim(image);
    }
}
