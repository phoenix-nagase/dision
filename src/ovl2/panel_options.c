#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/menu_banks.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
#include "ace3/offset_list.h"
#include "ovl2/panel.h"

extern u32 panelStreamRequest[3];
extern const char *recordMissionNames[61];
extern const char *recordGroupNames[6];
extern Ovl2List *resultsList;

void initSettingsMenu(void) {
    uploadMenuTimBundle(menuGraphics[40]);
    panelMenuState[1] = 1;
    resetDrawSlotOffset(2, 12);
    setActiveDrawSlotMask(0, 1);
    setActiveDrawSlotMask(2, 0x1000);
    panelMenuState[0x100] = 0;
    panelMenuState[0x101] = gameDisplayState[0x39A] & 1;
    panelMenuState[0x102] = (unsigned char)gameDisplayState[0x398];
    panelMenuState[0x103] = (unsigned char)gameDisplayState[0x399];
    panelMenuState[3] = 0;
    setDrawSelectionByte(5, panelMenuState[6]);
    setDrawSelectionByte(6, 0);
    setMenuRamp(1, 1, 0, 0x1E);
    setMenuStreamRequestTable(panelStreamRequest);
}

int stepSettingsMenuOpening(void)
{
    int s;

    if ((OVL2_CX->pressed & 0x10) && (OVL2_CX->held & 0x2F) == 0) {
        setMenuRamp(1, 2, 0x1E, 0x1E);
    }
    s = getMenuRampState(1);
    if (s == 2) {
        panelMenuState[1] = s;
    }
}

void handleSettingsMenuInput(void)
{
    if (OVL2_CX->pressedOrRepeat & 2) {
        if (panelMenuState[6] < 3) {
            panelMenuState[6] = panelMenuState[6] + 1;
        } else {
            panelMenuState[6] = 0;
        }
        playGameSample(0x3D);
    }
    if (OVL2_CX->pressedOrRepeat & 1) {
        unsigned char v = panelMenuState[6];
        if (v == 0) {
            panelMenuState[6] = 3;
        } else {
            panelMenuState[6] = v - 1;
        }
        playGameSample(0x3D);
    }
    if ((OVL2_CX->pressed & 0x10) && (OVL2_CX->held & 0x2F) == 0) {
        setMenuRamp(1, 3, -1, -1);
        panelMenuState[1] = 3;
        panelMenuState[3] = 1;
        playGameSample(0x3C);
        playGameSample(0x5B);
    }
    setDrawSelectionByte(5, panelMenuState[6]);
    setDrawSelectionByte(6, 0);
    if (OVL2_CX->held & 1) {
        setDrawSelectionByte(6, 1);
    }
    if (OVL2_CX->held & 2) {
        setDrawSelectionByte(6, 2);
    }
    if ((OVL2_CX->pressed & 0x20) && (OVL2_CX->held & 0x5F) == 0) {
        setMenuRamp(1, 3, -1, -1);
        panelMenuState[1] = 3;
        panelMenuState[3] = 2;
        playGameSample(0x3B);
        OVL2_CX->pressed = 0;
    }
}

void finishSettingsMenuSelection(void)
{
    if ((OVL2_CX->pressed & 0x10) && (OVL2_CX->held & 0x2F) == 0) {
        setMenuRamp(1, 0, 0, 0);
    }
    if (getMenuRampState(1) != 0) {
        return;
    }
    if (panelMenuState[3] == 1) {
        switch (panelMenuState[6]) {
        case 0:
            panelMenuState[1] = 4;
            resetDrawSlotOffset(2, 0xD);
            setActiveDrawSlotMask(2, 0x2000);
            requestGameVoiceKeyOff(OVL2_GS->menuVoiceIndices[0]);
            requestGameVoiceKeyOff(OVL2_GS->menuVoiceIndices[1]);
            requestGameVoiceKeyOff(OVL2_GS->menuVoiceIndices[2]);
            requestGameVoiceKeyOff(OVL2_GS->menuVoiceIndices[3]);
            requestGameVoiceKeyOff(OVL2_GS->menuVoiceIndices[4]);
            break;
        case 1:
            panelMenuState[1] = 5;
            resetDrawSlotOffset(2, 0xE);
            setActiveDrawSlotMask(2, 0x4000);
            break;
        case 2:
            panelMenuState[1] = 6;
            resetDrawSlotOffset(2, 0xF);
            setActiveDrawSlotMask(0, 0);
            setActiveDrawSlotMask(2, 0x8000);
            *(unsigned short *)(panelMenuState + 0x106) = (u16)displayControl->screenX;
            *(unsigned short *)(panelMenuState + 0x108) = (u16)displayControl->screenY;
            break;
        case 3:
            panelMenuState[1] = 7;
            break;
        }
    } else if (panelMenuState[3] == 2) {
        initDrawSlotMotion(0, 1);
        panelMenuState[0] = 0;
        panelMenuState[1] = 0;
    }
}

