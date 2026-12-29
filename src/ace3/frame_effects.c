#include "ace3/effect_render.h"

DisplayScene *displayScene;

u_long *drawFrameStrips(u_long *ot, u_long *buf, u_long *a2)
{
    int t;
    u_long next;
    u_long *p;
    u_long *q;
    int x;

    t = (gameDisplayState->displayBufferIndex == 0) << 8;
    p = buf + 2;
    buf[0] = ((u_long)p << 8 >> 8) | 0x01000000;
    buf[1] = 0xE6000001;
    if (a2 != 0) {
        q = buf + 5;
        x = (t + 0x100) & 0x100;
        buf[2] = ((u_long)q << 8 >> 8) | 0x02000000;
        p[1] = (x << 11) | 0xE5000000;
        p[2] = 0;
    } else {
        q = p;
    }
    for (x = 0; x < 0x140; x += 0x100) {
        next = (u_long)(q + 6);
        q[0] = ((next << 8) >> 8) | 0x05000000;
        q[1] = getTPage(2, 0, x, t) | 0xE1000200;
        q[2] = 0x66838383;
        q[3] = x;
        *(u16 *)&q[4] = 0;
        q[5] = (RENDER_HEIGHT << 16) | 256;
        q += 6;
    }
    p = q;
    if (a2 != 0) {
        t = *a2;
        q[0] = 0x02000000;
        q[2] = 0;
        x = t & 0x7FF;
        t = (u_long)t << 5 >> 21;
        q[1] = x | (t << 11) | 0xE5000000;
        q += 3;
    } else {
        p = q - 6;
    }
    addPrims_l(ot, buf, p, next);
    return q;
}

u_long *drawWeightedFrameStrips(u_long *ot, u_long *buf, u_long *a2, int a3)
{
    int d;
    int t;
    u_long *p;
    u_long *q;
    int x;
    int rgb;

    d = 0x1000 - a3;
    if (d < 0)
        d = 0;
    gte_ldfc0();
    gte_ldrgbdir(0x7F7F7F);
    gte_lddp(d);
    t = (gameDisplayState->displayBufferIndex == 0) << 8;
    gte_dpcs_b();
    p = buf + 2;
    buf[0] = ((u_long)p << 8 >> 8) | 0x01000000;
    buf[1] = 0xE6000001;
    if (a2 != 0) {
        q = buf + 5;
        x = (t + 0x100) & 0x100;
        buf[2] = ((u_long)q << 8 >> 8) | 0x02000000;
        p[1] = (x << 11) | 0xE5000000;
        p[2] = 0;
    } else {
        q = p;
    }
    gte_mfc2(rgb, 22);
    for (x = 0; x < 0x140; x += 0x100) {
        q[0] = ((u_long)(q + 10) << 8 >> 8) | 0x09000000;
        q[1] = getTPage(2, 2, x, t) | 0xE1000200;
        q[5] = getTPage(2, 1, x, t) | 0xE1000200;
        q[2] = rgb | 0x62000000;
        q[6] = rgb | 0x66000000;
        q[7] = x;
        q[3] = x;
        *(u16 *)&q[8] = 0;
        if (x != 0) {
            q[9] = (RENDER_HEIGHT << 16) | 64;
            q[4] = (RENDER_HEIGHT << 16) | 64;
        } else {
            q[9] = (RENDER_HEIGHT << 16) | 256;
            q[4] = (RENDER_HEIGHT << 16) | 256;
        }
        q += 10;
    }
    p = q;
    if (a2 != 0) {
        t = *a2;
        q[0] = 0x02000000;
        q[2] = 0;
        x = t & 0x7FF;
        t = (u_long)t << 5 >> 21;
        q[1] = x | (t << 11) | 0xE5000000;
        q += 3;
    } else {
        p = q - 10;
    }
    addPrims_l(ot, buf, p, rgb);
    return q;
}

