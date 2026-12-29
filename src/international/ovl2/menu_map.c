#include "common.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
#include "ovl2/international_menu.h"
#include "ovl2/international_menu_page1.h"
#include "psyq/inline_c.h"
#include "psyq/string.h"

extern void doubleMenuMatrixY(MATRIX *);
extern int sprintf(char *, const char *, ...);
extern int drawMenuText(int, char *, u_long *, int, int, int, int);

extern void setMenuDrawOffset(int, int, int);
extern void getMenuDrawOffset(int, short *, short *);
#define PAGE menuPage1

int stepMenuMapItems(void)
{
    int i, dx, dz;

    for (i = 0; i < 32; i++) {
        MenuPageItem *item = &PAGE->items[i];
        if (item->command == 2 && item->remaining > 0) {
            dx = item->speed * rsin(item->yaw) / 4096;
            dz = item->speed * rcos(item->yaw) / 4096;
            item->x += dx;
            item->z += dz;
            item->remaining--;
        }
    }
    return 1;
}

void drawMenuMapLine(MenuPageObject *obj)
{
    CVECTOR colors[5] = {
        {248, 248, 248, 0}, {248, 248, 248, 0}, {240, 120, 0, 0},
        {8, 200, 192, 0}, {232, 208, 104, 0},
    };
    short x, y;
    MenuPageItem *item;
    CVECTOR *color;
    LINE_F2 *line;

    if (obj->flags & 0x64)
        return;
    if (!(obj->flags & 8)) {
        if (obj->flags & 16)
            return;
        if (!(obj->flags & 2))
            return;
    }
    getMenuDrawOffset(2, &x, &y);
    item = &PAGE->items[obj->itemIndex];
    if (item->flags & 2)
        return;
    color = &colors[obj->value];
    line = (LINE_F2 *)menuFrame->packet;
    menuFrame->packet += sizeof(LINE_F2);
    setLineF2(line);
    line->r0 = color->r;
    line->g0 = color->g;
    line->b0 = color->b;
    line->x0 = obj->x + x + 78;
    line->y0 = obj->y + y + 90;
    line->x1 = item->screenX;
    line->y1 = item->screenY;
    addPrim(menuFrame->ot, line);
    line = (LINE_F2 *)menuFrame->packet;
    menuFrame->packet += sizeof(LINE_F2);
    setLineF2(line);
    line->r0 = color->r;
    line->g0 = color->g;
    line->b0 = color->b;
    line->x0 = obj->x + x + 78;
    line->y0 = obj->y + y + 91;
    line->x1 = item->screenX;
    line->y1 = item->screenY + 1;
    addPrim(menuFrame->ot, line);
}

void stepMenuMapObjects(void)
{
    int i;
    short x, y;

    getMenuDrawOffset(2, &x, &y);
    for (i = 0; i < 8; i++) {
        MenuPageObject *obj = &PAGE->objects[i];

        if (!(obj->flags & 1))
            continue;
        if (obj->flags & 32) {
            if (obj->frame > 0) {
                setMenuEntryValue(i + 1, obj->frame);
                obj->frame--;
            } else {
                obj->flags &= ~0x22;
                obj->frame = 0;
            }
        } else if (obj->flags & 64) {
            if (obj->frame < 25) {
                obj->frame++;
            } else {
                obj->flags &= ~64;
                obj->flags |= 4;
                obj->frame = 0;
                playGameSample(100);
            }
        } else if (obj->flags & 4) {
            if (obj->frame < 25) {
                setMenuEntryValue(i + 1, obj->frame);
                obj->frame++;
            } else {
                obj->flags &= ~4;
                obj->frame = 0;
            }
        } else if (obj->flags & 8) {
            if (obj->frame < 25) {
                obj->y = obj->frame * 5;
                obj->frame++;
            } else {
                obj->flags &= ~8;
                obj->frame = 0;
            }
            setMenuEntryValue(i + 1, 25);
        } else if (obj->flags & 16) {
            if (obj->frame < 25) {
                obj->y = obj->frame * 18 + 125;
                obj->frame++;
            } else {
                obj->flags &= ~18;
                obj->frame = 0;
            }
            setMenuEntryValue(i + 1, 25);
        } else if (obj->flags & 2) {
            setMenuEntryValue(i + 1, 25);
        } else {
            setMenuEntryValue(i + 1, 0);
            obj->y = 0;
        }
        setMenuDrawOffset(i + 4, obj->x + x, obj->y + y);
    }
}