extern TILE *emitMenuTile(Ovl2PrimSrc2 *s, TILE *p, u_long *ot);
/* The mode record as the sound screen uses it: the cursor row and the saved settings at 0x100, the bar tile source at 0x12A. */
typedef struct { char pad0[0x100]; u8 row, mode, vol1, vol2; char pad104[0x26]; Ovl2PrimSrc2 ts; } Ovl2DdSnd;
#define OVL2_SN ((Ovl2DdSnd *)panelMenuState)
#define PAD_HELD (*(u32 *)(gameDisplayState + 0x128))
#define PAD_TRIG (*(u32 *)(gameDisplayState + 0x12C))
#define PAD_REP (*(u32 *)(gameDisplayState + 0x130))

void updatePanelSoundOptions(void)
{
    int ret;
    u8 *mode;
    u8 *vol1;
    u8 *vol2;
    int stereo;
    int n;

    ret = 1;
    mode = (u8 *)gameDisplayState + 0x39A;
    vol1 = (u8 *)gameDisplayState + 0x398;
    vol2 = (u8 *)gameDisplayState + 0x399;
    stereo = *mode & 1;
    if (stereo == 0) {
        setStreamMono(0);
        applyStreamMix();
        if (panelMenuState[0x100] == 0)
            setDrawSelectionByte(6, 0);
        else
            setDrawSelectionByte(6, 1);
    } else {
        setDrawSelectionByte(6, 2);
    }
    if (stereo == 1) {
        setStreamMono(1);
        applyStreamMix();
        if (panelMenuState[0x100] == 0)
            setDrawSelectionByte(7, 0);
        else
            setDrawSelectionByte(7, 1);
    } else {
        setDrawSelectionByte(7, 2);
    }
    setDrawSelectionByte(0x32, 0);

    OVL2_SN->ts.x0 = *vol1 * 0xDD / 0xFF + 0x37;
    OVL2_SN->ts.y0 = 0xC2;
    OVL2_SN->ts.r = OVL2_SN->ts.g = OVL2_SN->ts.b = 0;
    OVL2_SN->ts.x1 = 2;
    OVL2_SN->ts.y1 = 0x40;
    OVL2_SN->ts.abe = 0;
    OVL2_DD->packetCursor = emitMenuTile(&OVL2_SN->ts, OVL2_DD->packetCursor, OVL2_GS->activeOrderingTable + 2);
    OVL2_SN->ts.x0 = 0x38;
    OVL2_SN->ts.y0 = 0xC2;
    if (panelMenuState[0x100] == 1) {
        OVL2_SN->ts.r = 0xCF;
        OVL2_SN->ts.g = 0x8B;
        OVL2_SN->ts.b = 0x17;
        setDrawSelectionByte(0x32, 1);
    } else {
        OVL2_SN->ts.r = 0xE5;
        OVL2_SN->ts.g = 0xE5;
        OVL2_SN->ts.b = 0xD5;
    }
    OVL2_SN->ts.x1 = *vol1 * 0xDD / 0xFF;
    OVL2_SN->ts.y1 = 0x40;
    OVL2_DD->packetCursor = emitMenuTile(&OVL2_SN->ts, OVL2_DD->packetCursor, OVL2_GS->activeOrderingTable + 2);

    OVL2_SN->ts.x0 = *vol2 * 0xDD / 0xFF + 0x37;
    OVL2_SN->ts.y0 = 0x10C;
    OVL2_SN->ts.r = OVL2_SN->ts.g = OVL2_SN->ts.b = 0;
    OVL2_SN->ts.x1 = 2;
    OVL2_SN->ts.y1 = 0x40;
    OVL2_DD->packetCursor = emitMenuTile(&OVL2_SN->ts, OVL2_DD->packetCursor, OVL2_GS->activeOrderingTable + 2);
    OVL2_SN->ts.x0 = 0x38;
    OVL2_SN->ts.y0 = 0x10C;
    if (panelMenuState[0x100] == 2) {
        OVL2_SN->ts.r = 0xCF;
        OVL2_SN->ts.g = 0x8B;
        OVL2_SN->ts.b = 0x17;
        setDrawSelectionByte(0x32, 2);
    } else {
        OVL2_SN->ts.r = 0xE5;
        OVL2_SN->ts.g = 0xE5;
        OVL2_SN->ts.b = 0xD5;
    }
    OVL2_SN->ts.x1 = (u32)*vol2 * 0xDD / 0xFF;
    OVL2_SN->ts.y1 = 0x40;
    OVL2_DD->packetCursor = emitMenuTile(&OVL2_SN->ts, OVL2_DD->packetCursor, OVL2_GS->activeOrderingTable + 2);

    n = measureMenuCdLevel();
    n = n * 0xF / 0x7FFF;
    OVL2_SN->ts.x0 = 0x32;
    OVL2_SN->ts.y0 = 0xBD;
    OVL2_SN->ts.x1 = n * 7;
    OVL2_SN->ts.y1 = 0xC;
    OVL2_SN->ts.r = 0xCF;
    OVL2_SN->ts.g = 0x8B;
    OVL2_SN->ts.b = 0x17;
    OVL2_DD->packetCursor = emitMenuTile(&OVL2_SN->ts, OVL2_DD->packetCursor, OVL2_GS->activeOrderingTable + 1);

    if (PAD_REP & 2) {
        if (panelMenuState[0x100] < 2)
            panelMenuState[0x100]++;
        else
            panelMenuState[0x100] = 0;
        playGameSample(0x3D);
    }
    if (PAD_REP & 1) {
        if (panelMenuState[0x100] != 0)
            panelMenuState[0x100]--;
        else
            panelMenuState[0x100] = 2;
        playGameSample(0x3D);
    }
    setDrawSelectionByte(5, 0);
    if (PAD_HELD & 1)
        setDrawSelectionByte(5, 1);
    else if (PAD_HELD & 2)
        setDrawSelectionByte(5, 2);

    if (PAD_REP & 8) {
        if (panelMenuState[0x100] == 0) {
            if (stereo == 0)
                *mode |= 1;
            else
                *mode = 0;
            playGameSample(0x3D);
        } else if (panelMenuState[0x100] == 1) {
            if (*vol1 < 0xF0) {
                *vol1 += 0x10;
                playGameSample(0x2E);
            } else if (*vol1 != 0xFF) {
                *vol1 = 0xFF;
                playGameSample(0x2E);
            }
        } else if (panelMenuState[0x100] == 2) {
            if (*vol2 < 0xF0) {
                *vol2 += 0x10;
                playGameSample(0x2E);
            } else if (*vol2 != 0xFF) {
                *vol2 = 0xFF;
                playGameSample(0x2E);
            }
        }
    }
    if (PAD_REP & 4) {
        if (panelMenuState[0x100] == 0) {
            if (stereo == 0)
                *mode |= 1;
            else
                *mode = 0;
            playGameSample(0x3D);
        } else if (panelMenuState[0x100] == 1) {
            if (*vol1 > 0x10) {
                *vol1 -= 0x10;
                playGameSample(0x2E);
            } else if (*vol1 != 0) {
                *vol1 = 0;
                playGameSample(0x2E);
            }
        } else if (panelMenuState[0x100] == 2) {
            if (*vol2 > 0x10) {
                *vol2 -= 0x10;
                playGameSample(0x2E);
            } else if (*vol2 != 0) {
                *vol2 = 0;
                playGameSample(0x2E);
            }
        }
    }

    if ((PAD_TRIG & 0x10) && !(PAD_HELD & 0x2F)) {
        panelMenuState[0x101] = gameDisplayState[0x39A] & 1;
        panelMenuState[0x102] = gameDisplayState[0x398];
        panelMenuState[0x103] = gameDisplayState[0x399];
        setMenuRamp(1, 1, 0, 0x1E);
        panelMenuState[1] = 1;
        setActiveDrawSlotMask(2, 0x1000);
        playGameSample(0x3C);
        setDrawSelectionByte(5, panelMenuState[6]);
        setDrawSelectionByte(6, 0);
        OVL2_GS->menuVoiceIndices[0] = playGameSample(0x5D);
        OVL2_GS->menuVoiceIndices[1] = playGameSample(0x5E);
        OVL2_GS->menuVoiceIndices[2] = playGameSample(0x5F);
        OVL2_GS->menuVoiceIndices[3] = playGameSample(0x60);
        OVL2_GS->menuVoiceIndices[4] = playGameSample(0x61);
        ret = 3;
    }
    if ((PAD_TRIG & 0x20) && !(PAD_HELD & 0x5F)) {
        if (panelMenuState[0x101] == 1)
            gameDisplayState[0x39A] |= 1;
        else
            gameDisplayState[0x39A] &= ~1;
        gameDisplayState[0x398] = panelMenuState[0x102];
        gameDisplayState[0x399] = panelMenuState[0x103];
        setMenuRamp(1, 1, 0, 0x1E);
        panelMenuState[1] = 1;
        setActiveDrawSlotMask(2, 0x1000);
        playGameSample(0x3B);
        setDrawSelectionByte(5, panelMenuState[6]);
        setDrawSelectionByte(6, 0);
        OVL2_GS->menuVoiceIndices[0] = playGameSample(0x5D);
        OVL2_GS->menuVoiceIndices[1] = playGameSample(0x5E);
        OVL2_GS->menuVoiceIndices[2] = playGameSample(0x5F);
        OVL2_GS->menuVoiceIndices[3] = playGameSample(0x60);
        OVL2_GS->menuVoiceIndices[4] = playGameSample(0x61);
        ret = 3;
    }
    updateMenuStream(ret, 0);
}

