#include "common.h"
#include "psyq/libgpu.h"
#include "ovl3/structs.h"

INCLUDE_RODATA("asm/jpn1/ovl3/nonmatchings/game_8011B328", D_800CBFEC);

INCLUDE_RODATA("asm/jpn1/ovl3/nonmatchings/game_8011B328", D_800CFBEC);

INCLUDE_RODATA("asm/jpn1/ovl3/nonmatchings/game_8011B328", D_800D37EC);

INCLUDE_RODATA("asm/jpn1/ovl3/nonmatchings/game_8011B328", D_800D73EC);

INCLUDE_RODATA("asm/jpn1/ovl3/nonmatchings/game_8011B328", D_800DAFEC);

INCLUDE_RODATA("asm/jpn1/ovl3/nonmatchings/game_8011B328", D_800E27EC);

INCLUDE_RODATA("asm/jpn1/ovl3/nonmatchings/game_8011B328", D_800EA00C);

INCLUDE_RODATA("asm/jpn1/ovl3/nonmatchings/game_8011B328", D_800F180C);

INCLUDE_RODATA("asm/jpn1/ovl3/nonmatchings/game_8011B328", D_800F900C);

INCLUDE_RODATA("asm/jpn1/ovl3/nonmatchings/game_8011B328", D_800F902C);

INCLUDE_RODATA("asm/jpn1/ovl3/nonmatchings/game_8011B328", D_8010082C);

INCLUDE_RODATA("asm/jpn1/ovl3/nonmatchings/game_8011B328", D_8010802C);

INCLUDE_RODATA("asm/jpn1/ovl3/nonmatchings/game_8011B328", D_8010F82C);

INCLUDE_RODATA("asm/jpn1/ovl3/nonmatchings/game_8011B328", D_8011702C);

INCLUDE_RODATA("asm/jpn1/ovl3/nonmatchings/game_8011B328", D_80117A4C);

INCLUDE_RODATA("asm/jpn1/ovl3/nonmatchings/game_8011B328", D_801181CC);

INCLUDE_RODATA("asm/jpn1/ovl3/nonmatchings/game_8011B328", D_801189CC);

INCLUDE_RODATA("asm/jpn1/ovl3/nonmatchings/game_8011B328", D_801191CC);

INCLUDE_RODATA("asm/jpn1/ovl3/nonmatchings/game_8011B328", D_801195CC);

void func_8011B328(St_8011B328 *s)
{
    int i;

    i = 0;
    s->width = 0x10;
    s->height = 0x18;
    s->c0C = 0x80;
    s->c0D = 0x80;
    s->c0E = 0x80;
    s->x = 0;
    s->y = 0;
    s->c0F = 0x60;
    s->leg = 0;
    s->lastPoint = 0;
    s->litPoints = 0;
    s->fading = 0;
    s->fadeStart = 0;
    s->f2E0 = 0;
    for (; i < 100; i++) {
        s->halfWidth[i] = 0;
        s->brightness[i] = 0;
    }
    s->elapsed = 0;
}

INCLUDE_RODATA("asm/jpn1/ovl3/nonmatchings/game_8011B328", D_80119FCC);

INCLUDE_RODATA("asm/jpn1/ovl3/nonmatchings/game_8011B328", D_8011B258);

INCLUDE_RODATA("asm/jpn1/ovl3/nonmatchings/game_8011B328", D_8011B274);

/* One record of the 339-entry table at 0x80119FCC. */
typedef struct {
    s16 f0;
    s16 f2;
    u16 f4;
    u16 f6;
    s16 f8;
    u8 fA;
    u8 fB;
    u8 fC;
    u8 fD;
} Unk80119FCC;

typedef struct { Unk80119FCC e[0x153]; } Unk80119FCC_All;
typedef struct { s16 v[13]; } Unk8011B258;

extern Unk80119FCC_All D_80119FCC;
extern Unk8011B258 D_8011B258;
extern Unk8011B258 D_8011B274;
extern int ovl3PaletteX, ovl3PaletteY;

void func_8011B39C(Ovl3Records *p)
{
    Unk80119FCC_All table = D_80119FCC;
    Unk8011B258 codesA = D_8011B258; /* FAKE(pad): retail copies this 13-entry table to the stack and never reads it */
    Unk8011B258 codesB = D_8011B274; /* FAKE(pad): copied to the stack and never read, like codesA */
    s32 i;

    p->firstPicture = 0;
    p->lastPicture = 0;
    for (i = 0; i < 0x153; i++) {
        p->x[i] = table.e[i].f0;
        p->y[i] = table.e[i].f2 + 0x2A8;
        p->w[i] = table.e[i].f4;
        p->h[i] = table.e[i].f6;
        p->u[i] = table.e[i].fA;
        p->v[i] = table.e[i].fC;
        p->clut = ((u16)ovl3PaletteY << 6) | ((ovl3PaletteX >> 4) & 0x3F);
        switch (table.e[i].f8) {
        case 0:
            p->tpage[i] = 0x27;
            break;
        case 1:
            p->tpage[i] = 0x2A;
            break;
        case 2:
            p->tpage[i] = 0x2B;
            break;
        case 3:
            p->tpage[i] = 0x2C;
            break;
        case 4:
            p->tpage[i] = 0x3B;
            break;
        case 5:
            p->tpage[i] = 0x37;
            break;
        case 6:
            p->tpage[i] = 0x3A;
            break;
        case 7:
            p->tpage[i] = 0x2D;
            break;
        case 8:
            p->tpage[i] = 0x2E;
            break;
        case 9:
            p->tpage[i] = 0x3C;
            break;
        case 10:
            p->tpage[i] = 0x2F;
            break;
        case 11:
            p->tpage[i] = 0x3D;
            break;
        case 12:
            p->tpage[i] = 0x3E;
            break;
        }
    }
    p->elapsed = 0;
}

