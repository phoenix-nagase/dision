#include "common.h"
#include "ovl2/variables.h"
#include "ovl2/international_menu.h"

extern int menuOptionOffset, menuOptionSlides[6];
extern void setMenuDrawValue(int, int);
extern void setMenuDrawOffset(int, int, int);
extern int playGameSample(int);

#define DISPLAY ((GameDisplayState *)gameDisplayState)

extern int menuSoundItems[2], menuSoundPhase, menuSoundRow, menuSoundMono, menuCdMeter;
extern u8 *menuAudioFlags, *menuVoiceVolume, *menuCdVolume;
extern u8 menuOldVoice, menuOldCd, menuOldMono;
extern u_long *getMenuDrawTable(void);
extern int measureMenuCdLevel(void);
extern void setMenuTrack(int);
extern void enableMenuTrack(void);
extern void resetMenuTrack(void);
extern void setStreamMono(int);
extern void applyStreamMix(void);

void resetMenuSoundItems(void)
{
    int items[] = {1, 2, 3, 4, 5, 6, 7, -1};
    int i;

    for (i = 0; items[i] != -1; i++)
        setMenuDrawValue(items[i], 2);
}

void highlightMenuSoundItems(void)
{
    if (menuSoundMono == 0) {
        if (menuSoundRow == 0)
            setMenuDrawValue(1, 4);
        else
            setMenuDrawValue(1, 1);
    } else {
        if (menuSoundRow == 0)
            setMenuDrawValue(2, 4);
        else
            setMenuDrawValue(2, 1);
    }
    if (menuSoundRow == 1)
        setMenuDrawValue(3, 4);
    else
        setMenuDrawValue(3, 1);
    if (menuSoundRow == 2)
        setMenuDrawValue(4, 4);
    else
        setMenuDrawValue(4, 1);
    setMenuDrawValue(7, 4);
}

extern void drawMenuSoundLevels(int);
INCLUDE_ASM(INTL_OVL2_ASM "/menu_sound", drawMenuSoundLevels);

int beginMenuSound(void)
{
    menuSoundPhase = 0;
    menuAudioFlags = &DISPLAY->audioFlags;
    menuSoundMono = *menuAudioFlags & 1;
    menuVoiceVolume = &DISPLAY->voiceVolume;
    menuCdVolume = &DISPLAY->cdVolume;
    /* Retail snapshots the low byte of the little-endian mode word. */
    menuOldMono = *(u8 *)&menuSoundMono;
    menuOldVoice = *menuVoiceVolume;
    menuOldCd = *menuCdVolume;
    menuSoundRow = 0;
    selectMenuDrawList(32);
    resetMenuSoundItems();
    highlightMenuSoundItems();
    menuOptionSlides[0] = 17;
    setMenuDrawOffset(menuSoundItems[0], -289, 0);
    menuOptionSlides[1] = 20;
    setMenuDrawOffset(menuSoundItems[1], -400, 0);
    menuOptionOffset = 17;
    setMenuDrawOffset(11, 289, 0);
#ifdef REGION_USA
    setMenuTrack(0x823);
#else
    setMenuTrack(0x81C);
#endif
    enableMenuTrack();
    return 2;
}

