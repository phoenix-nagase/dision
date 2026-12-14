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

int func_800A51E4(int id, int name);   /* CD_searchdir */
int func_800A4F00(int a, int b);   /* _cmp */
extern CdIsoDir D_800C84F8[128];   /* cd_iso_dirs */
int func_800A5524(int a, int b, int c);   /* cd_read */
int strcmp(int a0, int a1);
int strncmp(unsigned char *a, unsigned char *b, int n);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libcd_iso9660", CdSearchFile);

/* _cmp */
/* Forwards its arguments and adds a third. */
int func_800A4F00(int a, int b) {
    return strncmp((unsigned char *) a, (unsigned char *) b, 0xC) == 0;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libcd_iso9660", func_800A4F20);

/* CD_searchdir */
/* Searches the directory cache for the entry whose parent is directory id
   and whose name is name; returns its number (its index plus 1), or -1. */
int func_800A51E4(int id, int name) {
    int i;
    for (i = 0; i < 128; i++) {
        if (D_800C84F8[i].parent == 0)
            break;
        if (D_800C84F8[i].parent == id && strcmp(name, (int)D_800C84F8[i].name) == 0)
            return i + 1;
    }
    return -1;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libcd_iso9660", func_800A5288);

INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/libcd_iso9660", D_80024FCC);

INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/libcd_iso9660", D_80024FD0);

INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/libcd_iso9660", D_80024FD4);

INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/libcd_iso9660", D_80024FF0);

/* cd_read */
/* Reads a record via CdIntToPos, runs CdRead on it with size 0x80, and returns whether CdReadSync reports 0. */
int func_800A5524(int a, int b, int c) {
    int buf[2];
    CdIntToPos(b, (CdlLOC *)buf);
    CdControl(2, (unsigned char *)buf, 0);
    CdRead(a, (u_long *)c, 0x80);
    return CdReadSync(0, 0) == 0;
}
