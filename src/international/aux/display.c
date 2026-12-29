#include "common.h"
#include "psyq/libgpu.h"
#include "psyq/libetc.h"
#include "psyq/stdio.h"

typedef struct {
    DRAWENV draw;
    DISPENV disp;
    u_long ot[1];
    u_long packet[4096];
} AuxFrame;

typedef struct {
    SPRT sprite;
    DR_TPAGE page;
} AuxTile;

typedef struct {
    short x, y;
} AuxPair;

AuxPair auxPositions[6] = {
    {0, 0}, {256, 0}, {512, 0},
    {0, 256}, {256, 256}, {512, 256}
};
AuxPair auxSizes[6] = {
    {256, 256}, {256, 256}, {128, 256},
    {256, 224}, {256, 224}, {128, 256}
};
u16 auxPages[6] = {10, 11, 12, 26, 27, 28};

RECT auxClear = {0, 0, 1024, 512};
int auxY = 550;
extern u_long auxTim[];

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(AuxFrame) == 0x4074, "frame stride");
_Static_assert(sizeof(AuxTile) == 28, "packet stride");
#endif

AuxTile *drawAuxImage(u_long *, AuxTile *);
void loadAuxImage(void);
int exchangeVideoMode(int);

#ifdef REGION_EUR
#define HEIGHT 512
#define SCREEN_Y 16
#else
#define HEIGHT 480
#define SCREEN_Y 0
#endif

int main(void)
{
    AuxFrame frames[2];
    RECT rect;
    /* Retail compares the incoming s2 with frames before the first swap.
     * Both frames have identical initial display and draw settings. */
    AuxFrame *current;

    ResetCallback();
#ifdef REGION_EUR
    exchangeVideoMode(1);
#endif
    ResetGraph(0);
    SetGraphDebug(0);
    rect.x = 0;
    rect.y = 0;
    rect.w = 640;
    rect.h = 512;
    VSync(0);
    ClearImage(&rect, 0, 0, 0);
    VSync(0);
    ClearImage(&rect, 0, 0, 0);
    SetDefDrawEnv(&frames[0].draw, 0, 0, 640, HEIGHT);
    SetDefDrawEnv(&frames[1].draw, 0, 0, 640, HEIGHT);
    SetDefDispEnv(&frames[0].disp, 0, 0, 640, HEIGHT);
    SetDefDispEnv(&frames[1].disp, 0, 0, 640, HEIGHT);
    frames[0].disp.screen.h = 255;
    frames[0].disp.screen.x = -2;
    frames[0].disp.screen.y = SCREEN_Y;
    frames[1].disp.screen.h = 255;
    frames[1].disp.screen.x = -2;
    frames[1].disp.screen.y = SCREEN_Y;
    frames[0].disp.isinter = 1;
    frames[1].disp.isinter = 1;
    frames[0].draw.isbg = 1;
    frames[1].draw.isbg = 1;
    frames[0].draw.r0 = 0;
    frames[0].draw.g0 = 0;
    frames[0].draw.b0 = 0;
    frames[1].draw.r0 = 0;
    frames[1].draw.g0 = 0;
    frames[1].draw.b0 = 0;
    loadAuxImage();
    SetDispMask(1);
    for (;;) {
        current = current == frames ? frames + 1 : frames;
        ClearOTagR(current->ot, 1);
        drawAuxImage(current->ot, (AuxTile *)current->packet);
        DrawSync(0);
        VSync(0);
        PutDispEnv(&current->disp);
        PutDrawEnv(&current->draw);
        DrawOTag(current->ot);
    }
}

AuxTile *drawAuxImage(u_long *ot, AuxTile *p)
{
    int i;

    auxY -= 2;
    if (auxY < 40)
        auxY = 40;
    for (i = 0; i < 6; i++) {
        setSprt(&p->sprite);
        p->sprite.r0 = 128;
        p->sprite.g0 = 128;
        p->sprite.b0 = 128;
        p->sprite.x0 = auxPositions[i].x;
        p->sprite.y0 = auxPositions[i].y + auxY;
        p->sprite.u0 = 0;
        p->sprite.v0 = 0;
        p->sprite.w = auxSizes[i].x;
        p->sprite.h = auxSizes[i].y;
        p->sprite.clut = 0x7868;
        addPrim(ot, &p->sprite);
        setlen(&p->page, 1);
        p->page.code[0] = 0xE1000000 | (auxPages[i] & 0x9FF);
        addPrim(ot, &p->page);
        p++;
    }
    return p;
}

void loadAuxImage(void)
{
    TIM_IMAGE image;

    ClearImage(&auxClear, 0, 0, 0);
    if (OpenTIM(auxTim))
        printf("Can't open TIM [%08x]\n", auxTim);
    if (!ReadTIM(&image))
        printf("Can't read TIM [%08x]\n", auxTim);
    if (image.paddr) {
        LoadImage(image.prect, image.paddr);
    }
    DrawSync(0);
    if (image.caddr) {
        LoadImage(image.crect, image.caddr);
    }
    DrawSync(0);
    DrawSync(0);
}
