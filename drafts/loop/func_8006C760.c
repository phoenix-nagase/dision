/* claude-sonnet-5-5, round 2 of 5: size differs: retail 572, built 576 (125 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern char *D_800BD080;

void func_8006C760(int arg0, VECTOR *arg1, VECTOR *arg2, int arg3) {
    MATRIX m;
    SVECTOR sv;
    VECTOR out;
    int *e;
    int *pos = (int *)arg1;
    int *vel = (int *)arg2;

    *(unsigned *)(D_800BD080 + 0x33D0 + (arg0 >> 5) * 4) |= 1 << (arg0 & 0x1F);
    func_80030778((SVECTOR *)((char *)arg1 + 0x10), &m);
    gte_SetRotMatrix(&m);
    e = (int *)(D_800BD080 + arg0 * 60 + 0x15D0);
    switch (arg3) {
    case 0:
        e[0] = 0x20410;
        e[1] = 0x25;
        sv.vx = 0; sv.vy = 0; sv.vz = 0x800;
        break;
    case 1:
        e[0] = 0x20820;
        e[1] = 0x18;
        sv.vx = 0; sv.vy = 0; sv.vz = 0x990;
        break;
    case 2:
        e[0] = 0x41040;
        e[1] = 0x3E;
        sv.vx = 0; sv.vy = 0; sv.vz = 0x4C0;
        break;
    case 3:
        e[0] = 0x82080;
        e[1] = 0x23;
        sv.vx = 0; sv.vy = 0; sv.vz = 0;
        break;
    case 4:
        e[0] = 0x94103;
        e[1] = 0x10;
        sv.vx = 0; sv.vy = 0; sv.vz = 0;
        break;
    case 5:
        e[0] = 0x98202;
        e[1] = 0x10;
        sv.vx = 0; sv.vy = 0; sv.vz = 0x800;
        break;
    }
    gte_ldv0(&sv);
    gte_rtv0();
    gte_stlvnl(&out);
    e[2] = pos[0];
    e[3] = pos[1];
    e[4] = pos[2];
    e[6] = e[2] + (out.vx << 8);
    e[7] = e[3] + (out.vy << 8);
    e[8] = e[4] + (out.vz << 8);
    e[10] = vel[0];
    e[11] = vel[1];
    e[12] = vel[2];
}
