#include "common.h"
#include "ovl2/variables.h"
#include "ovl2/international_menu.h"

typedef struct {
    int phase, step, flags;
    char padC[0xD4 - 0xC];
    int fD4;
    char padD8[0x128 - 0xD8];
    int f128, f12C, f130, f134;
} MenuPage2;
typedef int (*MenuPageStep)(void);
extern MenuPage2 *menuPage2;
extern MenuPageStep *menuPage2Handlers[];
extern void setMenuTrack(int);
extern void enableMenuTrack(void);
extern void resetMenuTrack(void);
extern void clearMenuLabels(void);
extern void fadeMenuTrailVoices(int, int);
extern void func_800D80E0(void);
extern int func_800D9444(int, u_long *);
extern void func_800D94C4(void);
extern void func_800D83E4(void);
extern void func_800D8558(void);
extern void retractMenuPathSprites(void);

int initMenuPage2(void)
{
    menuPage2->step = 0;
    menuPage2->phase = 0;
    menuPage2->flags = 0x40000;
    menuPage2->fD4 = 0;
    menuPage2->f128 = menuPage2->f12C = menuPage2->f130 = menuPage2->f134 = 0;
#ifdef REGION_USA
    setMenuTrack(0x824);
#else
    setMenuTrack(0x81D);
#endif
    enableMenuTrack();
    clearMenuLabels();
    fadeMenuTrailVoices(30, 10);
    return 1;
}

int stepMenuPage2(void)
{
    int result = menuPage2Handlers[menuPage2->phase][menuPage2->step]();

    if (result & 1) {
        menuPage2->step++;
    } else if (result & 2) {
        menuPage2->step = 0;
        menuPage2->phase++;
    } else if (result & 8) {
        menuPage2->step = 0;
        menuPage2->phase--;
    } else if (result & 4) {
        resetMenuTrack();
        return 0x100;
    } else if (result & 16) {
        resetMenuTrack();
#ifdef REGION_USA
        retractMenuPathSprites();
#endif
        return 0x200;
    }
    func_800D80E0();
    menuFrame->packet = func_800D9444(menuFrame->packet, menuFrame->ot);
    func_800D94C4();
    func_800D83E4();
    func_800D8558();
    return 0;
}

int (*menuPage2Steps[2])(void) = {initMenuPage2, stepMenuPage2};
