#include "common.h"
#include "ovl2/variables.h"
#include "ovl2/international_menu.h"

extern void getMenuDrawOffset(int, short *, short *);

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

extern MenuPanel menuPanelStorage;
MenuPanel *menuPanel = &menuPanelStorage;