/* Each coordinate is stored as a separate word. LoadImage measures widths
 * in 16-bit VRAM words, regardless of the image's pixel format. */
static int image0W = 32, image0H = 240, image0X = 480, image0Y = 0;
static int image1W = 32, image1H = 240, image1X = 480, image1Y = 256;
static int image2W = 32, image2H = 240, image2X = 672, image2Y = 0;
static int image3W = 32, image3H = 240, image3X = 672, image3Y = 256;
static int image4W = 64, image4H = 240, image4X = 704, image4Y = 0;
static int image5W = 64, image5H = 240, image5X = 768, image5Y = 0;
static int image6W = 64, image6H = 240, image6X = 704, image6Y = 256;
/* Second copy of the palette coordinates. No known reader. */
static int extraX = 320, extraY = 480;
static int image7W = 64, image7H = 240, image7X = 832, image7Y = 0;
static int image8W = 64, image8H = 240, image8X = 896, image8Y = 0;
int ovl3PaletteX = 320, ovl3PaletteY = 480;
static int image9W = 64, image9H = 240, image9X = 768, image9Y = 256;
static int image10W = 64, image10H = 240, image10X = 960, image10Y = 0;
static int image11W = 64, image11H = 240, image11X = 832, image11Y = 256;
static int image12W = 18, image12H = 72, image12X = 896, image12Y = 352;
static int image13W = 10, image13H = 96, image13X = 896, image13Y = 256;
static int image14W = 32, image14H = 32, image14X = 906, image14Y = 288;
static int image15W = 32, image15H = 32, image15X = 906, image15Y = 320;
static int image16W = 16, image16H = 32, image16X = 938, image16Y = 320;
static int image17W = 40, image17H = 32, image17X = 906, image17Y = 256;

extern RECT ovl3UploadRects[19];
extern u_long D_800CBFEC[];
extern u_long D_800CFBEC[];
extern u_long D_800D37EC[];
extern u_long D_800D73EC[];
extern u_long D_800DAFEC[];
extern u_long D_800E27EC[];
extern u_long D_800EA00C[];
extern u_long D_800F180C[];
extern u_long D_800F902C[];
extern u_long D_8010082C[];
extern u_long D_8010802C[];
extern u_long D_8010F82C[];
extern u_long D_8011702C[];
extern u_long D_80117A4C[];
extern u_long D_801181CC[];
extern u_long D_801189CC[];
extern u_long D_801191CC[];
extern u_long D_801195CC[];
extern u_long D_800F900C[];

#define UPLOAD_IMAGE(i, image, pixels) \
    (r[i].x = image##X, \
     r[i].y = image##Y, \
     r[i].w = image##W, \
     r[i].h = image##H, \
     LoadImage(&r[i], pixels))

void ovl3UploadImages(void)
{
    RECT *r = ovl3UploadRects;

    UPLOAD_IMAGE(0, image0, D_800CBFEC);
    UPLOAD_IMAGE(1, image1, D_800CFBEC);
    UPLOAD_IMAGE(2, image2, D_800D37EC);
    UPLOAD_IMAGE(3, image3, D_800D73EC);
    UPLOAD_IMAGE(4, image4, D_800DAFEC);
    UPLOAD_IMAGE(5, image5, D_800E27EC);
    UPLOAD_IMAGE(6, image6, D_800EA00C);
    UPLOAD_IMAGE(7, image7, D_800F180C);
    UPLOAD_IMAGE(8, image8, D_800F902C);
    UPLOAD_IMAGE(9, image9, D_8010082C);
    UPLOAD_IMAGE(10, image10, D_8010802C);
    UPLOAD_IMAGE(11, image11, D_8010F82C);
    DrawSync(0);

    UPLOAD_IMAGE(12, image12, D_8011702C);
    UPLOAD_IMAGE(13, image13, D_80117A4C);
    UPLOAD_IMAGE(14, image14, D_801181CC);
    UPLOAD_IMAGE(15, image15, D_801189CC);
    UPLOAD_IMAGE(16, image16, D_801191CC);
    UPLOAD_IMAGE(17, image17, D_801195CC);

    r[18].x = ovl3PaletteX;
    r[18].y = ovl3PaletteY;
    r[18].w = 16;
    r[18].h = 1;
    LoadImage(&r[18], D_800F900C);
    DrawSync(0);
}

#undef UPLOAD_IMAGE
