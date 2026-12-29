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

/* Plain blocks keep the packed Y values in v0 on the PSX compiler.
 * Even a fully clipped quad consumes a packet, but skips the OT link. */
#define MENU_LEVEL_QUAD(ot, color, top, bottom) { \
    p[1] = (color) | 0x28000000; \
    p[2] = left | ((top) << 16); \
    p[3] = right | ((top) << 16); \
    p[4] = left | ((bottom) << 16); \
    p[5] = right | ((bottom) << 16); \
    if (left || right) { \
        p[0] = *(ot) | (5 << 24); \
        *(ot) = ((u_long)p << 8) >> 8; \
    } \
    p += 6; \
}

#define MENU_VOLUME_BAR(level, selected, top, bottom) { \
    width = (level) * 222 / 255; \
    start = offset + 56; \
    right = width + start; \
    if (right < 0) \
        right = 0; \
    left = width + start - 2; \
    if (left < 0) \
        left = 0; \
    MENU_LEVEL_QUAD(volume, 0x010101, top, bottom); \
    color = (selected) ? 0x178BCF : 0xD5E5E5; \
    left = offset + 56; \
    if (left < 0) \
        left = 0; \
    MENU_LEVEL_QUAD(volume, color, top, bottom); \
}

void drawMenuSoundLevels(int row)
{
    int offset = -(menuOptionSlides[1] * menuOptionSlides[1]);
    u_long *p = (u_long *)menuFrame->packet;
    u_long *volume = getMenuDrawTable();
    u_long *meter = volume;
    int left, right, color, width, start, meterEnd;

    volume += 5;
    meter += 2;
    if (GetODE()) {
        menuCdMeter = measureMenuCdLevel() * 14 / 10922 * 7;
        if (menuCdMeter > 98)
            menuCdMeter = 98;
    }
    left = offset + 50;
    if (left < 0)
        left = 0;
    meterEnd = 50 + menuCdMeter;
    right = offset + meterEnd;
    if (right < 0)
        right = 0;
    MENU_LEVEL_QUAD(meter, 0x178BCF, 189, 201);

    MENU_VOLUME_BAR(*menuVoiceVolume, row == 1, 194, 258);
    MENU_VOLUME_BAR(*menuCdVolume, row == 2, 268, 332);
    menuFrame->packet = (int)p;
}

#undef MENU_VOLUME_BAR
#undef MENU_LEVEL_QUAD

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
