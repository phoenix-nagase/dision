#include "psyq/stdio.h"

extern void bootBios71(void);
extern void bootLoadExec(char *, u32, int);
extern char bootTimOpenError[], bootTimReadError[];
extern u_long bootEndTim[], bootEndOt[];
extern DRAWENV bootEndDraw;
extern DISPENV bootEndDisplay;
extern SPRT bootEndSprite;
extern TILE bootEndTile;

int runBootFallback(char *path)
{
    bootBios71();
    bootLoadExec(path, 0x801FFF00, 0);
    return 1;
}

void uploadBootTim(void *tim)
{
    TIM_IMAGE ti;

    if (OpenTIM((u_long *)tim))
        printf(bootTimOpenError, tim);
    if (!ReadTIM(&ti))
        printf(bootTimReadError, tim);
    if (ti.paddr)
        LoadImage(ti.prect, ti.paddr);
    if (ti.caddr)
        LoadImage(ti.crect, ti.caddr);
}

void finishBootDisplay(void)
{
    uploadBootTim(bootEndTim);
    SetDefDrawEnv(&bootEndDraw, 0, 0, 256, 256);
    SetDefDispEnv(&bootEndDisplay, 0, 0, 256, 256);
    bootEndDisplay.isinter = 0;
    bootEndDisplay.screen.x = -2;
#ifdef REGION_EUR
    bootEndDisplay.screen.y = 16;
#else
    bootEndDisplay.screen.y = 0;
#endif
    bootEndDisplay.screen.h = 256;
    bootEndDraw.dfe = 1;
    bootEndDraw.isbg = 0;
    bootEndDraw.tpage = 21;
    ClearOTag(bootEndOt, 1);
    setTile(&bootEndTile);
    bootEndTile.r0 = 0;
    bootEndTile.g0 = 128;
    bootEndTile.b0 = 0;
    bootEndTile.x0 = 0;
    bootEndTile.y0 = 200;
    bootEndTile.w = 256;
    bootEndTile.h = 2;
    setSprt(&bootEndSprite);
    bootEndSprite.r0 = 0;
    bootEndSprite.g0 = 128;
    bootEndSprite.b0 = 0;
    bootEndSprite.u0 = 0;
    bootEndSprite.v0 = 0;
    bootEndSprite.clut = 17044;
    bootEndSprite.x0 = 130;
    bootEndSprite.y0 = 186;
    bootEndSprite.w = 112;
    bootEndSprite.h = 10;
    addPrim(bootEndOt, &bootEndSprite);
    addPrim(bootEndOt, &bootEndTile);
    DrawSync(0);
    VSync(0);
    PutDispEnv(&bootEndDisplay);
    PutDrawEnv(&bootEndDraw);
    DrawOTag(bootEndOt);
    DrawSync(0);
    VSync(0);
}
