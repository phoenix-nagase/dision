/* func_80076428: visibility test of a position and angles against a box (types as in the ace3 notes: o has f0/f4/f8 position, f10/f12/f14 angles; b has the limits). */
typedef struct { s32 f0; s32 f4; s32 f8; char padC[4]; s16 f10; s16 f12; s16 f14; } Unk80076428_A;
typedef struct { char pad0[4]; s32 f4; char pad8[0xA]; s16 f12; char pad14[4]; s32 f18; s32 f1C; s32 f20; s32 f24; s32 f28; s32 f2C; s32 f30; s32 f34; } Unk80076428_B;

s32 func_80076428(Unk80076428_A *o, Unk80076428_B *b)
{
    s32 r;
    s32 pitch;
    s32 roll;
    s32 x;
    s32 y;
    s32 z;
    s32 a;
    s32 c;
    s32 d;
    s32 v;

    pitch = o->f10;
    roll = o->f14;
    r = 1;
    x = o->f0;
    z = o->f8;
    if (pitch >= 0x2AB || o->f10 < -0x16C || (roll < 0 ? -roll : roll) >= 0x556 || x < b->f28 || b->f28 + b->f30 < x
        || z < b->f2C || b->f2C + b->f34 < z) {
        return 0;
    }
    if (b->f4 < o->f4) {
        return 0;
    }
    v = b->f18;
    if (x < v) {
        r = 2;
    }
    if (v + b->f20 < x) {
        r = 2;
    }
    v = b->f1C;
    if (z < v) {
        r = 2;
    }
    if (v + b->f24 < z) {
        r = 2;
    }
    a = o->f12;
    c = b->f12;
    d = c - a;
    if (d < 0x2000) {
        a -= 0x4000;
        d = c - a;
    }
    if (d >= 0x2001) {
        a += 0x4000;
        d = c - a;
    }
    if (d >= 0) {
        if (d < 0x2AB) {
            return r;
        }
    } else if (a - c < 0x2AB) {
        return r;
    }
    r = 2;
    return r;
}
