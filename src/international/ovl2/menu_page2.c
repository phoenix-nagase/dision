#include "common.h"
#include "ovl2/variables.h"
#include "ovl2/international_menu.h"
#include "ovl2/international_equipment.h"

typedef int (*MenuPageStep)(void);
extern MenuPageStep *menuPage2Handlers[];
extern void setMenuTrack(int);
extern void enableMenuTrack(void);
extern void resetMenuTrack(void);
extern void clearMenuLabels(void);
extern void fadeMenuTrailVoices(int, int);
extern void retractMenuPathSprites(void);

int initMenuPage2(void)
{
    menuPage2->step = 0;
    menuPage2->phase = 0;
    menuPage2->flags = 0x40000;
    menuPage2->imageFrame = 0;
    menuPage2->motion[0] = menuPage2->motion[1] =
        menuPage2->scroll[0] = menuPage2->scroll[1] = 0;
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
    stepMenuAircraftStats();
    menuFrame->packet = drawMenuEquipment(menuFrame->packet, menuFrame->ot);
    stepMenuAircraftImage();
    stepMenuWeaponStats();
    stepMenuWeaponLabels();
    return 0;
}

int (*menuPage2Steps[2])(void) = {initMenuPage2, stepMenuPage2};
