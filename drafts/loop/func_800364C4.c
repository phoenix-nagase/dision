/* claude-sonnet-5-5, round 3 of 6: size differs: retail 312, built 264 (57 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern char D_800104AC[];
extern void SetGeomOffset(int, int);
extern void func_80083FE0(int, int);

int func_800364C4(int a0, int a1)
{
    SVECTOR rot;
    MATRIX m;
    int t;
    int s;
    int v1, v2;
    int r;

    t = *(int *)((char *)D_800BCE60 + 0x20);
    s = *(unsigned short *)(D_800104AC + ((t << 2) & 0x7FFC));
    rot.vx = s;
    rot.vy = s;
    rot.vz = s;
    func_80030778(&rot, &m);

    SetRotMatrix(&m);

    v1 = *(unsigned short *)(D_800104AC + ((t << 4) & 0x7FF0));
    t = t << 4;
    v2 = *(unsigned short *)(D_800104AC + ((t & 0x3FFF) << 1));
    rot.vy = ((s << 16) >> 16) >> 1;
    rot.vx = ((v1 << 16) >> 16) >> 1;
    rot.vz = ((v2 << 16) >> 16) >> 1;
    SetTransMatrix((MATRIX *)&rot);
    r = rcos(t);
    r = (r >> 6) + 0x12C;
    SetGeomScreen(r);
    SetGeomOffset(0xA0, 0x78);
    func_80083FE0(a0, a1);
}
