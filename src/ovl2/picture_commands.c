#include "ovl2/picture_pages.h"

void initPictureTextFromCommand(void)
{
    short a[4];
    short b[4];
    short c[4];
    short d[4];
    short *p;
    struct S12 *s;

    s = (struct S12 *)pictureViewer;
    p = s->p;
    s->p = p + 10;

    a[0] = p[0];
    a[1] = p[1];
    a[2] = p[2];
    a[3] = p[3];

    b[0] = p[0];
    b[1] = p[1];
    b[2] = p[2];
    b[3] = p[3];

    c[0] = p[6];
    c[1] = p[7];
    c[2] = 0x100;
    c[3] = 1;

    d[0] = p[8];
    d[1] = p[9];
    d[2] = p[2];
    d[3] = p[3] * 2;

    initViewerTextResource(a, b, c, d, s->v);
}

void (*pictureCommands[13])(void) = {
    endPictureScript, enablePictureText, definePictureQuad, startPictureQuadExpansion,
    startPictureQuadContraction, releasePictureText, definePicturePanelTexture, startPicturePanelExpansion,
    startPicturePanelMove, startPicturePanelContraction, definePicturePanelFrame, startPicturePanelAnimation,
    initPictureTextFromCommand
};

u8 stagePictureModes[60] = {
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 2, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 0, 0, 1, 1, 0, 2, 0, 0, 1, 1, 1, 1, 1,
    1, 0, 0, 0, 0, 1, 1, 1, 0, 0, 0, 1, 1, 1, 1,
};

void runDuePictureCommands(void)
{
    short s;

    s = *(u16 *)pictureViewer->commandCursor;
    while (pictureViewer->frameCounter >= ((short *)pictureViewer->commandCursor)[1]) {
        pictureViewer->commandCursor = (short *)pictureViewer->commandCursor + 2;
        pictureCommands[s]();
        if (s == 0)
            break;
        s = *(u16 *)pictureViewer->commandCursor;
    }
}

int findBriefingSetOrZero(short *arr, short val, int n)
{
    int i;
    for (i = 0; i < n; i++) {
        if (arr[i] == val)
            return i;
    }
    return 0;
}

void initPictureTextForLayout(unsigned a0)
{
    short a[12];
    short b[8];
    short *p = a;
    char *d;

    p[0] = 0x380;
    p[1] = 0x100;
    p[6] = 0x300;
    p[7] = 1;
    switch (a0) {
    case 0:
    case 1:
    case 6:
        p[2] = 0x50;
        p[3] = 0x50;
        break;
    case 3:
        p[2] = 0x90;
        p[3] = 0x40;
        break;
    case 4:
    case 9:
        p[2] = 0x80;
        p[3] = 0x60;
        break;
    case 5:
        p[2] = 0xA0;
        p[3] = 0x40;
        break;
    case 2:
        p[2] = 0xA0;
        p[3] = 0x50;
        break;
    }
    d = (char *)pictureViewer;
    b[0] = p[0];
    b[1] = p[1];
    b[2] = p[2];
    b[3] = p[3];
    b[4] = p[6];
    b[5] = p[7];
    b[6] = 0x100;
    b[7] = 1;
    *(int *)((char *)pictureViewer + 0xF3C) =
        initViewerTextResource(&b[0], (short *)(d + 0x1674), &b[4], (short *)(d + 0x1654),
                      *(int *)(d + 0xF34), *(int *)(d + 0x1650));
}

#if defined(__clang__) && defined(__mips__)
_Static_assert(__builtin_offsetof(BriefingPageView, modes) == 0x186C, "briefing draw modes");
_Static_assert(__builtin_offsetof(BriefingPageView, current) == 0x189C, "picture cursor");
#endif

#define BRIEFING ((BriefingPageView *)pictureViewer)

void initBriefingPage(void)
{
    int k, i;
    SPRT *s;
    DR_MODE *d;

    BRIEFING->page = -1;
    BRIEFING->arrow = 0;
    setDrawSelectionByte(1, 0);
    setDrawSelectionByte(2, 0);
    setMenuRamp(3, 0, 0, 0);
    setMenuRamp(4, 0, 0, 0);
    BRIEFING->set = findBriefingSetOrZero(briefingFileIds, pictureRecords[*BRIEFING->current].fileId, 6);

    for (k = 0; k < 2; k++) {
        s = BRIEFING->rows[k];
        d = BRIEFING->modes[k];
        SetDrawMode(d, 0, 0, 0, 0);
        for (i = 0; i < 11; i++) {
            setSprt(s);
            setSemiTrans(s, 0); /* FAKE(expr): Explicit opaque mode keeps the RGB value inside the buffer loop. */
            s->r0 = 0x80;
            s->g0 = 0x80;
            s->b0 = 0x80;
            s->x0 = 0x70;
            s->y0 = 0x58 + i * 0x18;
            s->w = 0x87;
            s->h = 0x12;
            s->u0 = 0;
            s->v0 = i * 0x12;
            s++;
        }
    }
    playGameSample(0x3E);
}

