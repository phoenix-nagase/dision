#include "common.h"
#include "ovl2/variables.h"
#include "ovl2/international_menu.h"
#include "psyq/libapi.h"
#include "psyq/string.h"

extern void getMenuDrawOffset(int, short *, short *);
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

void stepMenuPanel(int active)
{
    int i;

    for (i = 0; i < 4; i++) {
        if (i == active) {
            if ((u16)menuPanel->speed[i] < 128)
                menuPanel->speed[i]++;
            if (menuPanel->flags & 1)
                menuPanel->angle[i] -= menuPanel->speed[i];
            else
                menuPanel->angle[i] += menuPanel->speed[i];
        } else {
            if (menuPanel->speed[i] > 0)
                menuPanel->speed[i]--;
            if (menuPanel->speed[i] == 5)
                menuPanel->angle[i] -= 32;
            if (menuPanel->speed[i] < 5)
                menuPanel->speed[i] = 0;
            menuPanel->angle[i] += menuPanel->speed[i];
        }
    }
}

int drawMenuPanelQuads(int packet, u_long *ot)
{
    int i;
    short dx, dy;
    int angle, x, y;
    POLY_F4 *quad;

    getMenuDrawOffset(2, &dx, &dy);
    for (i = 0; i < 4; i++) {
        quad = (POLY_F4 *)packet;
        packet += sizeof(POLY_F4);
        setPolyF4(quad);
        quad->r0 = 0;
        quad->g0 = 0;
        quad->b0 = 0;
        angle = menuPanel->angle[i];
        x = menuPanel->x[i];
        y = menuPanel->y[i];
        quad->x0 = dx + (rcos(angle - 128) * 22 / 4096 + x);
        quad->y0 = dy + (rsin(angle - 128) * 40 / 4096 + y);
        quad->x1 = dx + (rcos(angle + 128) * 22 / 4096 + x);
        quad->y1 = dy + (rsin(angle + 128) * 40 / 4096 + y);
        quad->x2 = dx + (rcos(angle - 128) * 18 / 4096 + x);
        quad->y2 = dy + (rsin(angle - 128) * 29 / 4096 + y);
        quad->x3 = dx + (rcos(angle + 128) * 18 / 4096 + x);
        quad->y3 = dy + (rsin(angle + 128) * 29 / 4096 + y);
        addPrim(ot, quad);
    }
    return packet;
}