/* Four opaque black-to-color ramps use the same top and bottom Y coordinates. */
void drawColorRamps(void)
{
    if (OVL2_CX->pressed & 0x30) {
        setMenuRamp(1, 1, 0, 0x1E);
        panelMenuState[1] = 1;
        setActiveDrawSlotMask(2, 0x1000);
        playGameSample(0x3B);
    }
    OVL2_DD->gradient.abe = 0;
    OVL2_DD->gradient.x0 = 0x3C;
    OVL2_DD->gradient.y0 = 0x98;
    OVL2_DD->gradient.x1 = 0x41;
    OVL2_DD->gradient.y1 = 0x98;
    OVL2_DD->gradient.x2 = 0x3C;
    OVL2_DD->gradient.y2 = 0x140;
    OVL2_DD->gradient.x3 = 0x41;
    OVL2_DD->gradient.y3 = 0x140;
    OVL2_DD->gradient.r0 = 0;
    OVL2_DD->gradient.g0 = 0;
    OVL2_DD->gradient.b0 = 0;
    OVL2_DD->gradient.r1 = 0;
    OVL2_DD->gradient.g1 = 0;
    OVL2_DD->gradient.b1 = 0;
    OVL2_DD->gradient.r2 = 0xFF;
    OVL2_DD->gradient.g2 = 0;
    OVL2_DD->gradient.b2 = 0;
    OVL2_DD->gradient.r3 = 0xFF;
    OVL2_DD->gradient.g3 = 0;
    OVL2_DD->gradient.b3 = 0;
    OVL2_DD->packetCursor = emitMenuGouraudQuad(&OVL2_DD->gradient, OVL2_DD->packetCursor, OVL2_GS->activeOrderingTable + 1);

    OVL2_DD->gradient.x0 = 0x48;
    OVL2_DD->gradient.y0 = 0x98;
    OVL2_DD->gradient.x1 = 0x4D;
    OVL2_DD->gradient.y1 = 0x98;
    OVL2_DD->gradient.x2 = 0x48;
    OVL2_DD->gradient.y2 = 0x140;
    OVL2_DD->gradient.x3 = 0x4D;
    OVL2_DD->gradient.y3 = 0x140;
    OVL2_DD->gradient.r2 = 0;
    OVL2_DD->gradient.g2 = 0xFF;
    OVL2_DD->gradient.b2 = 0;
    OVL2_DD->gradient.r3 = 0;
    OVL2_DD->gradient.g3 = 0xFF;
    OVL2_DD->gradient.b3 = 0;
    OVL2_DD->packetCursor = emitMenuGouraudQuad(&OVL2_DD->gradient, OVL2_DD->packetCursor, OVL2_GS->activeOrderingTable + 1);

    OVL2_DD->gradient.x0 = 0x53;
    OVL2_DD->gradient.y0 = 0x98;
    OVL2_DD->gradient.x1 = 0x58;
    OVL2_DD->gradient.y1 = 0x98;
    OVL2_DD->gradient.x2 = 0x53;
    OVL2_DD->gradient.y2 = 0x140;
    OVL2_DD->gradient.x3 = 0x58;
    OVL2_DD->gradient.y3 = 0x140;
    OVL2_DD->gradient.r2 = 0;
    OVL2_DD->gradient.g2 = 0;
    OVL2_DD->gradient.b2 = 0xFF;
    OVL2_DD->gradient.r3 = 0;
    OVL2_DD->gradient.g3 = 0;
    OVL2_DD->gradient.b3 = 0xFF;
    OVL2_DD->packetCursor = emitMenuGouraudQuad(&OVL2_DD->gradient, OVL2_DD->packetCursor, OVL2_GS->activeOrderingTable + 1);

    OVL2_DD->gradient.x0 = 0x63;
    OVL2_DD->gradient.y0 = 0x98;
    OVL2_DD->gradient.x1 = 0x68;
    OVL2_DD->gradient.y1 = 0x98;
    OVL2_DD->gradient.x2 = 0x63;
    OVL2_DD->gradient.y2 = 0x140;
    OVL2_DD->gradient.x3 = 0x68;
    OVL2_DD->gradient.y3 = 0x140;
    OVL2_DD->gradient.r2 = 0xFF;
    OVL2_DD->gradient.g2 = 0xFF;
    OVL2_DD->gradient.b2 = 0xFF;
    OVL2_DD->gradient.r3 = 0xFF;
    OVL2_DD->gradient.g3 = 0xFF;
    OVL2_DD->gradient.b3 = 0xFF;
    OVL2_DD->packetCursor = emitMenuGouraudQuad(&OVL2_DD->gradient, OVL2_DD->packetCursor, OVL2_GS->activeOrderingTable + 1);
}