#undef BRIEFING

/* A panel: kind, three key times, the start and end rectangles and the texture animation. */
/* pictureViewer as the panel pass uses it: the clock, two buffers of sixteen quads and the sixteen panels. */
#define OVL2_PV ((Ovl2PanelView *)pictureViewer)

void drawPictureTextProgressBar(void)
{
    Ovl2PolySrcG4 p;
    Ovl2PanelView *g;
    int c;
    Ovl2PolySrcG4 *quad = &p;
    quad->abe = 0;
    p.x0 = 0x6B;
    quad->y0 = 0x97;
    quad->x1 = 0x6D;
    quad->y1 = 0x97;
    quad->x2 = 0x6B;
    g = OVL2_PV;
    c = g->textStep;
    quad->y2 = c * 106 / g->textStepCount + 0x97;
    quad->x3 = 0x6D;
    quad->y3 = g->textStep * 106 / g->textStepCount + 0x97;
    c = 0xD5;
    quad->b0 = c;
    quad->b1 = c;
    quad->b2 = c;
    quad->b3 = c;
    quad->r0 = 0xE5;
    quad->g0 = 0xE5;
    quad->r1 = 0xE5;
    quad->g1 = 0xE5;
    quad->r2 = 0xE5;
    quad->g2 = 0xE5;
    quad->r3 = 0xE5;
    quad->g3 = 0xE5;
    OVL2_GS->packetCursor = (int)emitMenuGouraudQuad(quad, (POLY_G4 *)OVL2_GS->packetCursor, OVL2_GS->activeOrderingTable);
}

#define VIEW ((char *)pictureViewer)
#define VIEW_SET (*(u8 *)(VIEW + 0x16B0))
#define VIEW_ARROW (*(u8 *)(VIEW + 0x16B1))
#define VIEW_PAGE (*(short *)(VIEW + 0x16B2))

void stepBriefingToPenultimatePage(void)
{
    char *g;
    SPRT *p;
    DR_MODE *d;
    u_long *ot;
    int i;
    int buf;
    char *view;

    buf = OVL2_CX->displayBufferIndex;
    g = VIEW;
    p = (SPRT *)(g + (buf * 0xDC + 0x16B4));
    d = (DR_MODE *)(g + (buf * 0x18 + 0x186C));
    ot = OVL2_GS->activeOrderingTable;
    addPrim(ot, d);
    d++;
    if (pictureRecords[*((BriefingPageView *)g)->current].category != 8) {
        for (i = 0, view = g; i < 11; i++) {
            p->clut = ((((BriefingPageView *)view)->page % 4 + 0x128) << 6) | 0x16;
            addPrim(ot, p);
            p++;
        }
        SetDrawMode(d, 0, 0, ((((short)((short)(VIEW_PAGE / 2) % 2) << 6) + 0x240) & 0x3FF) >> 6 | 0x10, 0);
        addPrim(ot, d);
    }
    if (getMenuRampState(5) == 0) {
        if (VIEW_PAGE < briefingPages[VIEW_SET].pages - 2) {
            VIEW_ARROW = 0;
            VIEW_PAGE++;
            setMenuRamp(5, 1, 0, 0xA);
        } else {
            OVL2_GS->pictureComplete = 1;
        }
    }
    setDrawSelectionByte(1, briefingPages[VIEW_SET].arrows[VIEW_PAGE * 2]);
    if (briefingPages[VIEW_SET].arrows[VIEW_PAGE * 2] != 0 && getMenuRampState(3) == 0) {
        if (OVL2_GS->pictureComplete == 0)
            setMenuRamp(3, 1, 0, 0xA);
        VIEW_ARROW = 1;
    }
    setDrawSelectionByte(2, briefingPages[VIEW_SET].arrows[VIEW_PAGE * 2 + 1]);
    if (briefingPages[VIEW_SET].arrows[VIEW_PAGE * 2 + 1] != 0 && getMenuRampState(4) == 0) {
        if (OVL2_GS->pictureComplete == 0)
            setMenuRamp(4, 1, 0, 0xA);
        VIEW_ARROW = 2;
    }
    setDrawSelectionByte(3, VIEW_ARROW);
    if (OVL2_CX->pressed & 0x10) {
        if (getMenuRampState(3) == 2)
            setMenuRamp(3, 3, -1, -1);
        if (getMenuRampState(4) == 2)
            setMenuRamp(4, 3, -1, -1);
        setMenuRamp(5, 3, -1, -1);
    }
}