int chooseMenuSound(void)
{
    int repeat = DISPLAY->input.pressedOrRepeat;
    int pressed = DISPLAY->input.pressed;
    int held = DISPLAY->input.held;
    int i;

    switch (menuSoundPhase) {
    case 0:
        menuSoundPhase = 1;
        break;
    case 1:
        menuSoundPhase = 2;
        break;
    case 2:
        for (i = 0; i < 2; i++) {
            int t = --menuOptionSlides[i];
            if (t > 0)
                setMenuDrawOffset(menuSoundItems[i], -(t * t), 0);
            else
                setMenuDrawOffset(menuSoundItems[i], 0, 0);
        }
        if (menuOptionSlides[1] <= 0)
            menuSoundPhase = 3;
        menuOptionOffset--;
        if (menuOptionOffset > 0)
            setMenuDrawOffset(11, menuOptionOffset * menuOptionOffset, 0);
        else
            setMenuDrawOffset(11, 0, 0);
        drawMenuSoundLevels(menuSoundRow);
        break;
    case 3:
        resetMenuSoundItems();
        highlightMenuSoundItems();
        drawMenuSoundLevels(menuSoundRow);
        if (held & 1)
            setMenuDrawValue(5, 1);
        if (held & 2)
            setMenuDrawValue(6, 1);
        if (pressed & 16) {
            playGameSample(60);
            menuSoundPhase = 4;
        } else if (pressed & 32) {
            playGameSample(59);
            if (menuOldMono == 0) {
                *menuAudioFlags = 0;
                setStreamMono(0);
            } else {
                *menuAudioFlags |= 1;
                setStreamMono(1);
            }
            applyStreamMix();
            *menuVoiceVolume = menuOldVoice;
            *menuCdVolume = menuOldCd;
            menuSoundPhase = 4;
            return 0;
        } else if (repeat & 1) {
            playGameSample(61);
            if (--menuSoundRow < 0)
                menuSoundRow = 2;
        } else if (repeat & 2) {
            playGameSample(61);
            if (++menuSoundRow >= 3)
                menuSoundRow = 0;
        } else {
            switch (menuSoundRow) {
            case 0:
                if ((pressed & 8) && menuSoundMono != 1) {
                    playGameSample(46);
                    menuSoundMono = 1;
                    *menuAudioFlags |= 1;
                    setStreamMono(1);
                    applyStreamMix();
                    return 0;
                } else if ((pressed & 4) && menuSoundMono != 0) {
                    playGameSample(46);
                    menuSoundMono = 0;
                    *menuAudioFlags = 0;
                    setStreamMono(0);
                    applyStreamMix();
                    return 0;
                }
                break;
            case 1:
                if (repeat & 8) {
                    if (*menuVoiceVolume < 240) {
                        playGameSample(46);
                        *menuVoiceVolume += 16;
                    } else if (*menuVoiceVolume != 255) {
                        playGameSample(46);
                        *menuVoiceVolume = 255;
                    }
                } else if (repeat & 4) {
                    if (*menuVoiceVolume > 16) {
                        playGameSample(46);
                        *menuVoiceVolume -= 16;
                    } else if (*menuVoiceVolume != 0) {
                        playGameSample(46);
                        *menuVoiceVolume = 0;
                    }
                }
                break;
            case 2:
                if (repeat & 8) {
                    if (*menuCdVolume < 240) {
                        playGameSample(46);
                        *menuCdVolume += 16;
                    } else if (*menuCdVolume != 255) {
                        playGameSample(46);
                        *menuCdVolume = 255;
                    }
                } else if (repeat & 4) {
                    if (*menuCdVolume > 16) {
                        playGameSample(46);
                        *menuCdVolume -= 16;
                    } else if (*menuCdVolume != 0) {
                        playGameSample(46);
                        *menuCdVolume = 0;
                    }
                }
                return 0;
            }
        }
        break;
    case 4:
        for (i = 0; i < 2; i++) {
            int t = ++menuOptionSlides[i];
            if (t > 0)
                setMenuDrawOffset(menuSoundItems[i], -(t * t), 0);
            else
                setMenuDrawOffset(menuSoundItems[i], 0, 0);
        }
        if (menuOptionSlides[0] >= 17) {
            menuSoundPhase = 5;
            resetMenuTrack();
        }
        menuOptionOffset++;
        if (menuOptionOffset > 0)
            setMenuDrawOffset(11, menuOptionOffset * menuOptionOffset, 0);
        else
            setMenuDrawOffset(11, 0, 0);
        drawMenuSoundLevels(menuSoundRow);
        break;
    case 5:
        menuSoundPhase = 6;
        break;
    case 6:
        return 3;
    }
    return 0;
}

int menuSoundItems[2] = {2, 3};