int stepMenuMapOrigin(void)
{
    int dx, dz;

    if (PAGE->moveFrames <= 0)
        return 0;
    dx = PAGE->moveSpeed * rsin(PAGE->heading) / 4096;
    dz = PAGE->moveSpeed * rcos(PAGE->heading) / 4096;
    PAGE->x += dx;
    PAGE->z += dz;
    PAGE->moveFrames--;
    return 1;
}

void setMenuMapView(void)
{
    SVECTOR rot, offset;
    MATRIX camera;
    VECTOR eye;
    SVECTOR look;
    VECTOR trans;
    MATRIX aim, view;
    VECTOR origin;
    long flag;
    int dx, dz, dy;
    int x = PAGE->viewOffsetX + 154;
    int y = PAGE->viewOffsetY + 174;

    SetGeomOffset(x, PAGE->topOffset + y);
    rot.vx = PAGE->viewPitch;
    rot.vy = PAGE->viewYaw;
    rot.vz = 0;
    offset.vx = 0;
    offset.vy = 0;
    offset.vz = PAGE->distance;
    RotMatrixYXZ(&rot, &camera);
    func_800A6ED8(&camera, (VECTOR *)&PAGE->x);
    gte_SetRotMatrix(&camera);
    gte_SetTransMatrix(&camera);
    gte_ldv0(&offset);
    gte_rtv0tr();
    gte_stlvnl(&eye);
    gte_stflg(&flag);
    dx = PAGE->x - eye.vx;
    dz = PAGE->z - eye.vz;
    dy = PAGE->y - eye.vy;
    look.vx = -ratan2(dy, SquareRoot0(dx * dx + dz * dz));
    look.vy = ratan2(dx, dz);
    look.vz = 0;
    RotMatrixYXZ(&look, &aim);
    trans.vx = -eye.vx;
    trans.vy = -eye.vy;
    trans.vz = -eye.vz;
    func_800A6ED8(&aim, &trans);
    TransposeMatrix(&aim, &view);
    doubleMenuMatrixY(&view);
    ApplyMatrixLV(&view, &trans, &origin);
    func_800A6ED8(&view, &origin);
    gte_SetRotMatrix(&view);
    gte_SetTransMatrix(&view);
    PAGE->view = view;
}

/* A quad with its map cell, the two split fractions and per-corner shade levels. */
typedef struct {
    s16 x, y;
    s16 tu;
    s16 tv;
    s16 shade[4];
    CVECTOR col[4];
    SVECTOR pos[4];
} ShadeQuad;

/* Moves colour d towards s by t/128 per channel, keeping d's code byte. */
#define BLEND(d, s, t) \
    *(u_long *)&(d) = ((d).r + ((s).r - (d).r) * (t) / 128) | \
                      (((d).g + ((s).g - (d).g) * (t) / 128) << 8) | \
                      (((d).b + ((s).b - (d).b) * (t) / 128) << 16) | ((d).cd << 24)
/* Shade level (0 to 0x780) of map cell (cx, cy): the map is 258 cells wide
   with its origin at (0x80, 0x80), one nibble per cell. */
#define SHADE(cx, cy) \
    (((((u8 *)menuFrame->briefingHeights)[((cx) + 0x80 + ((cy) + 0x80) * 258) / 2] >> (((cx) & 1) * 4)) & 0xF) << 7)

extern int menuMapColors[16];

#ifdef REGION_USA
const RECT menuMapFullArea = {0, 0, 320, 480};
#else
const RECT menuMapFullArea = {0, 0, 320, 511};
#endif