/* PROTO: integer result for retail branch scheduling. Callers must ignore fallthrough. */
int updatePanelScreenPosition(void)
{
    int played;

    played = 0;
    if ((OVL2_CX->pressedOrRepeat & 8) && displayControl->screenX < 0xC) {
        displayControl->screenX++;
        setDrawSelectionByte(7, 1);
        playGameSample(0x2E);
        played = 1;
    } else {
        setDrawSelectionByte(7, 0);
    }
    if ((OVL2_CX->pressedOrRepeat & 4) && displayControl->screenX >= -0xB) {
        displayControl->screenX--;
        setDrawSelectionByte(9, 1);
        if (!played) {
            playGameSample(0x2E);
        }
        played = 1;
    } else {
        setDrawSelectionByte(9, 0);
    }
    if ((OVL2_CX->pressedOrRepeat & 2) && displayControl->screenY < 8) {
        displayControl->screenY++;
        setDrawSelectionByte(8, 1);
        if (!played) {
            playGameSample(0x2E);
        }
        played = 1;
    } else {
        setDrawSelectionByte(8, 0);
    }
    if ((OVL2_CX->pressedOrRepeat & 1) && displayControl->screenY > 0) {
        displayControl->screenY--;
        setDrawSelectionByte(6, 1);
        if (!played) {
            playGameSample(0x2E);
        }
        played = 1;
    } else {
        setDrawSelectionByte(6, 0);
    }
    if (GetODE() != 0) {
        displayControl->requestFlags |= 2;
    }
    if ((OVL2_CX->pressed & 0x10) && (OVL2_CX->held & 0x2F) == 0) {
        setMenuRamp(1, 1, 0, 0x1E);
        panelMenuState[1] = 1;
        setActiveDrawSlotMask(0, 3);
        setActiveDrawSlotMask(2, 0x1000);
        displayControl->requestFlags |= 2;
        playGameSample(0x3C);
    } else if ((OVL2_CX->pressed & 0x20) && (OVL2_CX->held & 0x5F) == 0) {
        displayControl->screenX = OVL2_DD->savedScreenX;
        displayControl->screenY = OVL2_DD->savedScreenY;
        setMenuRamp(1, 1, 0, 0x1E);
        panelMenuState[1] = 1;
        setActiveDrawSlotMask(0, 3);
        setActiveDrawSlotMask(2, 0x1000);
        displayControl->requestFlags |= 2;
        playGameSample(0x3B);
        OVL2_CX->pressed = 0;
    } else {
        if (OVL2_CX->deviceKind & 0x10) {
            if (OVL2_CX->rawAxes[3] > 0x80) {
                displayControl->screenX = -2;
                displayControl->screenY = 0;
            }
        }
        if (!(OVL2_CX->deviceKind & 0x10)) {
            if (((GameDisplayState *)gameDisplayState)->padInput[0].pressed & 0x1000) {
                displayControl->screenX = -2;
                displayControl->screenY = 0;
                playGameSample(0x30);
            }
        }
    }
}