void stepBriefingToLastPage(void)
{
    char *g;
    SPRT *p;
    DR_MODE *d;
    u_long *ot;
    int i;
    int buf;
    char *view;

    g = VIEW;
    buf = OVL2_CX->displayBufferIndex;
    p = (SPRT *)(g + (buf * 0xDC + 0x16B4));
    d = (DR_MODE *)(g + (buf * 0x18 + 0x186C));
    ot = OVL2_GS->activeOrderingTable;
    addPrim(ot, d);
    d++;
    for (i = 0, view = g; i < 11; i++) {
        p->clut = ((((BriefingPageView *)view)->page % 4 + 0x128) << 6) | 0x16;
        addPrim(ot, p);
        p++;
    }
    SetDrawMode(d, 0, 0, ((((short)((short)(VIEW_PAGE / 2) % 2) << 6) + 0x240) & 0x3FF) >> 6 | 0x10, 0);
    addPrim(ot, d);
    if (getMenuRampState(5) == 0) {
        if (VIEW_PAGE < briefingPages[VIEW_SET].pages - 1) {
            VIEW_ARROW = 0;
            VIEW_PAGE++;
            setMenuRamp(5, 1, 0, 0xA);
        } else {
            OVL2_GS->pictureComplete = 1;
        }
    }
    setDrawSelectionByte(1, briefingPages[VIEW_SET].arrows[VIEW_PAGE * 2]);
    if (briefingPages[VIEW_SET].arrows[VIEW_PAGE * 2] != 0 && getMenuRampState(3) == 0) {
        if (OVL2_GS->pictureComplete == 0)
            setMenuRamp(3, 1, 0, 0xA);
        VIEW_ARROW = 1;
    }
    setDrawSelectionByte(2, briefingPages[VIEW_SET].arrows[VIEW_PAGE * 2 + 1]);
    if (briefingPages[VIEW_SET].arrows[VIEW_PAGE * 2 + 1] != 0 && getMenuRampState(4) == 0) {
        if (OVL2_GS->pictureComplete == 0)
            setMenuRamp(4, 1, 0, 0xA);
        VIEW_ARROW = 2;
    }
    setDrawSelectionByte(3, VIEW_ARROW);
    if (OVL2_CX->pressed & 0x10) {
        if (getMenuRampState(3) == 2)
            setMenuRamp(3, 3, -1, -1);
        if (getMenuRampState(4) == 2)
            setMenuRamp(4, 3, -1, -1);
#ifdef REGION_JPN
        if (getMenuRampState(5) == 2)
            setMenuRamp(5, 3, -1, -1);
#else
        setMenuRamp(5, 3, -1, -1);
#endif
    }
}

#define VIEW_BUSY ((u16)(OVL2_GS->menuStep - 5) < 9)
#define VIEW_T (*(int *)((char *)pictureViewer + 0x10))
#define VIEW_KIND (*(int *)((char *)pictureViewer + 0x28))