/* Each row reuses its previous right edge. The first corner of the
   next cell is still in the GTE projection FIFO. */
int drawMenuTerrain(int packet, u_long *ot)
{
    RECT full = menuMapFullArea;
    RECT clip;
    long otz;
    ShadeQuad *q = (ShadeQuad *)0x1F800000;
    POLY_G4 *o;
    short i, j;
    DR_AREA *area;

    area = (DR_AREA *)packet;
    packet += sizeof(*area);
    SetDrawArea(area, &full);
    addPrim(ot, area);
    for (i = -7; i < 8; i++) {
        q->y = i + PAGE->z / 128;
        q->tv = PAGE->z % 128;
        if (PAGE->z < 0) {
            q->y--;
            q->tv += 0x80;
        }
        for (j = -7; j < 8; j++) {
            otz = PAGE->x;
            q->x = j + otz / 128;
            q->tu = otz % 128;
            if (otz < 0) {
                q->x--;
                q->tu += 0x80;
            }
            o = (POLY_G4 *)packet;
            packet += sizeof(*o);
            if (j == -7) {
                q->shade[0] = SHADE(q->x, q->y);
                q->pos[0].vx = q->x * 128;
                q->pos[0].vy = -q->shade[0];
                q->pos[0].vz = q->y * 128;
            } else {
                q->pos[0].vx = q->pos[1].vx;
                q->pos[0].vy = q->pos[1].vy;
                q->pos[0].vz = q->pos[1].vz;
                q->shade[0] = q->shade[1];
            }
            q->shade[1] = SHADE(q->x + 1, q->y);
            q->shade[2] = SHADE(q->x, q->y + 1);
            q->shade[3] = SHADE(q->x + 1, q->y + 1);
            q->pos[1].vx = (q->x + 1) * 128;
            q->pos[1].vy = -q->shade[1];
            q->pos[1].vz = q->y * 128;
            q->pos[2].vx = q->x * 128;
            q->pos[2].vy = -q->shade[2];
            q->pos[2].vz = (q->y * 128) + 0x80;
            q->pos[3].vx = (q->x + 1) * 128;
            q->pos[3].vy = -q->shade[3];
            q->pos[3].vz = (q->y * 128) + 0x80;
            if (j == -7) {
                q->pos[0].vx += q->tu;
                q->pos[2].vx += q->tu;
                q->shade[0] += (q->shade[1] - q->shade[0]) * q->tu / 128;
                q->shade[2] += (q->shade[3] - q->shade[2]) * q->tu / 128;
                q->pos[0].vy = -q->shade[0];
                q->pos[2].vy = -q->shade[2];
            }
            if (j == 7) {
                q->pos[1].vx += q->tu - 0x80;
                q->pos[3].vx += q->tu - 0x80;
                q->shade[1] += (q->shade[1] - q->shade[0]) * (q->tu - 0x80) / 128;
                q->shade[3] += (q->shade[3] - q->shade[2]) * (q->tu - 0x80) / 128;
                q->pos[1].vy = -q->shade[1];
                q->pos[3].vy = -q->shade[3];
            }
            if (i == -7) {
                q->pos[0].vz += q->tv;
                q->pos[1].vz += q->tv;
                q->shade[0] += (q->shade[2] - q->shade[0]) * q->tv / 128;
                q->shade[1] += (q->shade[3] - q->shade[1]) * q->tv / 128;
                q->pos[0].vy = -q->shade[0];
                q->pos[1].vy = -q->shade[1];
            }
            if (i == 7) {
                q->pos[2].vz += q->tv - 0x80;
                q->pos[3].vz += q->tv - 0x80;
                q->shade[2] += (q->shade[2] - q->shade[0]) * (q->tv - 0x80) / 128;
                q->shade[3] += (q->shade[3] - q->shade[1]) * (q->tv - 0x80) / 128;
                q->pos[2].vy = -q->shade[2];
                q->pos[3].vy = -q->shade[3];
            }
            if (j == -7) {
                gte_ldv0(&q->pos[0]);
                gte_rtps();
                gte_stsxy(&o->x0);
            } else {
                gte_swc2o(&o->x0, 12, 0);
            }
            gte_ldv3(&q->pos[1], &q->pos[2], &q->pos[3]);
            gte_rtpt();
            *(int *)&q->col[0] = menuMapColors[q->shade[0] / 128];
            *(int *)&q->col[1] = menuMapColors[q->shade[1] / 128];
            *(int *)&q->col[2] = menuMapColors[q->shade[2] / 128];
            *(int *)&q->col[3] = menuMapColors[q->shade[3] / 128];
            gte_swc2o(&o->x1, 12, 0);
            gte_swc2o(&o->x2, 13, 0);
            gte_stsxy(&o->x3);
            gte_stszotz(&otz);
            if (j == -7) {
                BLEND(q->col[0], q->col[1], q->tu);
                BLEND(q->col[2], q->col[3], q->tu);
            }
            if (i == -7) {
                BLEND(q->col[0], q->col[2], q->tv);
                BLEND(q->col[1], q->col[3], q->tv);
            }
            if (j == 7) {
                BLEND(q->col[1], q->col[0], q->tu - 0x80);
                BLEND(q->col[3], q->col[2], q->tu - 0x80);
            }
            if (i == 7) {
                BLEND(q->col[2], q->col[0], q->tv - 0x80);
                BLEND(q->col[3], q->col[1], q->tv - 0x80);
            }
            *(u_long *)&o->r0 = *(u_long *)&q->col[0] | 0x38000000;
            *(u_long *)&o->r1 = *(u_long *)&q->col[1];
            *(u_long *)&o->r2 = *(u_long *)&q->col[2];
            *(u_long *)&o->r3 = *(u_long *)&q->col[3];
            o->tag = *ot | 0x08000000;
            *ot = (u_long)o << 8 >> 8;
        }
    }

    area = (DR_AREA *)packet;
    packet += sizeof(*area);
    clip.x = 84;
    clip.y = PAGE->viewOffsetY + PAGE->topOffset - 66;
    clip.w = 150;
    clip.h = 320;
    SetDrawArea(area, &clip);
    addPrim(ot, area);
    return packet;
}

