#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "psyq/libspu.h"
#include "psyq/libpress.h"
#include "sdk_internal.h"

int func_8012BAC4(int id, int name);   /* CD_searchdir */
int func_8012B7E0(int a, int b);   /* _cmp */
extern CdIsoDir D_801CBCA8[128];   /* cd_iso_dirs */
int func_8012BE04(int a, int b, int c);   /* cd_read */
int strcmp(int a0, int a1);
int strncmp(unsigned char *a, unsigned char *b, int n);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libcd_iso9660", CdSearchFile);

/* _cmp */
/* Forwards its arguments and adds a third. */
int func_8012B7E0(int a, int b) {
    return strncmp((unsigned char *) a, (unsigned char *) b, 0xC) == 0;
}

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libcd_iso9660", func_8012B800);

/* CD_searchdir */
/* Searches the directory cache for the entry whose parent is directory id
   and whose name is name; returns its number (its index plus 1), or -1. */
int func_8012BAC4(int id, int name) {
    int i;
    for (i = 0; i < 128; i++) {
        if (D_801CBCA8[i].parent == 0)
            break;
        if (D_801CBCA8[i].parent == id && strcmp(name, (int)D_801CBCA8[i].name) == 0)
            return i + 1;
    }
    return -1;
}

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libcd_iso9660", func_8012BB68);

INCLUDE_RODATA("asm/jpn1/main/nonmatchings/libcd_iso9660", D_80123190);

INCLUDE_RODATA("asm/jpn1/main/nonmatchings/libcd_iso9660", D_80123194);

INCLUDE_RODATA("asm/jpn1/main/nonmatchings/libcd_iso9660", D_80123198);

INCLUDE_RODATA("asm/jpn1/main/nonmatchings/libcd_iso9660", D_801231B4);

/* cd_read */
/* Reads a record via CdIntToPos, runs CdRead on it with size 0x80, and returns whether CdReadSync reports 0. */
int func_8012BE04(int a, int b, int c) {
    int buf[2];
    CdIntToPos(b, (CdlLOC *)buf);
    CdControl(2, (unsigned char *)buf, 0);
    CdRead(a, (u_long *)c, 0x80);
    return CdReadSync(0, 0) == 0;
}