/* Returns zero on early exits. No caller consumes a fallthrough result. */
int drawPictureFrame(void)
{
    int n;
    int i;
    int ang;
    short w, h;
    short xb, xa, xd, xc, ya, yb;
    short dx, dy, dy2;

    switch (OVL2_GS->menuStep) {
    case 0:
    case 1:
    case 2:
    case 15:
        return 0;
    }
    if (!VIEW_BUSY && VIEW_T < 0x17) {
        drawMenuTile(0xA0 - VIEW_T * 0xA0 / 0x17, 0xF0, VIEW_T * 0xA0 / 0x17, 2, 0);
        drawMenuTile(0xA0, 0xF0, VIEW_T * 0xA0 / 0x17, 2, 0);
        drawMenuLine(0xA0, 0xF0 - VIEW_T * 0xF0 / 0x17, 0xA0, 0xF0);
        drawMenuLine(0xA0, 0xF0, 0xA0, VIEW_T * 0xF0 / 0x17 + 0xF0);
    } else {
        drawMenuTile(0, 0xF0, 0xA0, 2, 0);
        drawMenuTile(0xA0, 0xF0, 0xA0, 2, 0);
        drawMenuLine(0xA0, 0, 0xA0, 0xF0);
        drawMenuLine(0xA0, 0xF0, 0xA0, 0x1E0);
    }
    if (VIEW_KIND == 1) {
        if (!VIEW_BUSY && VIEW_T < 0xB) {
            w = VIEW_T * 0x78 / 0xB;
            h = VIEW_T * 0xA0 / 0xB;
            drawMenuTile(0x8C - w, 0xDC, w, 2, 0);
            drawMenuTile(0xB4, 0xDC, w, 2, 0);
            drawMenuTile(0x8C - w, 0x104, w, 2, 0);
            drawMenuTile(0xB4, 0x104, w, 2, 0);
            drawMenuLine(0x8C, 0xDC - h, 0x8C, 0xDC);
            drawMenuLine(0xB4, 0xDC - h, 0xB4, 0xDC);
            drawMenuLine(0x8C, 0x104, 0x8C, h + 0x104);
            drawMenuLine(0xB4, 0x104, 0xB4, h + 0x104);
        } else if (!VIEW_BUSY && VIEW_T < 0x17) {
            h = (VIEW_T - 0xB) * 0xA0 / 0xC;
            w = (VIEW_T - 0xB) * 0x78 / 0xC;
            drawMenuTile(0x14, 0xDC, 0x78, 2, 0);
            drawMenuTile(0xB4, 0xDC, 0x78, 2, 0);
            drawMenuTile(0x14, 0x104, 0x78, 2, 0);
            drawMenuTile(0xB4, 0x104, 0x78, 2, 0);
            drawMenuLine(0x8C, 0x3C, 0x8C, 0xDC);
            drawMenuLine(0xB4, 0x3C, 0xB4, 0xDC);
            drawMenuLine(0x8C, 0x104, 0x8C, 0x1A4);
            drawMenuLine(0xB4, 0x104, 0xB4, 0x1A4);
            drawMenuTile(0x8C - w, 0x3C, w, 2, 0);
            drawMenuTile(0xB4, 0x3C, w, 2, 0);
            drawMenuTile(0x8C - w, 0x1A4, w, 2, 0);
            drawMenuTile(0xB4, 0x1A4, w, 2, 0);
            drawMenuLine(0x14, 0xDC - h, 0x14, 0xDC);
            drawMenuLine(0x12C, 0xDC - h, 0x12C, 0xDC);
            drawMenuLine(0x14, 0x104, 0x14, h + 0x104);
            drawMenuLine(0x12C, 0x104, 0x12C, h + 0x104);
        } else {
            drawMenuTile(0x14, 0xDC, 0x78, 2, 0);
            drawMenuTile(0xB4, 0xDC, 0x78, 2, 0);
            drawMenuTile(0x14, 0x104, 0x78, 2, 0);
            drawMenuTile(0xB4, 0x104, 0x78, 2, 0);
            drawMenuLine(0x8C, 0x3C, 0x8C, 0xDC);
            drawMenuLine(0xB4, 0x3C, 0xB4, 0xDC);
            drawMenuLine(0x8C, 0x104, 0x8C, 0x1A4);
            drawMenuLine(0xB4, 0x104, 0xB4, 0x1A4);
            drawMenuTile(0x14, 0x3C, 0x78, 2, 0);
            drawMenuTile(0xB4, 0x3C, 0x78, 2, 0);
            drawMenuTile(0x14, 0x1A4, 0x78, 2, 0);
            drawMenuTile(0xB4, 0x1A4, 0x78, 2, 0);
            drawMenuLine(0x14, 0x3C, 0x14, 0xDC);
            drawMenuLine(0x12C, 0x3C, 0x12C, 0xDC);
            drawMenuLine(0x14, 0x104, 0x14, 0x1A4);
            drawMenuLine(0x12C, 0x104, 0x12C, 0x1A4);
        }
    }
    if (VIEW_KIND == 0) {
        if (!VIEW_BUSY && VIEW_T < 7) {
            drawMenuTile(0xA0 - VIEW_T * 0x50 / 7, 0x122, VIEW_T * 0x50 / 7, 2, 0);
            drawMenuTile(0xA0, 0x122, VIEW_T * 0x50 / 7, 2, 0);
        } else {
            drawMenuTile(0x50, 0x122, 0x50, 2, 0);
            drawMenuTile(0xA0, 0x122, 0x50, 2, 0);
        }
        if (!VIEW_BUSY && VIEW_T < 0x17) {
        } else if (!VIEW_BUSY && VIEW_T < 0x1E) {
            drawMenuTile(0x50, 0x49, (VIEW_T - 0x17) * 0x50 / 7, 2, 0);
            drawMenuTile(0xF0 - (VIEW_T - 0x17) * 0x50 / 7, 0x49, (VIEW_T - 0x17) * 0x50 / 7, 2, 0);
        } else {
            drawMenuTile(0x50, 0x49, 0x50, 2, 0);
            drawMenuTile(0xA0, 0x49, 0x50, 2, 0);
        }
        if (VIEW_BUSY) {
            n = 0x10;
        } else if (VIEW_T < 7) {
            n = 0;
        } else if (VIEW_T < 0x17) {
            n = VIEW_T - 7;
        } else {
            n = 0x10;
        }
        xa = 0x50;
        xb = 0xF0;
        ya = 0x122;
        xc = 0x50;
        xd = 0xF0;
        yb = 0x123;
        for (i = 1; i <= n; i++) {
            ang = 0xC00 - i * 0x80;
            dx = rcos(ang) * 54 / 4096;
            dy = rsin(ang) * 108 / 4096;
            drawMenuLine(xa, ya, dx + 0x50, -dy + 0xB6);
            drawMenuLine(xb, ya, -dx + 0xF0, -dy + 0xB6);
            xa = dx + 0x50;
            xb = -dx + 0xF0;
            ya = -dy + 0xB6;
            dy2 = rsin(ang) * 109 / 4096;
            drawMenuLine(xc, yb, dx + 0x50, -dy2 + 0xB6);
            drawMenuLine(xd, yb, -dx + 0xF0, -dy2 + 0xB6);
            xc = dx + 0x50;
            xd = -dx + 0xF0;
            yb = -dy2 + 0xB6;
        }
    }
}