#define SPAN(m) (((m)->duration - (m)->remaining) * 128 / (m)->duration)
#define NSPAN(m) (-(((m)->duration - (m)->remaining) * 128) / (m)->duration)

int drawMenuMapMarkers(int packet, u_long *ot)
{
    SVECTOR sv[4];
    SVECTOR sxy[4];
    MATRIX local;
    MATRIX screen;
    VECTOR pos;
    long p;
    long flag;
    long otz;
    POLY_FT4 *quad;
    MenuPageItem *m;
    int i;

    for (i = 0; i < 32; i++) {
        m = &PAGE->items[i];
        if (!(m->flags & 1))
            continue;
        m->screenX = -1;
        m->screenY = -1;
        if (__builtin_abs(m->x - PAGE->x) > 896 || __builtin_abs(m->z - PAGE->z) > 896) {
            m->flags |= 2;
            continue;
        }
        m->flags &= ~2;
        if (m->command == 1 && m->remaining > 0) {
            sv[0].vx = NSPAN(m);
            sv[0].vy = 0;
            sv[0].vz = SPAN(m);
            sv[1].vx = SPAN(m);
            sv[1].vy = 0;
            sv[1].vz = SPAN(m);
            sv[2].vx = NSPAN(m);
            sv[2].vy = 0;
            sv[2].vz = NSPAN(m);
            sv[3].vx = SPAN(m);
            sv[3].vy = 0;
            sv[3].vz = NSPAN(m);
            m->remaining--;
        } else {
            sv[0].vx = -0x80;
            sv[0].vy = 0;
            sv[0].vz = 0x80;
            sv[1].vx = 0x80;
            sv[1].vy = 0;
            sv[1].vz = 0x80;
            sv[2].vx = -0x80;
            sv[2].vy = 0;
            sv[2].vz = -0x80;
            sv[3].vx = 0x80;
            sv[3].vy = 0;
            sv[3].vz = -0x80;
        }
        RotMatrix((SVECTOR *)&m->pitch, &local);
        pos.vx = m->x;
        pos.vy = m->y;
        pos.vz = m->z;
        func_800A6ED8(&local, &pos);
        gte_MulMatrix0(&PAGE->view, &local, &screen);
        gte_SetTransMatrix(&PAGE->view);
        gte_ldlv0((char *)&local + 20);
        gte_rtv0tr();
        gte_stlvnl((char *)&screen + 20);
        gte_SetRotMatrix(&screen);
        gte_SetTransMatrix(&screen);
        gte_ldv3(&sv[0], &sv[1], &sv[2]);
        gte_rtpt();
        gte_stsxy3(&sxy[0], &sxy[1], &sxy[2]);
        gte_stdp(&p);
        gte_stflg(&flag);
        gte_stszotz(&otz);
        gte_ldv0(&sv[3]);
        gte_rtps();
        gte_stsxy(&sxy[3]);
        gte_stdp(&p);
        gte_stflg(&flag);
        gte_stszotz(&otz);
        m->screenX = (sxy[0].vx + sxy[3].vx) / 2;
        m->screenY = (sxy[0].vy + sxy[3].vy) / 2;
        quad = (POLY_FT4 *)packet;
        packet += sizeof(*quad);
        setPolyFT4(quad);
        quad->clut = 0xF5B;
        quad->tpage = 9;
        setXY4(quad, sxy[0].vx, sxy[0].vy, sxy[1].vx, sxy[1].vy, sxy[2].vx, sxy[2].vy, sxy[3].vx, sxy[3].vy);
        setUV4(quad, m->icon * 16, 0, m->icon * 16 + 15, 0,
                     m->icon * 16, 15, m->icon * 16 + 15, 15);
        quad->r0 = 128;
        quad->g0 = 128;
        quad->b0 = 128;
        addPrim(ot, quad);
    }
    return packet;
}