int initOptionMenu(unsigned char *p)
{
    int flags;
    int t;

    if (((GameDisplayState *)gameDisplayState)->inputPanelEnabled == 1) {
        p[0] = 0;
    } else {
        p[0] = 1;
    }
    flags = ((GameDisplayState *)gameDisplayState)->input.flags;
    if (flags & 1) {
        if (flags & 2) {
            p[1] = 0;
        } else {
            p[1] = 1;
        }
    } else {
        p[1] = 2;
    }

    /* Other stored values leave the previous choice in place. */
    t = ((GameDisplayState *)gameDisplayState)->radarMapDisabled;
    if (t == 0) {
        p[2] = 0;
    } else if (t == 1) {
        p[2] = t;
    }
    p[3] = 0;
    resetDrawSlotOffset(2, 0x10);
    setActiveDrawSlotMask(2, 0x10000);

    t = p[3];
    if (t == 0) {
        OVL2_DC0->selection->view.options.highlight = p[0];
    } else if (t == 1) {
        OVL2_DC0->selection->view.options.highlight = p[1] + 2;
    } else if (t == 2) {
        OVL2_DC0->selection->view.options.highlight = p[2] + 5;
    }
    OVL2_DC0->selection->view.options.direction = 0;
    OVL2_DC0->selection->view.options.inputPanel = p[0];
    OVL2_DC0->selection->view.options.padEffect = p[1];
    OVL2_DC0->selection->view.options.radarMap = p[2];
    t = p[3];
    {
        /* FAKE(var): GCC 2.8.1 reuses a0 for the final row store once p is dead. */
        register MenuDrawSelection *sel __asm__("$4") = OVL2_DC0->selection;
        sel->view.options.row = t;
    }
    return 1;
}

