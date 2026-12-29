#ifndef INTERNATIONAL_EQUIPMENT_H
#define INTERNATIONAL_EQUIPMENT_H

#include "types.h"
#include "psyq/libgpu.h"

typedef struct {
    short id;
    short bars[5];
    int stats[5];
    u8 labelA, labelB, labelC, f23;
    u8 mission, accountOnly, group, points;
    char *name, *detail;
} MenuAircraft;

typedef struct {
    int id;
    u8 bars[3], label;
} MenuWeapon;

typedef struct {
    int phase, step, flags, slide;
    short offset[4];
    int flash;
    int index;
    MenuAircraft from, current, target;
    int frame;
    RECT area;
    u8 available[24];
    int imageFrame, row;
    u8 enabled[2][8];
    short selection[2];
    MenuWeapon previous[2], weapon[2], next[2];
    int blend[2], motion[2], scroll[2];
} MenuPage2;

typedef struct {
    int id;
    u8 guns, missiles, gun, missile;
    u8 gunIds[4], missileIds[4];
} MenuLoadout;

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(MenuAircraft) == 48, "aircraft table stride");
_Static_assert(__builtin_offsetof(MenuAircraft, name) == 40, "reward title");
_Static_assert(sizeof(MenuLoadout) == 16, "loadout table stride");
_Static_assert(sizeof(MenuWeapon) == 8, "weapon table stride");
_Static_assert(sizeof(MenuPage2) == 0x138, "equipment page state");
_Static_assert(__builtin_offsetof(MenuPage2, enabled) == 0xDC, "equipment choices");
_Static_assert(__builtin_offsetof(MenuPage2, weapon) == 0x100, "weapon display");
#endif

extern MenuPage2 *menuPage2;
void stepMenuAircraftStats(void);
int drawMenuEquipment(int, u_long *);
void stepMenuAircraftImage(void);
void stepMenuWeaponStats(void);
void stepMenuWeaponLabels(void);

#endif