#undef VIEW_BUSY
#undef VIEW_T
#undef VIEW_KIND

#define PANEL (OVL2_PV->panels[i])

int drawPicturePanelsAndStepText(void)
{
    int i;
    u_long *ot;
    POLY_FT4 *q;
    int ret;
    short x;

    ot = OVL2_GS->activeOrderingTable;
    for (i = 0; i < 16; i++) {
        q = &OVL2_PV->polys[OVL2_CX->displayBufferIndex][i];
        if (PANEL.kind == 0)
            continue;
        switch (PANEL.kind) {
        case 0:
            break;
        case 1:
            if (PANEL.t0 <= OVL2_PV->t) {
                if (OVL2_PV->t < PANEL.t1) {
                    short sx = PANEL.fx + (PANEL.tx - PANEL.fx) * (OVL2_PV->t - PANEL.t0) / (PANEL.t1 - PANEL.t0);
                    short y = PANEL.fy;
                    short w = PANEL.fw + (PANEL.tw - PANEL.fw) * (OVL2_PV->t - PANEL.t0) / (PANEL.t1 - PANEL.t0);

                    setXYWH(q, sx, y, w, 2);
                    addPrim(ot, q);
                } else if (OVL2_PV->t < PANEL.t2) {
                    short y;
                    short w;
                    short h;

                    x = PANEL.tx;
                    w = PANEL.tw;
                    y = PANEL.fy + (PANEL.ty - PANEL.fy) * (OVL2_PV->t - PANEL.t1) / (PANEL.t2 - PANEL.t1);
                    h = PANEL.fh + (PANEL.th - PANEL.fh) * (OVL2_PV->t - PANEL.t1) / (PANEL.t2 - PANEL.t1);
                    setXYWH(q, x, y, w, h);
                    addPrim(ot, q);
                } else {
                    setXYWH(q, PANEL.tx, PANEL.ty, PANEL.tw, PANEL.th);
                    addPrim(ot, q);
                    PANEL.kind = 2;
                }
            }
            break;
        case 2:
            setXYWH(q, PANEL.tx, PANEL.ty, PANEL.tw, PANEL.th);
            addPrim(ot, q);
            break;
        case 3:
            if (PANEL.t0 <= OVL2_PV->t) {
                if (OVL2_PV->t < PANEL.t2) {
                    short sx = PANEL.fx + (PANEL.tx - PANEL.fx) * (OVL2_PV->t - PANEL.t0) / (PANEL.t2 - PANEL.t0);
                    short y = PANEL.fy + (PANEL.ty - PANEL.fy) * (OVL2_PV->t - PANEL.t0) / (PANEL.t2 - PANEL.t0);
                    short w = PANEL.fw + (PANEL.tw - PANEL.fw) * (OVL2_PV->t - PANEL.t0) / (PANEL.t2 - PANEL.t0);
                    short h = PANEL.fh + (PANEL.th - PANEL.fh) * (OVL2_PV->t - PANEL.t0) / (PANEL.t2 - PANEL.t0);

                    setXYWH(q, sx, y, w, h);
                    addPrim(ot, q);
                } else {
                    setXYWH(q, PANEL.tx, PANEL.ty, PANEL.tw, PANEL.th);
                    addPrim(ot, q);
                    PANEL.kind = 2;
                }
            }
            break;
        case 4:
            if (PANEL.t0 <= OVL2_PV->t) {
                if (OVL2_PV->t < PANEL.t1) {
                    short y;
                    short w;
                    short h;

                    x = PANEL.fx;
                    w = PANEL.fw;
                    y = PANEL.fy + (PANEL.ty - PANEL.fy) * (OVL2_PV->t - PANEL.t0) / (PANEL.t1 - PANEL.t0);
                    h = PANEL.fh + (PANEL.th - PANEL.fh) * (OVL2_PV->t - PANEL.t0) / (PANEL.t1 - PANEL.t0);
                    setXYWH(q, x, y, w, h);
                    addPrim(ot, q);
                } else if (OVL2_PV->t < PANEL.t2) {
                    short sx = PANEL.fx + (PANEL.tx - PANEL.fx) * (OVL2_PV->t - PANEL.t1) / (PANEL.t2 - PANEL.t1);
                    short y = PANEL.ty;
                    short w = PANEL.fw + (PANEL.tw - PANEL.fw) * (OVL2_PV->t - PANEL.t1) / (PANEL.t2 - PANEL.t1);

                    setXYWH(q, sx, y, w, 2);
                    addPrim(ot, q);
                } else {
                    setXYWH(q, PANEL.tx, PANEL.ty, PANEL.tw, PANEL.th);
                    addPrim(ot, q);
                    PANEL.kind = 0;
                }
            }
            break;
        case 5: {
            Ovl2PanelFrame *f;

            if (PANEL.tick >= PANEL.delay) {
                PANEL.frame++;
                PANEL.tick = 0;
                if (PANEL.frame >= PANEL.nframes)
                    PANEL.frame = 0;
            } else {
                PANEL.tick++;
            }
            f = &PANEL.frames[PANEL.frame];
            q->tpage = f->tpage;
            q->clut = f->clut;
            setXYWH(q, PANEL.fx, PANEL.fy, PANEL.fw, PANEL.fh);
            setUVWH(q, f->u, f->v, f->w - 1, f->h - 1);
            q->r0 = f->r;
            q->g0 = f->g;
            q->b0 = f->b;
            addPrim(ot, q);
            break;
        }
        }
    }
    if (OVL2_PV->textState == 1) {
        ret = stepViewerText((int)(OVL2_GS->activeOrderingTable + 2), &OVL2_PV->textStep);
        if (pictureRecords[*((BriefingPageView *)pictureViewer)->current].category == 0)
            drawPictureTextProgressBar();
    } else if (OVL2_PV->textState == 2) {
        ret = 2;
    }
    return ret;
}

