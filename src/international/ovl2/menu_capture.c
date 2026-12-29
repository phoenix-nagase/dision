#include "common.h"
#include "ovl2/variables.h"
#include "psyq/libapi.h"
#include "psyq/string.h"

extern int sprintf(char *, const char *, ...);

typedef struct {
    u32 magic, mode, blockSize, origin, dimensions;
} MenuCaptureHeader;

void writeMenuTimCapture(void)
{
    MenuCaptureHeader *header = (MenuCaptureHeader *)0x80200000;
    RECT rect = {0, 0, 320, 512};
    char path[80];
    int i, file;

    header->magic = 16;
    header->mode = 2;
    header->blockSize = 0x5000C;
    header->origin = 0;
    header->dimensions = 0x2000140;
    rect.y = 0;
    StoreImage2(&rect, (u_long *)0x80200014);
    DrawSync(0);
    sprintf(path, "sim:\\usr\\src\\dis%5d.tim", ((GameDisplayState *)gameDisplayState)->vsyncTick % 100000);
    for (i = 0; i < (int)strlen(path); i++) {
        if (path[i] == ' ')
            path[i] = '0';
    }
    file = open(path, 0x202);
    write(file, header, 0x50014);
    close(file);
}
