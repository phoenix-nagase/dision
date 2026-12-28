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
int isoReadSectors(int sectors, int start, u_long *dest);   /* cd_read */
int strncmp(signed char *a, signed char *b, int n);

/* CdSearchFile and isoLoadPathTable strings precede the directory literals. */
const char cdPathLevelError[] = "%s: path level (%d) error\n";
const char cdDirectoryMissing[] = "%s: dir was not found\n";
const char cdSearchDiscError[] = "CdSearchFile: disc error\n";
const char cdSearchTrace[] = "CdSearchFile: searching %s...\n";
const char cdSearchFound[] = "%s:  found\n";
const char cdSearchNotFound[] = "%s: not found\n";
const char cdDescriptorReadError[] = "CD_newmedia: Read error in cd_read(PVD)\n";
const char cdVolumeSignature[] = "CD001";
const char cdDescriptorFormatError[] = "CD_newmedia: Disc format error in cd_read(PVD)\n";
const char cdPathTableReadError[] = "CD_newmedia: Read error (PT:%08x)\n";
const char cdDirectorySearchTrace[] = "CD_newmedia: sarching dir..\n";
const char cdDirectoryEntryFormat[] = "\t%08x,%04x,%04x,%s\n";
const char cdDirectoryCountFormat[] = "CD_newmedia: %d dir entries found\n";

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libcd_iso9660", CdSearchFile);

/* _cmp */
/* Retail compares only the first twelve bytes. */
int isoNameMatches(signed char *a, signed char *b) {
    return strncmp(a, b, 12) == 0;
}

int isoLoadPathTable(void)
{
    int ret;
    int i;
    unsigned char *p;
    int lba;
    u_long *sector;

    ret = isoReadSectors(1, 0x10, isoSector);
    if (ret != 1) {
        if (cdDebugLevel > 0)
            printf(cdDescriptorReadError);
        return 0;
    }

    if (strncmp((s8 *)isoSector + 1, (s8 *)cdVolumeSignature, 5) != 0) {
        if (cdDebugLevel > 0)
            printf(cdDescriptorFormatError);
        return 0;
    }

    sector = isoSector;
    /* FAKE(asm): keep the sector base live for both the LBA load and the path scan. */
    __asm__ ("" : "=r"(sector) : "0"(sector));
    *(B4 *)&lba = *(B4 *)&((u8 *)sector)[140];
    if (isoReadSectors(1, lba, sector) != ret) {
        if (cdDebugLevel > 0)
            printf(cdPathTableReadError, lba);
        return 0;
    }

    if (cdDebugLevel >= 2)
        printf(cdDirectorySearchTrace);

    /* The path records have an eight-byte header and even-byte alignment. */
    p = (u8 *)sector;
    i = 0;
    while (p < (u8 *)(sector + 512)) {
        if (*p == 0)
            break;
        *(B4 *)&isoDirId[i].extent = ((IsoPathRec *)p)->extent;
        isoDirId[i].parent = p[6];
        isoDirId[i].id = i + 1;
        memcpy((unsigned char *)isoDirId[i].name, p + 8, *p);
        isoDirId[i].name[*p] = 0;
        p += *p + 8 + (*p & 1);
        if (cdDebugLevel >= 2)
            printf(cdDirectoryEntryFormat, isoDirId[i].extent, isoDirId[i].id,
                   isoDirId[i].parent, isoDirId[i].name);
        i++;
        if (i >= 0x80)
            break;
    }

    if (i < 0x80)
        isoDirId[i].parent = 0;

    isoCachedDirectory = 0;
    if (cdDebugLevel >= 2)
        printf(cdDirectoryCountFormat, i);
    return 1;
}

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

    if (dir == isoCachedDirectory)
        return 1;
    if (isoReadSectors(1, (isoDirId + dir - 1)->extent, isoSector) != 1) {
        if (cdDebugLevel > 0)
            printf("CD_cachefile: dir not found\n");
        return -1;
    }
    if (cdDebugLevel > 1)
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
        if (cdDebugLevel > 1)
            printf("\t(%02x:%02x:%02x) %8d %s\n", cdIsoCache.files[i].pos.minute, cdIsoCache.files[i].pos.second,
                   cdIsoCache.files[i].pos.sector, cdIsoCache.files[i].size, cdIsoCache.files[i].name);
        p += *p;
        i++;
        if (i >= 64)
            break;
    }
    isoCachedDirectory = dir;
    if (i < 64)
        cdIsoCache.files[i].name[0] = 0;
    if (cdDebugLevel > 1)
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