int pictureDrawSlotForCategory(short category)
{
    if (category == 0) return 0x12;
    if (category == 1) return 0x12;
    if (category == 2) return 0x13;
    if (category == 3) return 0x10;
    if (category == 4) return 0x10;
    if (category == 5) return 0x10;
    if (category == 6) return 0x10;
    if (category == 7) return 0x10;
    if (category == 8) return 0x11;
    if (category == 0xB) return 0x11;
    if (category == 9) return 0x16;
    if (category == 0xA) return 0x12;
}

/* All three callers pass the unsigned category byte. Negative inputs
 * bypass the return register in the original. */
int usesRectangularPictureFrame(int category)
{
    int result;

    if (category >= 0) {
        if (category < 3) {
            result = 0;
        } else {
            result = category < 11;
            if (result) /* FAKE(expr): keep the separate return for categories 3 through 10 */
                return 1;
        }
        return result;
    }
}

int resetAndSelectPictureRamp(int category) {
    setMenuRamp(1, 0, 0, 0);
    setMenuRamp(2, 0, 0, 0);
    setMenuRamp(3, 0, 0, 0);
    setMenuRamp(4, 0, 0, 0);
    setMenuRamp(5, 0, 0, 0);

    switch (category) {
    case 0:
    case 1:
    case 2:
    case 7:
    case 8:
    case 9:
    case 10:
        return 0;
    case 3:
        return 2;
    case 4:
        return 3;
    case 5:
        return 4;
    case 6:
        return 5;
    }
}

