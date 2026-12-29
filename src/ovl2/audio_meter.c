#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
#include "ovl2/panel.h"

extern char *audioMeter;
extern int meterSounds[34][3];

/* The two packet banks share five marker orbits. */
typedef struct {
    SPRT left[2][108];
    SPRT right[2][108];
    DR_MODE sep0[2];
    DR_MODE sep1[2];
    SPRT mark[2][5];
    char pad22B8[0x2380 - 0x22B8];
    DR_MODE sep2[2];
    short xDivisor[5];
    short yDivisor[5];
    short angleStep[5];
    short frame;
    u8 selectedControl;
    u8 trackSelectionMode;
} Ovl2Meter;
#define OVL2_MT ((Ovl2Meter *)audioMeter)

void initAudioMeter(void)
{
    SPRT *pa;
    SPRT *pb;
    SPRT *pe;
    int i;
    int j;
    int k;

    audioMeter = (char *)allocResidentBytes(sizeof(Ovl2Meter));
    OVL2_MT->frame = 0;
    OVL2_MT->selectedControl = 2;
    OVL2_MT->trackSelectionMode = 0;
    setMenuStreamRequestTable(meterSounds);
    for (i = 0; i < 2; i++) {
        pa = OVL2_MT->left[i];
        pb = OVL2_MT->right[i];
        for (j = 0; j < 18; j++) {
            for (k = 0; k < 6; k++) {
                setSprt(pa);
                setSemiTrans(pa, 1);
                pa->r0 = 0x80;
                pa->g0 = 0x80;
                pa->b0 = 0x80;
                pa->x0 = j * 8 + 0x9C;
                pa->y0 = 0x15E - k * 0x10;
                pa->w = 8;
                pa->h = 0x10;
                if (k < 3) {
                    pa->u0 = 0xDC;
                    pa->v0 = 0x24;
                    pa->clut = 0xEDB;
                } else {
                    pa->u0 = 0xE4;
                    pa->v0 = 0x14;
                    pa->clut = 0xF1B;
                }
                pa++;
                pb->u0 = 0xEC;
                pb->v0 = 0x18;
                setSprt(pb);
                setSemiTrans(pb, 1);
                pb->r0 = 0x80;
                pb->g0 = 0x80;
                pb->b0 = 0x80;
                pb->x0 = j * 8 + 0x9C;
                pb->y0 = 0x15E - k * 0x10;
                pb->w = 8;
                pb->h = 0x10;
                pb->clut = 0xE9B;
                pb++;
            }
        }
        SetDrawMode(&OVL2_MT->sep0[i], 0, 0, 0x1D, 0);
        SetDrawMode(&OVL2_MT->sep1[i], 0, 0, 0x5D, 0);
    }
    for (i = 0; i < 2; i++) {
        pe = OVL2_MT->mark[i];
        for (k = 0; k < 5; k++) {
            setSprt(pe);
            setSemiTrans(pe, 1);
            pe->r0 = 0x80;
            pe->g0 = 0x80;
            pe->b0 = 0x80;
            pe->w = 0x4C;
            pe->h = 0x54;
            pe->u0 = 0;
            pe->v0 = 0;
            pe->clut = 0xD5B;
            pe++;
        }
        SetDrawMode(&OVL2_MT->sep2[i], 0, 0, 0x5D, 0);
    }
    OVL2_MT->xDivisor[0] = OVL2_MT->yDivisor[0] = 4;
    OVL2_MT->angleStep[0] = 32;
    OVL2_MT->xDivisor[1] = OVL2_MT->yDivisor[1] = 4;
    OVL2_MT->angleStep[1] = -48;
    OVL2_MT->xDivisor[2] = OVL2_MT->yDivisor[2] = 12;
    OVL2_MT->angleStep[2] = 56;
    OVL2_MT->xDivisor[3] = OVL2_MT->yDivisor[3] = 12;
    OVL2_MT->angleStep[3] = -24;
    OVL2_MT->xDivisor[4] = OVL2_MT->yDivisor[4] = 8;
    OVL2_MT->angleStep[4] = 64;
    resetDrawSlotOffset(2, 0x13);
    setActiveDrawSlotMask(2, 0x80000);
    resetDrawSlotOffset(0, 0xE);
    setActiveDrawSlotMask(0, 0x4001);
    uploadMenuTimBundle(menuGraphics[0x2A]);
    requestGameVoiceKeyOff(OVL2_GS->menuVoiceIndices[0]);
    requestGameVoiceKeyOff(OVL2_GS->menuVoiceIndices[1]);
    requestGameVoiceKeyOff(OVL2_GS->menuVoiceIndices[2]);
    requestGameVoiceKeyOff(OVL2_GS->menuVoiceIndices[3]);
    requestGameVoiceKeyOff(OVL2_GS->menuVoiceIndices[4]);
    panelMenuState[1]++;
}

