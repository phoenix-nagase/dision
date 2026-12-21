#include "common.h"
#include "psyq/string.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "psyq/libspu.h"
#include "psyq/libpress.h"
#include "sdk_internal.h"

int isoFindDirectory(int id, signed char *name);   /* CD_searchdir */
int isoNameMatches(signed char *a, signed char *b);   /* _cmp */
extern CdIsoCache cdIsoCache;
int isoReadSectors(int sectors, int start, u_long *dest);   /* cd_read */
int strncmp(signed char *a, signed char *b, int n);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libcd_iso9660", CdSearchFile);

/* _cmp */
/* Retail compares only the first twelve bytes. */
int isoNameMatches(signed char *a, signed char *b) {
    return strncmp(a, b, 12) == 0;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libcd_iso9660", isoLoadPathTable);

/* CD_searchdir */
/* Searches the directory cache for the entry whose parent is directory id
   and whose name is name; returns its number (its index plus 1), or -1. */
int isoFindDirectory(int id, signed char *name) {
    int i;
    for (i = 0; i < 128; i++) {
        if (cdIsoCache.dirs[i].parent == 0)
            break;
        if (cdIsoCache.dirs[i].parent == id && strcmp((const char *)name, (const char *)cdIsoCache.dirs[i].name) == 0)
            return i + 1;
    }
    return -1;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libcd_iso9660", isoLoadDirectory);

INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/libcd_iso9660", D_80024FCC);

INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/libcd_iso9660", D_80024FD0);

INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/libcd_iso9660", D_80024FD4);

INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/libcd_iso9660", D_80024FF0);

/* cd_read */
/* 0x80 is the read mode. The caller supplies the sector count. */
int isoReadSectors(int sectors, int start, u_long *dest) {
    int buf[2];
    CdIntToPos(start, (CdlLOC *)buf);
    CdControl(2, (unsigned char *)buf, 0);
    CdRead(sectors, dest, 0x80);
    return CdReadSync(0, 0) == 0;
}