#if defined(__clang__) && defined(__mips__)
_Static_assert(__builtin_offsetof(Ovl2PictView, request) == 0x169C, "picture request");
_Static_assert(sizeof(PictureRequest) == 12, "picture request size");
#endif

void configurePictureLayout(short kind)
{
    OVL2_GS->pictureMovieState = 0;
    OVL2_PIC->textState = 0;
    OVL2_GS->pictureMovieState = 0;
    OVL2_PIC->streamEnabled = 0;
    unlockDetailsForPicture(*((BriefingPageView *)pictureViewer)->current);
    switch (kind) {
    case 0:
        OVL2_PIC->textState = 1;
        OVL2_PIC->streamEnabled = 1;
        OVL2_PIC->count = 1;
        OVL2_PIC->rects[0].x = 0x78;
        OVL2_PIC->rects[0].y = 0x5D;
        OVL2_PIC->rects[0].w = 0x50;
        OVL2_PIC->rects[0].h = 0xA0;
        OVL2_PIC->uvs[0].x = 0;
        OVL2_PIC->uvs[0].y = 0;
        OVL2_PIC->uvs[0].w = 0x50;
        OVL2_PIC->uvs[0].h = 0x50;
        initPictureTextForLayout(kind);
        playGameSample(0x6A);
        break;
    case 1:
        OVL2_PIC->textState = 1;
        OVL2_PIC->streamEnabled = 1;
        OVL2_PIC->count = 1;
        OVL2_PIC->rects[0].x = 0x78;
        OVL2_PIC->rects[0].y = 0x5D;
        OVL2_PIC->rects[0].w = 0x50;
        OVL2_PIC->rects[0].h = 0xA0;
        OVL2_PIC->uvs[0].x = 0;
        OVL2_PIC->uvs[0].y = 0;
        OVL2_PIC->uvs[0].w = 0x50;
        OVL2_PIC->uvs[0].h = 0x50;
        initPictureTextForLayout(kind);
        playGameSample(0x67);
        break;
    case 2:
        OVL2_PIC->textState = 1;
        OVL2_PIC->streamEnabled = 1;
        OVL2_PIC->count = 2;
        OVL2_PIC->rects[0].x = 0x46;
        OVL2_PIC->rects[0].y = 0x5D;
        OVL2_PIC->rects[0].w = 0x50;
        OVL2_PIC->rects[0].h = 0xA0;
        OVL2_PIC->uvs[0].x = 0;
        OVL2_PIC->uvs[0].y = 0;
        OVL2_PIC->uvs[0].w = 0x50;
        OVL2_PIC->uvs[0].h = 0x50;
        OVL2_PIC->rects[1].x = 0xAA;
        OVL2_PIC->rects[1].y = 0x5D;
        OVL2_PIC->rects[1].w = 0x50;
        OVL2_PIC->rects[1].h = 0xA0;
        OVL2_PIC->uvs[1].x = 0x50;
        OVL2_PIC->uvs[1].y = 0;
        OVL2_PIC->uvs[1].w = 0x50;
        OVL2_PIC->uvs[1].h = 0x50;
        initPictureTextForLayout(kind);
        playGameSample(0x67);
        break;
    case 3:
        OVL2_PIC->count = 2;
        OVL2_PIC->rects[0].x = 0x4A;
        OVL2_PIC->rects[0].y = 0x63;
        OVL2_PIC->rects[0].w = 0x30;
        OVL2_PIC->rects[0].h = 0x60;
        OVL2_PIC->uvs[0].x = 0;
        OVL2_PIC->uvs[0].y = 0;
        OVL2_PIC->uvs[0].w = 0x30;
        OVL2_PIC->uvs[0].h = 0x30;
        OVL2_PIC->rects[1].x = 0x96;
        OVL2_PIC->rects[1].y = 0x63;
        OVL2_PIC->rects[1].w = 0x60;
        OVL2_PIC->rects[1].h = 0x80;
        OVL2_PIC->uvs[1].x = 0x30;
        OVL2_PIC->uvs[1].y = 0;
        OVL2_PIC->uvs[1].w = 0x60;
        OVL2_PIC->uvs[1].h = 0x40;
        if (pictureRecords[*((BriefingPageView *)pictureViewer)->current].layoutVariant == 2) {
            OVL2_PIC->textState = 1;
            OVL2_PIC->streamEnabled = 1;
            initPictureTextForLayout(kind);
        } else if (pictureRecords[*((BriefingPageView *)pictureViewer)->current].layoutVariant == 1) {
            OVL2_GS->pictureMovieState = 0x4000;
        }
        setInputSpriteLayout(5, menuGraphics[0x2C], menuGraphics[0x2D]);
        break;
    case 4:
        OVL2_PIC->count = 1;
        OVL2_PIC->rects[0].x = 0x60;
        OVL2_PIC->rects[0].y = 0x46;
        OVL2_PIC->rects[0].w = 0x80;
        OVL2_PIC->rects[0].h = 0xC0;
        OVL2_PIC->uvs[0].x = 0;
        OVL2_PIC->uvs[0].y = 0;
        OVL2_PIC->uvs[0].w = 0x80;
        OVL2_PIC->uvs[0].h = 0x60;
        if (pictureRecords[*((BriefingPageView *)pictureViewer)->current].layoutVariant == 2) {
            OVL2_PIC->textState = 1;
            OVL2_PIC->streamEnabled = 1;
            initPictureTextForLayout(kind);
        } else {
            OVL2_GS->pictureMovieState = 0x4000;
        }
        break;
    case 5:
        OVL2_PIC->count = 3;
        OVL2_PIC->rects[0].x = 0x34;
        OVL2_PIC->rects[0].y = 0x5D;
        OVL2_PIC->rects[0].w = 0x30;
        OVL2_PIC->rects[0].h = 0x60;
        OVL2_PIC->uvs[0].x = 0;
        OVL2_PIC->uvs[0].y = 0;
        OVL2_PIC->uvs[0].w = 0x30;
        OVL2_PIC->uvs[0].h = 0x30;
        OVL2_PIC->rects[1].x = 0xDD;
        OVL2_PIC->rects[1].y = 0x5D;
        OVL2_PIC->rects[1].w = 0x30;
        OVL2_PIC->rects[1].h = 0x60;
        OVL2_PIC->uvs[1].x = 0x70;
        OVL2_PIC->uvs[1].y = 0;
        OVL2_PIC->uvs[1].w = 0x30;
        OVL2_PIC->uvs[1].h = 0x30;
        OVL2_PIC->rects[2].x = 0x80;
        OVL2_PIC->rects[2].y = 0x73;
        OVL2_PIC->rects[2].w = 0x40;
        OVL2_PIC->rects[2].h = 0x80;
        OVL2_PIC->uvs[2].x = 0x30;
        OVL2_PIC->uvs[2].y = 0;
        OVL2_PIC->uvs[2].w = 0x40;
        OVL2_PIC->uvs[2].h = 0x40;
        OVL2_PIC->textState = 1;
        OVL2_PIC->streamEnabled = 1;
        initPictureTextForLayout(kind);
        break;
    case 6:
        OVL2_PIC->count = 1;
        OVL2_PIC->rects[0].x = 0x78;
        OVL2_PIC->rects[0].y = 0x57;
        OVL2_PIC->rects[0].w = 0x50;
        OVL2_PIC->rects[0].h = 0xA0;
        OVL2_PIC->uvs[0].x = 0;
        OVL2_PIC->uvs[0].y = 0;
        OVL2_PIC->uvs[0].w = 0x50;
        OVL2_PIC->uvs[0].h = 0x50;
        OVL2_PIC->textState = 1;
        OVL2_PIC->streamEnabled = 1;
        initPictureTextForLayout(kind);
        break;
    case 7:
    case 11:
        OVL2_PIC->streamEnabled = 1;
        break;
    case 9:
        OVL2_PIC->count = 1;
        OVL2_PIC->rects[0].x = 0x60;
        OVL2_PIC->rects[0].y = 0x64;
        OVL2_PIC->rects[0].w = 0x80;
        OVL2_PIC->rects[0].h = 0xC0;
        OVL2_PIC->uvs[0].x = 0;
        OVL2_PIC->uvs[0].y = 0;
        OVL2_PIC->uvs[0].w = 0x80;
        OVL2_PIC->uvs[0].h = 0x60;
        OVL2_GS->pictureMovieState = 0x4000;
        break;
    case 10:
        menuGraphics[0x47] = 1;
        gameDisplayState[0x95E]++;
        OVL2_CX->menuEntryMode = 2;
        break;
    }
}