int handleOptionMenuInput(unsigned char *p)
{
    int pad;
    int t;

    pad = OVL2_CX->pressedOrRepeat;
    if (pad & 0xF) {
        playGameSample(0x3D);
        if (pad & 2) {
            p[3] = (p[3] + 1) % 3;
        }
        if (pad & 1) {
            p[3] = (p[3] + 2) % 3;
        }
        if (pad & 0xC) {
            switch (p[3]) {
            case 0:
                p[0] ^= 1;
                break;
            case 1:
                t = p[1];
                if (pad & 8) {
                    t += 1;
                } else {
                    t += 2;
                }
                t %= 3;
                p[1] = t;
                break;
            case 2:
                p[2] = p[2] == 0;
                break;
            }
        }
    }
    if ((OVL2_CX->pressed & 0x10) && (OVL2_CX->held & 0x2F) == 0) {
        playGameSample(0x3C);
        return 1;
    }
    if ((OVL2_CX->pressed & 0x20) && (OVL2_CX->held & 0x5F) == 0) {
        playGameSample(0x3B);
        OVL2_CX->pressed = 0;
        return 2;
    }
    if (p[3] == 0) {
        OVL2_DC0->selection->view.options.highlight = p[0];
    } else if (p[3] == 1) {
        OVL2_DC0->selection->view.options.highlight = p[1] + 2;
    } else if (p[3] == 2) {
        OVL2_DC0->selection->view.options.highlight = p[2] + 5;
    }
    if (OVL2_CX->held & 1) {
        OVL2_DC0->selection->view.options.direction = 1;
    } else if (OVL2_CX->held & 2) {
        OVL2_DC0->selection->view.options.direction = 2;
    } else {
        OVL2_DC0->selection->view.options.direction = 0;
    }
    OVL2_DC0->selection->view.options.inputPanel = p[0];
    OVL2_DC0->selection->view.options.padEffect = p[1];
    OVL2_DC0->selection->view.options.radarMap = p[2];
    OVL2_DC0->selection->view.options.row = p[3];
    return 0;
}

int applyOptionMenuValues(unsigned char *a)
{
    int c;

    if (a[0] == 0) {
        ((GameDisplayState *)gameDisplayState)->inputPanelEnabled = 1;
    } else {
        ((GameDisplayState *)gameDisplayState)->inputPanelEnabled = 0;
    }

    if (a[1] == 2) {
        int *p = &((GameDisplayState *)gameDisplayState)->input.flags;
        *p = *p & -4;
    } else if (a[1] == 1) {
        int *p = &((GameDisplayState *)gameDisplayState)->input.flags;
        *p = (*p | 1) & -3;
    } else if (a[1] == 0) {
        int *p = &((GameDisplayState *)gameDisplayState)->input.flags;
        *p = *p | 3;
    }

    c = a[2];
    if (c == 0) {
        ((GameDisplayState *)gameDisplayState)->radarMapDisabled = 0;
    } else if (c == 1) {
        ((GameDisplayState *)gameDisplayState)->radarMapDisabled = c;
    }

    return 2;
}

extern int (*optionMenuSteps[3])(u8 *);

void stepOptionMenu(void)
{
    Ovl2Dd *p;
    int r;

    r = optionMenuSteps[OVL2_DD->optionMenuStep](OVL2_DD->options);
    if (r == 1)
        OVL2_DD->optionMenuStep++;
    if (r == 2) {
        p = OVL2_DD;
        p->optionsDone = 1;
        p->optionMenuStep = 0;
        setMenuRamp(1, 1, 0, 30);
        setActiveDrawSlotMask(2, 0x1000);
    }
}