u_long *drawFrameBlend(u_long *ot, u_long *buf, int a)
{
    u_long *q;
    POLY_FT4 *r;
    u_long *last;
    u_long *end;
    u_long t;
    int v;
    int i;

    if (a < 0)
        return buf;
    if (a > 0x1000)
        a = 0x1000;
    gte_ldfc0();
    gte_ldrgbdir(0x62FFFFFF);
    if (a < 0x800)
        v = 0x1000 - (rsin(a >> 1) >> 1);
    else
        v = rsin(a >> 1) >> 1;
    gte_lddp(v);
    t = (gameDisplayState->displayBufferIndex == 0) << 8;
    gte_dpcs_b();
    q = buf + 3;
    buf[0] = ((u_long)q << 8 >> 8) | 0x02000000;
    buf[1] = 0xE6000001;
    buf[2] = 0xE1000340;
    r = (POLY_FT4 *)(buf + 7);
    buf[3] = ((u_long)r << 8 >> 8) | 0x03000000;
    q[2] = 0;
    q[3] = RENDER_SIZE_WH;
    if (a < 0x1000)
        gte_strgbo(q, 4);
    else
        q[1] = 0x60000000;
    if (a & 0xFFF) {
        v = 0x1000 - rsin(a >> 1);
        gte_lddp(v);
        gte_ldrgbdir(0x2E7C7F7D);
        i = 0;
        last = (u_long *)(r + 4);
        gte_dpcs_b();
        for (; i < 4; i++, r++) {
            *(u_long *)r = ((u_long)(r + 1) << 8 >> 8) | 0x09000000;
            r->tpage = getTPage(2, 1, (i & 2) << 6, t);
            if (i & 2) {
                r->x2 = 0xA0;
                r->x0 = 0xA0;
                r->x3 = 0x140;
                r->x1 = 0x140;
            } else {
                r->x2 = 0;
                r->x0 = 0;
                r->x3 = 0xA0;
                r->x1 = 0xA0;
            }
            if (i & 1) {
                r->y1 = RENDER_CENTER_Y;
                r->y0 = RENDER_CENTER_Y;
                r->y3 = RENDER_HEIGHT;
                r->y2 = RENDER_HEIGHT;
            } else {
                r->y1 = 0;
                r->y0 = 0;
                r->y3 = RENDER_CENTER_Y;
                r->y2 = RENDER_CENTER_Y;
            }
        }
        gte_mfc2(v, 22);
        r = (POLY_FT4 *)(q + 4);
        *(s32 *)&r[3].r0 = v;
        *(s32 *)&r[2].r0 = v;
        *(s32 *)&r[1].r0 = v;
        *(s32 *)&r[0].r0 = v;
        *(s16 *)&r[0].u0 = 0x203;
        *(s16 *)&r[0].u1 = 0x3A1;
        *(s16 *)&r[0].u2 = (s16)(((RENDER_CENTER_Y + 1) << 8) | 0x05);
        *(s16 *)&r[0].u3 = (s16)(((RENDER_CENTER_Y + 1) << 8) | 0xA1);
        *(s16 *)&r[1].u0 = (s16)(((RENDER_CENTER_Y - 1) << 8) | 0x05);
        *(s16 *)&r[1].u1 = (s16)(((RENDER_CENTER_Y - 1) << 8) | 0xA1);
        *(s16 *)&r[1].u2 = (s16)(((RENDER_HEIGHT - 2) << 8) | 0x03);
        *(s16 *)&r[1].u3 = (s16)(((RENDER_HEIGHT - 3) << 8) | 0xA1);
        *(s16 *)&r[2].u0 = 0x31F;
        *(s16 *)&r[2].u1 = 0x2BD;
        *(s16 *)&r[2].u2 = (s16)(((RENDER_CENTER_Y + 1) << 8) | 0x1F);
        *(s16 *)&r[2].u3 = (s16)(((RENDER_CENTER_Y + 1) << 8) | 0xBB);
        *(s16 *)&r[3].u0 = (s16)(((RENDER_CENTER_Y - 1) << 8) | 0x1F);
        *(s16 *)&r[3].u1 = (s16)(((RENDER_CENTER_Y - 1) << 8) | 0xBB);
        *(s16 *)&r[3].u2 = (s16)(((RENDER_HEIGHT - 3) << 8) | 0x1F);
        *(s16 *)&r[3].u3 = (s16)(((RENDER_HEIGHT - 2) << 8) | 0xBD);
    } else {
        last = (u_long *)r;
    }
    end = last + 3;
    last[0] = ((u_long)end << 8 >> 8) | 0x02000000;
    last[1] = 0xE6000000;
    last[2] = 0xE1000220;
    addPrims_l(ot, buf, last, i);
    return end;
}

void drawToggledScreenEffects(int *arg)
{
    int *p = arg;
    int f;
    unsigned short m;
    int t;

    f = gameDisplayState->screenEffectFlags;
    m = gameDisplayState->padInput[0].pressed;
    if (f & 4) {
        int *q = (int *)stageEffects;
        t = q[0x172];
        f &= -5;
        q[0x172] = t | 1;
        gameDisplayState->screenEffectFlags = f;
    }
    if (m & 0x300) {
        if (m & 0x200)
            f ^= 1;
        if (m & 0x100) {
            if (f & 2)
                f |= 4;
            f ^= 2;
        }
        gameDisplayState->screenEffectFlags = f;
    }
    if (f & 1) {
        p[1] = (int)drawFrameStrips((u_long *)p[0] - 1, (u_long *)p[1], 0);
    }
    if (f & 6) {
        ((int *)stageEffects)[0x172] |= 1;
        if (f & 2)
            p[1] = drawGreenScreenNoise(p[0], p[1], 0x400);
    }
}

void copyEffectParams(void *dst)
{
    ((GunEffect *)dst)->params.bytes = *(EffectParams *)((u8 *)displayScene->secondary.effects + 0x7C);
}

void queueReplayGunEffect(int, int);

void recordAndStartGunEffect(s32 packed)
{
    StageEffects *p = stageEffects;

    p->gun.command.packed = packed;
    p->gun.tick = 1;
    queueReplayGunEffect(packed & 0xF, packed >> 16);
}

extern void emitTerrainClippedForwardLine(VECTOR *v, SVECTOR *s, s32 a, s32 b);

void stepGunEffect(GunEffect *p)
{
    s32 x;
    s32 y;
    SceneObject *q;

    x = p->tick;
    if (x <= 0)
        return;

    y = p->command.packed;
    if (x >= (y >> 16)) {
        p->tick = 0;
    } else {
        p->tick = x + 1;
    }

    if ((stageScene->flags & 2) == 0)
        return;

    if ((y & 0xFFFF) != 5)
        return;

    x = (x - 1) << 6;
    y = (stageScene->activeCamera->mode == 1);

    if ((gameDisplayState->input.held & 0x800) == 0) {
        x += 0x100;
        if (x >= 0x401)
            x = 0x400;
    }

    q = *sceneObjectSlots;
    emitTerrainClippedForwardLine(&q->position, &q->rotation, x, y);
}