extern const char *soundTrackNames[33];
extern int getCdRequestFlags(void);
extern int syncStreamQueue(int);

#define OVL2_SND menuSoundState
#define OT_DD1D0 (OVL2_GS->activeOrderingTable + 1)
#define CX20_DD1D0 (*(int *)(gameDisplayState + 0x20))

void stepAudioMeter(void)
{
    int sums[20];
    int sel;
    short *a;
    short *b;
    SPRT *left;
    SPRT *right;
    SPRT *m;
    short *q;
    int i;
    int j;
    int k;
    int t;
    short c, w, h;
    int n;
    int e;

    sel = 0;
    for (k = 17; k >= 0; k--)
        sums[k] = 0;
    a = readMenuCdChannelWindow(0);
    b = readMenuCdChannelWindow(1);
    left = OVL2_MT->left[OVL2_CX->displayBufferIndex];
    right = OVL2_MT->right[OVL2_CX->displayBufferIndex];
    n = 5;
    k = 0;
    for (i = 0; i < 100; i++) {
        j = i / n;
        sums[k] += abs(*a++);
        sums[k] += abs(*b++);
        if (i % n == n - 1) {
            sums[k] /= n * 2;
            sums[k] = sums[k] * 7 / 0x8000;
            if (j < 18)
                k++;
        }
    }
    for (i = 0; i < 18; i++) {
        for (k = 0; k < sums[i]; k++) {
            addPrim(OT_DD1D0, &left[i * 6 + k]);
        }
    }
    addPrim(OT_DD1D0, &OVL2_MT->sep0[OVL2_CX->displayBufferIndex]);
    for (i = 0; i < 18; i++) {
        for (k = 0; k < sums[i]; k++) {
            addPrim(OT_DD1D0, &right[i * 6 + k]);
        }
    }
    addPrim(OT_DD1D0, &OVL2_MT->sep1[OVL2_CX->displayBufferIndex]);
    m = OVL2_MT->mark[OVL2_CX->displayBufferIndex];
    measureMenuCdLevel();
    q = &m->y0;
    for (e = 0; e < 5; e++) {
        c = OVL2_MT->angleStep[e];
        w = OVL2_MT->xDivisor[e];
        h = OVL2_MT->yDivisor[e];
        q[-1] = rcos(OVL2_MT->frame * c) * 0x4C / w / 4096 + 0x25;
        q[0] = rsin(OVL2_MT->frame * c) * 0x54 / h / 4096 + 0x12E;
        q += 10;
        addPrim(OT_DD1D0, m);
        m++;
    }
    addPrim(OT_DD1D0, &OVL2_MT->sep2[OVL2_CX->displayBufferIndex]);
    if (OVL2_CX->pressedOrRepeat & 8) {
        switch (OVL2_MT->selectedControl) {
        case 1:
            OVL2_MT->selectedControl = 0;
            break;
        case 7:
            OVL2_MT->selectedControl = 2;
            break;
        default:
            OVL2_MT->selectedControl++;
            break;
        }
    }
    if (OVL2_CX->pressedOrRepeat & 4) {
        switch (OVL2_MT->selectedControl) {
        case 0:
            OVL2_MT->selectedControl = 1;
            break;
        case 2:
            OVL2_MT->selectedControl = 7;
            break;
        default:
            OVL2_MT->selectedControl--;
            break;
        }
    }
    if (OVL2_CX->pressedOrRepeat & 3) {
        switch (OVL2_MT->selectedControl) {
        case 0:
            OVL2_MT->selectedControl = 2;
            break;
        case 1:
            OVL2_MT->selectedControl = 4;
            break;
        case 2:
        case 3:
            OVL2_MT->selectedControl = 0;
            break;
        case 4:
        case 5:
        case 6:
        case 7:
            OVL2_MT->selectedControl = 1;
            break;
        }
    }
    if ((OVL2_CX->pressedOrRepeat & 0x10) && !(OVL2_CX->held & 0x20)) {
        switch (OVL2_MT->selectedControl) {
        case 0:
            if (OVL2_MT->trackSelectionMode == 0)
                OVL2_SND->requestedStreamIndex--;
            if (OVL2_MT->trackSelectionMode == 1)
                OVL2_SND->requestedStreamIndex = CX20_DD1D0 % 32;
            break;
        case 1:
            if (OVL2_MT->trackSelectionMode == 0)
                OVL2_SND->requestedStreamIndex++;
            if (OVL2_MT->trackSelectionMode == 1)
                OVL2_SND->requestedStreamIndex = CX20_DD1D0 % 32;
            break;
        case 2:
            OVL2_MT->trackSelectionMode = 0;
            break;
        case 3:
            OVL2_MT->trackSelectionMode = 1;
            break;
        case 4:
            sel = 1;
            break;
        case 5:
            sel = 3;
            break;
        case 6:
            sel = 2;
            break;
        case 7:
            initDrawSlotMotion(0, 1);
            panelMenuState[0] = 0;
            panelMenuState[1] = 0;
            requestStreamReset(0, 0);
            OVL2_GS->menuVoiceIndices[0] = playGameSample(0x5D);
            OVL2_GS->menuVoiceIndices[1] = playGameSample(0x5E);
            OVL2_GS->menuVoiceIndices[2] = playGameSample(0x5F);
            OVL2_GS->menuVoiceIndices[3] = playGameSample(0x60);
            OVL2_GS->menuVoiceIndices[4] = playGameSample(0x61);
            break;
        }
    }
    MENU_SELECTION_BYTES[1] = OVL2_MT->selectedControl;
    if (syncStreamQueue(1) == 0 && (OVL2_SND->streamFlags & 1)) {
        if (OVL2_MT->trackSelectionMode == 0)
            OVL2_SND->requestedStreamIndex++;
        if (OVL2_MT->trackSelectionMode == 1)
            OVL2_SND->requestedStreamIndex = CX20_DD1D0 % 32;
    }
    if (OVL2_SND->requestedStreamIndex < 0)
        OVL2_SND->requestedStreamIndex = 0x20;
    if (OVL2_SND->requestedStreamIndex > 0x20)
        OVL2_SND->requestedStreamIndex = 0;
    if (getCdRequestFlags() & 0x40000000)
        OVL2_SND->streamFlags |= 2;
    else
        OVL2_SND->streamFlags &= ~2;
    updateMenuStream(sel, OVL2_SND->requestedStreamIndex);
    t = getCdStreamTicks();
    selectOverlayFont(3);
    setOverlayTextBlend(2);
    setOverlayTextColor(0x80, 0x80, 0x80);
    setOverlayTextPosition(0x66, 0x90);
    printZeroFilledOverlayQuadText("%2d", OVL2_SND->requestedStreamIndex);
    setOverlayTextPosition(0x7C, 0x90);
    printOverlayQuadText(soundTrackNames[OVL2_SND->requestedStreamIndex]);
    selectOverlayFont(4);
    setOverlayTextBlend(2);
    setOverlayTextPosition(200, 0x18A);
    if (getCdRequestFlags() & 0x40000000) {
        if (CX20_DD1D0 % 60 / 30)
            printZeroFilledOverlayQuadText("%2d:%2d.%2d", t / 3600, t / 60 - t / 3600 * 60, t % 60 * 100 / 60);
    } else {
        printZeroFilledOverlayQuadText("%2d:%2d.%2d", t / 3600, t / 60 - t / 3600 * 60, t % 60 * 100 / 60);
    }
    if (!(getCdRequestFlags() & 0x2000000) || (getCdRequestFlags() & 0x40000000))
        OVL2_MT->frame++;
    if ((OVL2_CX->pressed & 0x20) && !(OVL2_CX->held & 0x5F)) {
        initDrawSlotMotion(0, 1);
        panelMenuState[0] = 0;
        panelMenuState[1] = 0;
        requestStreamReset(0, 0);
        /* This exit restarts only the first three voices. */
        OVL2_GS->menuVoiceIndices[0] = playGameSample(0x5D);
        OVL2_GS->menuVoiceIndices[1] = playGameSample(0x5E);
        OVL2_GS->menuVoiceIndices[2] = playGameSample(0x5F);
        OVL2_CX->pressed = 0;
    }
}