void initResultsList(void)
{
    int i;
    int *r;
    MenuRecordBlock *records = &((GameDisplayState *)gameDisplayState)->menuRecordBlock;

    r = (int *)relocateOffsetList((void *)(menuGraphics[10] = displayScene->streamReadSlot));
    uploadMenuTimBundle(r[1]);
    uploadMenuTimBundle(*(int *)(menuGraphics[6] + 0x18));
    setResidentArenaCursor(r[1]);
    menuGraphics[0x77] = (int)relocateOffsetList((void *)r[0]);
    resultsList = (Ovl2List *)allocResidentBytes(sizeof(Ovl2List));
    resultsList->missionCount = 0;
    for (i = 0; i < 0x3B; i++) {
        if (((GameDisplayState *)gameDisplayState)->menuRecordBlock.lastRank[i] != 0) {
            resultsList->missionSlots[resultsList->missionCount] = i;
            resultsList->missionCount++;
        }
    }
    resultsList->missionSlots[resultsList->missionCount] = (u8)((GameDisplayState *)gameDisplayState)->missionSlot;
    resultsList->missionCount++;
    resultsList->stageEntryCount = 0;
    for (i = 0; i < 0x40; i++) {
        if (records->stageEntryFlags[i] == 1) {
            resultsList->stageEntryCount++;
        }
    }
    resultsList->stageOptionCount = 0;
    for (i = 0; i < 0x10; i++) {
        if (records->stageOptionFlags[i] == 1) {
            resultsList->stageOptionCount++;
        }
    }
    resultsList->selectedIndex = resultsList->missionCount - 1;
    uploadMenuTimAt(*(int *)(menuGraphics[0x77] + selectMenuStageGroup(resultsList->missionSlots[resultsList->selectedIndex]) * 4), 0x3C0, 0x100, 0x300, 1);
    panelMenuState[1] += 1;
    resetDrawSlotOffset(2, 0x11);
    resetDrawSlotOffset(2, 0x12);
    setActiveDrawSlotMask(2, 0x60000);

    ((MenuDrawSelection *)MENU_SELECTION_BYTES)->view.results.lastRank = ((GameDisplayState *)gameDisplayState)->menuRecordBlock.lastRank[resultsList->missionSlots[resultsList->selectedIndex]];
    ((MenuDrawSelection *)menuGridState[0x17])->view.results.difficulty = (u8)((GameDisplayState *)gameDisplayState)->difficulty;
    ((MenuDrawSelection *)menuGridState[0x17])->view.results.selectedSaveSlot = ((GameDisplayState *)gameDisplayState)->menuRecordBlock.selectedSaveSlot;
}

void stepResultsList(void)
{
    MenuRecordBlock *r;
    int code;
    int k;
    int m;
    int t;

    r = (MenuRecordBlock *)(gameDisplayState + 0x95C);
    code = selectMenuStageGroup(resultsList->missionSlots[resultsList->selectedIndex]);
    selectOverlayFont(4);
    setOverlayTextBlend(2);
    setOverlayTextColor(0x80, 0x80, 0x80);
    setOverlayTextPosition(0x1D, 0x41);
    printOverlayQuadText((((GameDisplayState *)gameDisplayState)->playerName));
    setOverlayTextBlend(-1);
    selectOverlayFont(8);
    k = resultsList->missionSlots[resultsList->selectedIndex];
    if (((GameDisplayState *)gameDisplayState)->difficulty == 0) {
        t = r->bestFrames[0][k];
    } else if (((GameDisplayState *)gameDisplayState)->difficulty == 1) {
        t = r->bestFrames[1][k];
    } else if (((GameDisplayState *)gameDisplayState)->difficulty == 2) {
        t = r->bestFrames[2][k];
    }
    if (t < 0) {
        t = 0;
    }
    if (t > 107999999) {
        t = 107999999;
    }
    setOverlayTextPosition(0xEA, 0x98);
    printZeroFilledOverlayQuadText("%2d:%2d;%2d", t / 1800, t / 30 - t / 1800 * 60, t % 30 * 100 / 30);
    selectOverlayFont(3);
    setOverlayTextBlend(2);
    setOverlayTextPosition(0xB4, 0x6E);
    printOverlayQuadText("%d\n", r->totalDebriefEvents);
    setOverlayTextPosition(0xB4, 0x80);
    printOverlayQuadText("%d\n", r->totalCrashes);
    setOverlayTextPosition(0xB4, 0x93);
    printOverlayQuadText("%d/%d\n", resultsList->stageEntryCount, 0x14);
    setOverlayTextPosition(0xB4, 0xA7);
    printOverlayQuadText("%d/%d\n", resultsList->stageOptionCount, 0xD);
    setOverlayTextPosition(0x91, 0xD7);
    printOverlayQuadText(recordMissionNames[resultsList->missionSlots[resultsList->selectedIndex]]);
    setOverlayTextPosition(0x5E, 0xFD);
    printOverlayQuadText(recordGroupNames[code]);
    setOverlayTextBlend(1);
    setOverlayTextPosition(0xFD, 0xFB);
    t = r->lastFrames[resultsList->missionSlots[resultsList->selectedIndex]];
    printZeroFilledOverlayQuadText("%2d:%2d.%2d\n", t / 1800, t / 30 - t / 1800 * 60, t % 30 * 100 / 30);
    setOverlayTextPosition(0xAF, 0x11A);
    printOverlayQuadText("%d\n", r->lastDebriefEventCount[resultsList->missionSlots[resultsList->selectedIndex]]);
    setOverlayTextPosition(0xAF, 0x12F);
    printOverlayQuadText("%d\n", r->missionCrashes[resultsList->missionSlots[resultsList->selectedIndex]]);
    selectOverlayFont(8);
    setOverlayTextBlend(2);
    setOverlayTextPosition(0x91, 0x167);
    t = r->totalMissionFrames;
    if (t < 0) {
        t = 0;
    }
    if (t > 107999999) {
        t = 107999999;
    }
    printZeroFilledOverlayQuadText("%3d:%2d:%2d", t / 108000, t / 1800 - t / 108000 * 60, t / 30 - t / 1800 * 60);
    ((MenuDrawSelection *)MENU_SELECTION_BYTES)->view.results.lastRank = r->lastRank[resultsList->missionSlots[resultsList->selectedIndex]];
    ((MenuDrawSelection *)MENU_SELECTION_BYTES)->view.results.difficulty = ((GameDisplayState *)gameDisplayState)->difficulty;
    ((MenuDrawSelection *)MENU_SELECTION_BYTES)->view.results.selectedSaveSlot = r->selectedSaveSlot;
    m = (resultsList->selectedIndex < resultsList->missionCount - 1) << 1;
    if (resultsList->selectedIndex != 0) {
        m |= 1;
    }
    setDrawSelectionByte(0x31, m);
    ((MenuDrawSelection *)MENU_SELECTION_BYTES)->view.results.movement = 0;
    if (OVL2_CX->pressedOrRepeat & 8) {
        if (resultsList->selectedIndex < resultsList->missionCount - 1) {
            resultsList->selectedIndex++;
            playGameSample(0x3D);
            ((MenuDrawSelection *)MENU_SELECTION_BYTES)->view.results.movement = 1;
            code = selectMenuStageGroup(resultsList->missionSlots[resultsList->selectedIndex]);
            uploadMenuTimAt(((int *)menuGraphics[0x77])[code], 0x3C0, 0x100, 0x300, 1);
        }
    } else if (OVL2_CX->pressedOrRepeat & 4) {
        if (resultsList->selectedIndex != 0) {
            resultsList->selectedIndex--;
            playGameSample(0x3D);
            ((MenuDrawSelection *)MENU_SELECTION_BYTES)->view.results.movement = 2;
            code = selectMenuStageGroup(resultsList->missionSlots[resultsList->selectedIndex]);
            uploadMenuTimAt(((int *)menuGraphics[0x77])[code], 0x3C0, 0x100, 0x300, 1);
        }
    } else if ((OVL2_CX->pressed & 0x20) && (OVL2_CX->held & 0x5F) == 0) {
        initDrawSlotMotion(0, 1);
        panelMenuState[0] = 0;
        panelMenuState[1] = 0;
        setResidentArenaCursor(menuGraphics[0xA]);
        playGameSample(0x3B);
        OVL2_CX->pressed = 0;
    }
    ((MenuDrawSelection *)MENU_SELECTION_BYTES)->view.results.selectedSaveSlot = OVL2_CX->selectedSaveSlot;
}

