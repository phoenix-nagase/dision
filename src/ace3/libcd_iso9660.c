#include "common.h"
#include "psyq/stdio.h"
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
/* Linker aliases for the directory and sector members of cdIsoCache. */
extern CdIsoDir isoDirId[128];
extern u_long isoSector[512];
extern int D_800B6574; /* cached directory number */
extern int D_800B6264;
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

/* Directory numbers are one-based. The first two records denote self and parent. */
int isoLoadDirectory(int dir)
{
    unsigned char *p;
    int i;
    union { B4 bytes; int value; } lba;

    if (dir == D_800B6574)
        return 1;
    if (isoReadSectors(1, (isoDirId + dir - 1)->extent, isoSector) != 1) {
        if (D_800B6264 > 0)
            printf("CD_cachefile: dir not found\n");
        return -1;
    }
    if (D_800B6264 > 1)
        printf("CD_cachefile: searching...\n");
    p = (u8 *)isoSector;
    i = 0;
    while (p < (u8 *)isoSector + sizeof(isoSector)) {
        if (*p == 0)
            break;
        lba.bytes = ((IsoDirRec *)p)->extent;
        CdIntToPos(lba.value, &cdIsoCache.files[i].pos);
        *(B4 *)&cdIsoCache.files[i].size = ((IsoDirRec *)p)->size;
        switch (i) {
        case 0:
            memcpy(cdIsoCache.files[0].name, ".", 2);
            break;
        case 1:
            memcpy(cdIsoCache.files[1].name, "..", 3);
            break;
        default:
            memcpy(cdIsoCache.files[i].name, ((IsoDirRec *)p)->name,
                   ((IsoDirRec *)p)->name_len);
            cdIsoCache.files[i].name[((IsoDirRec *)p)->name_len] = 0;
            break;
        }
        if (D_800B6264 > 1)
            printf("\t(%02x:%02x:%02x) %8d %s\n", cdIsoCache.files[i].pos.minute, cdIsoCache.files[i].pos.second,
                   cdIsoCache.files[i].pos.sector, cdIsoCache.files[i].size, cdIsoCache.files[i].name);
        p += *p;
        i++;
        if (i >= 64)
            break;
    }
    D_800B6574 = dir;
    if (i < 64)
        cdIsoCache.files[i].name[0] = 0;
    if (D_800B6264 > 1)
        printf("CD_cachefile: %d files found\n", i);
    return 1;
}

/* cd_read */
/* 0x80 is the read mode. The caller supplies the sector count. */
int isoReadSectors(int sectors, int start, u_long *dest) {
    int buf[2];
    CdIntToPos(start, (CdlLOC *)buf);
    CdControl(2, (unsigned char *)buf, 0);
    CdRead(sectors, dest, 0x80);
    return CdReadSync(0, 0) == 0;
}
