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

int isoLoadPathTable(void);
int isoLoadDirectory(int dir);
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

CdlFILE *CdSearchFile(CdlFILE *fpp, char *name)
{
    /* Calls pass absolute disc paths. A changed lid count invalidates the path table. */
    signed char dir[32];
    signed char *p;
    signed char *q;
    int i, lv;
    /* FAKE(asm): start at the first cached name, track its record separately. */
    register signed char *first __asm__("$2");
    /* FAKE(asm): keep record, name and test offset in s0, s3 and s1. */
    register CdlFILE *file __asm__("$16");
    register signed char *entry __asm__("$19");
    register int offset __asm__("$17");
    register int zero __asm__("$0");

    if (isoCachedLidCount != cdLidOpenCount) {
        if (isoLoadPathTable() == 0)
            return 0;
        isoCachedLidCount = cdLidOpenCount;
    }

    if (*(s8 *)name != '\\')
        return 0;

    dir[0] = 0;
    /* FAKE(asm): build the root id from zero after the path guard. */
    __asm__ ("" : "=r"(zero));
    lv = zero + 1;
    p = (signed char *)name;

    for (i = 0; i < 8; i++) {
        q = dir;
        while (*p != '\\' && *p != 0)
            *q++ = *p++;
        if (*p == 0)
            break;
        p++;
        *q = 0;
        lv = isoFindDirectory(lv, (s8 *)dir);
        if (lv == -1) {
            dir[0] = 0;
            break;
        }
    }

    if (i >= 8) {
        if (cdDebugLevel > 0)
            printf(cdPathLevelError, name, i);
        return 0;
    }

    if (dir[0] == 0) {
        if (cdDebugLevel > 0)
            printf(cdDirectoryMissing, name);
        return 0;
    }

    *q = 0;
    if (isoLoadDirectory(lv) == 0) {
        if (cdDebugLevel > 0)
            printf(cdSearchDiscError);
        return 0;
    }

    if (cdDebugLevel >= 2)
        printf(cdSearchTrace, dir);

    i = 0;
    /* Each 24-byte record starts with a position and a size before the name. */
    first = (s8 *)cdIsoCache.files[0].name;
    file = (CdlFILE *)(first - 8);
    entry = first;
    /* FAKE(asm): start the test offset independently of the loop counter. */
    __asm__ ("" : "=r"(zero) : "r"(entry), "r"(file));
    offset = zero;
    for (; i < 64; file++, entry += sizeof(CdlFILE), i++, offset += sizeof(CdlFILE)) {
        if (((signed char *)&cdIsoCache.files[0].name)[offset] == 0)
            break;
        if (isoNameMatches(entry, (s8 *)dir) != 0) {
            if (cdDebugLevel >= 2)
                printf(cdSearchFound, dir);
            *fpp = *file;
            return file;
        }
    }

    if (cdDebugLevel > 0)
        printf(cdSearchNotFound, dir);
    return 0;
}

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
    /* FAKE(asm): use independent clears for the index and byte offset. */
    register int zero __asm__("$0");
    int offset;
    const char *entry;

    i = 0;
    entry = (const char *)cdIsoCache.dirs[0].name;
    /* FAKE(asm): read the architectural zero. */
    __asm__ ("" : "=r"(zero));
    offset = zero;
    for (; i < 128; entry += sizeof(CdIsoDir), i++, offset += sizeof(CdIsoDir)) {
        int parent = ((CdIsoDir *)((u8 *)cdIsoCache.dirs + offset))->parent;
        if (parent == 0)
            break;
        if (parent == id && strcmp((const char *)name, entry) == 0)
            return i + 1;
    }
    return -1;
}

#define CACHED_RECORD(byteOffset) (*(CdlFILE *)((u8 *)cdIsoCache.files + (byteOffset)))

/* Directory numbers are one-based. The first two records denote self and parent. */
int isoLoadDirectory(int dir)
{
    unsigned char *p;
    /* FAKE(asm): use v0 for the size field base. */
    register u8 *size __asm__("$2");
    int i;
    /* FAKE(asm): keep separate cache, file, offset and name cursors. */
    register int zero __asm__("$0");
    register int offset __asm__("$17");
    register CdlFILE *base __asm__("$21");
    CdlFILE *file;
    /* FAKE(asm): keep the name cursor in s3. */
    register char *entry __asm__("$19");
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
    if (p < (u8 *)isoSector + sizeof(isoSector)) {
        base = cdIsoCache.files;
        entry = base->name;
        /* FAKE(asm): initialize the byte offset from zero. */
        __asm__ ("" : "=r"(zero));
        offset = zero;
        file = base;
        /* FAKE(asm): preserve both bases across the record reads. */
        __asm__ ("" : : "r"(base), "r"(file));
        do {
            /* FAKE(goto): converge the empty and full directory exits. */
            if (*p == 0)
                goto finish;
            lba.bytes = ((IsoDirRec *)p)->extent;
            CdIntToPos(lba.value, &file->pos);
            /* FAKE(asm): keep the size base relative to the cache across CdIntToPos. */
            __asm__ ("" : "=r"(base) : "0"(base));
            size = (u8 *)base + sizeof(CdlLOC);
            /* FAKE(asm): form the byte address before the unaligned copy. */
            __asm__ ("" : "=r"(size) : "0"(size));
            *(B4 *)(offset + (unsigned long)size) = ((IsoDirRec *)p)->size;
            switch (i) {
            /* The two synthetic names use aligned halfword copies. */
            case 0:
                memcpy((u16 *)((u8 *)base + 8), ".", 2);
                break;
            case 1:
                memcpy((u16 *)((u8 *)base + 32), "..", 3);
                break;
            default:
                memcpy(entry, ((IsoDirRec *)p)->name,
                       ((IsoDirRec *)p)->name_len);
                entry[((IsoDirRec *)p)->name_len] = 0;
                break;
            }
            if (cdDebugLevel > 1)
                printf("\t(%02x:%02x:%02x) %8d %s\n",
                       CACHED_RECORD(offset).pos.minute, CACHED_RECORD(offset).pos.second,
                       CACHED_RECORD(offset).pos.sector, CACHED_RECORD(offset).size, entry);
            entry += sizeof(CdlFILE);
            offset += sizeof(CdlFILE);
            p += *p;
            file++;
            i++;
            if (i >= 64)
                break;
        } while (p < (u8 *)isoSector + sizeof(isoSector));
    }
finish:
    isoCachedDirectory = dir;
    if (i < 64)
        cdIsoCache.files[i].name[0] = 0;
    if (cdDebugLevel > 1)
        printf("CD_cachefile: %d files found\n", i);
    return 1;
}

#undef CACHED_RECORD

/* cd_read */
/* 0x80 is the read mode. The caller supplies the sector count. */
int isoReadSectors(int sectors, int start, u_long *dest) {
    int buf[2];
    /* FAKE(asm): clear the sync mode independently of the null pointer. */
    register int zero __asm__("$0");

    CdIntToPos(start, (CdlLOC *)buf);
    CdControl(2, (unsigned char *)buf, 0);
    CdRead(sectors, dest, 0x80);
    /* FAKE(asm): read the architectural zero. */
    __asm__ ("" : "=r"(zero));
    return CdReadSync(zero, 0) == 0;
}