void beginPanelSaveMenu(void)
{
    Ovl2Gs *g;

    panelMenuState[1] = panelMenuState[1] + 1;
    g = OVL2_GS;
    g->records[0][15].phase = 1;
    g->viewerBank = 6;
    g->menuStep = 0;
    if (OVL2_CX->menuModeFlags & 0x10) {
        g->saveMenuReturnMode = 3;
    } else {
        g->saveMenuReturnMode = 1;
    }
    setActiveDrawSlotMask(0, 0x8000);
}

void stepPanelSaveMenu(void)
{
    menuBank6.dispatch[OVL2_GS->menuStep]();
    if (OVL2_GS->viewerBank == 7) {
        setActiveDrawSlotMask(1, 0);
        OVL2_GS->viewerBank = 0;
        panelMenuState[1] = panelMenuState[1] + 1;
        setMenuRamp(1, 1, 0, 0x1E);
        requestSaveMenuTrailStop();
    }
}

void fadePanelBackFromSaveMenu(void)
{
    int v;
    unsigned char *p;

    v = getMenuRampValue(1);
    if (getMenuRampState(1) == 2) {
        initDrawSlotMotion(0, 1);
        reverseDrawSlotMotion(0, 0xF);
        startMenuTrail();
        p = panelMenuState;
        p[1] = p[1] + 1;
        setMenuRamp(1, 1, 0, 0x19);
    } else {
        displayControl->clearR = (v * 143) / 29;
        displayControl->clearG = (v * 135) / 29;
        displayControl->clearB = (v * 83) / 29;
        displayControl->requestFlags |= 8;
    }
}

int finishPanelSaveReturn(void)
{
    if (getMenuRampState(1) == 2) {
        panelMenuState[0] = 0;
        panelMenuState[1] = 0;
    }
}