int drawMenuMapTime(int packet, u_long *ot)
{
    DVECTOR point;
    char buf[24];
    long p, flag, depth;
    int i, n;

    if (PAGE->targetTime < 0)
        return packet;
    gte_SetRotMatrix(&PAGE->view);
    gte_SetTransMatrix(&PAGE->view);
    gte_ldv0(&PAGE->targetX);
    gte_rtps();
    gte_stsxy(&point);
    gte_stdp(&p);
    gte_stflg(&flag);
    gte_stszotz(&depth);
    if (__builtin_abs(PAGE->targetX - PAGE->x) > 896 ||
        __builtin_abs(PAGE->targetZ - PAGE->z) > 896)
        return packet;
    sprintf(buf, "%2d:%2d", PAGE->targetTime / 60, PAGE->targetTime % 60);
    n = strlen(buf);
    for (i = 0; i < n; i++)
        if (buf[i] == ' ')
            buf[i] = '0';
    return drawMenuText(11, buf, ot, packet, point.vx - 10, point.vy, 0x808080);
}

int drawMenuMap(int packet, u_long *ot)
{
    if (!(PAGE->flags & 1))
        return packet;
    setMenuMapView();
    packet = drawMenuTerrain(packet, ot + 1);
    packet = drawMenuMapTime(packet, ot);
    return drawMenuMapMarkers(packet, ot);
}

int menuMapColors[16] = {
    0x804040, 0x606040, 0x608040, 0x408040, 0x408060, 0x408080, 0x406080, 0x404080,
    0x404060, 0x849494, 0x90A0A0, 0xACB4B4, 0xB4C4C4, 0xC8D2D2, 0xD2DCDC, 0xE6F0F0,
};
extern MenuPage1 menuPage1State;
MenuPage1 *menuPage1 = &menuPage1State;
