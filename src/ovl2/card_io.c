#include "common.h"
#include "psyq/libapi.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
#include "ovl2/panel.h"

extern char menuCardDirectoryPattern[];

INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/card_io", menuCardDirectoryPattern);

int scanMenuCardDirectory(int idx)
{
    char name[16];
    struct DIRENTRY ent;
    int n;

    if (stopMenuCardPollingAndCheckIdle() == 0)
        return -1;
    n = 0;
    sprintf(name, menuCardDirectoryPattern, (OVL2_DF0->freeBlocks[idx] = 0xF, idx));
    if (firstfile(name, &ent)) {
        do {
            strcpy(OVL2_DF0->directoryNames[idx][n], ent.name);
            OVL2_DF0->freeBlocks[idx] -= (ent.size + 0x1FFF) / 0x2000;
            n++;
        } while (nextfile(&ent));
    }
    OVL2_DF0->directoryEntryCount[idx] = n;
    resetMenuCardPorts();
    return (short)OVL2_DF0->freeBlocks[idx];
}

int stepAccountIndexRead(int a, int b)
{
    int r, s, seed, n;
    int *q;

    if (stopMenuCardPollingAndCheckIdle() == 0) {
        return 0;
    }
    if (OVL2_DF0->retryCountInitialized == 0) {
        OVL2_DF0->retryCountInitialized = 1;
        OVL2_DF0->retryCount = 0;
    }
    if (OVL2_DF0->transferPending == 0) {
        r = open((char *)OVL2_DF0 + (a * 26 + 0x2B4), 0x8001);
        OVL2_DF0->fileDescriptor = r;
        if (r == -1) {
            if (OVL2_DF0->retryCount < 3) {
                OVL2_DF0->retryCount = OVL2_DF0->retryCount + 1;
                return 0;
            }
            resetMenuCardPorts();
            OVL2_DF0->retryCountInitialized = 0;
            return -1;
        }
        func_800AF3E8(r, 0x280, 0);
        read(OVL2_DF0->fileDescriptor, OVL2_DF0->accountIndex, sizeof(McAccountIndex));
        OVL2_DF0->transferPending = 1;
    }
    s = pollMenuCardEvent(a, 0);
    if (s == -1) {
        return 0;
    }
    close(OVL2_DF0->fileDescriptor);
    OVL2_DF0->transferPending = 0;
    seed = 0x41434533;
    q = OVL2_DF0->accountIndex->words;
    q++;
    n = 0x1E;
    do {
        seed ^= *q++;
    } while (--n >= 0);
    if (OVL2_DF0->accountIndex->fields.checksum != seed || OVL2_DF0->accountIndex->fields.tag != 0x990426) {
        resetMenuCardPorts();
        OVL2_DF0->retryCountInitialized = 0;
        return 2;
    }
    if (s != 0) {
        if (OVL2_DF0->retryCount < 3) {
            OVL2_DF0->retryCount = OVL2_DF0->retryCount + 1;
            return 0;
        }
        OVL2_DF0->retryCountInitialized = 0;
        resetMenuCardPorts();
        return -1;
    }
    OVL2_DF0->retryCountInitialized = 0;
    if (b == 1) {
        resetMenuCardPorts();
    }
    return 1;
}

int stepAccountReads(int a, int b)
{
    int r, s, seed, n;
    int *q;

    if (stopMenuCardPollingAndCheckIdle() == 0) {
        return 0;
    }
    if ((OVL2_DF0->accountIndex->fields.occupied >> OVL2_DF0->readSlot) & 1) {
        if (stopMenuCardPollingAndCheckIdle() == 0) {
            return 0;
        }
        if (OVL2_DF0->retryCountInitialized == 0) {
            OVL2_DF0->retryCountInitialized = 1;
            OVL2_DF0->retryCount = 0;
        }
        if (OVL2_DF0->transferPending == 0) {
            r = open((char *)OVL2_DF0 + (a * 26 + 0x2B4), 0x8001);
            OVL2_DF0->fileDescriptor = r;
            if (r == -1) {
                if (OVL2_DF0->retryCount < 3) {
                    OVL2_DF0->retryCount = OVL2_DF0->retryCount + 1;
                    return 0;
                }
                resetMenuCardPorts();
                OVL2_DF0->retryCountInitialized = 0;
                OVL2_DF0->readSlot = 0;
                return -1;
            }
            func_800AF3E8(r, OVL2_DF0->readSlot * 0x480 + 0x300, 0);
            read(OVL2_DF0->fileDescriptor, OVL2_DF0->accounts[OVL2_DF0->readSlot], 0x480);
            OVL2_DF0->transferPending = 1;
        }
        s = pollMenuCardEvent(a, 0);
        if (s == -1) {
            return 0;
        }
        close(OVL2_DF0->fileDescriptor);
        OVL2_DF0->transferPending = 0;
        if (s != 0) {
            if (OVL2_DF0->retryCount < 3) {
                OVL2_DF0->retryCount = OVL2_DF0->retryCount + 1;
                return 0;
            }
            resetMenuCardPorts();
            OVL2_DF0->retryCountInitialized = 0;
            OVL2_DF0->readSlot = 0;
            return -1;
        }
        seed = 0x41434533;
        q = (int *)OVL2_DF0->accounts[OVL2_DF0->readSlot];
        q++;
        n = 0x11E;
        do {
            seed ^= *q++;
        } while (--n >= 0);
        if (OVL2_DF0->accounts[OVL2_DF0->readSlot]->checksum != seed) {
            resetMenuCardPorts();
            OVL2_DF0->retryCountInitialized = 0;
            OVL2_DF0->readSlot = 0;
            return 2;
        }
    }
    if (OVL2_DF0->readSlot < 2) {
        OVL2_DF0->readSlot = OVL2_DF0->readSlot + 1;
        return 0;
    }
    OVL2_DF0->readSlot = 0;
    if (b == 1) {
        resetMenuCardPorts();
    }
    return 1;
}

int stepSaveRecordReads(int a, int b, int c)
{
    int r, s, seed, n, u, t;
    int *q;

    if (stopMenuCardPollingAndCheckIdle() == 0) {
        return 0;
    }
    if (((short)OVL2_DF0->accounts[b]->saveMask >> OVL2_DF0->readSlot) & 1) {
        if (stopMenuCardPollingAndCheckIdle() == 0) {
            return 0;
        }
        if (OVL2_DF0->retryCountInitialized == 0) {
            OVL2_DF0->retryCountInitialized = 1;
            OVL2_DF0->retryCount = 0;
        }
        if (OVL2_DF0->transferPending == 0) {
            r = open((char *)OVL2_DF0 + (a * 26 + 0x2B4), 0x8001);
            OVL2_DF0->fileDescriptor = r;
            if (r == -1) {
                if (OVL2_DF0->retryCount < 3) {
                    OVL2_DF0->retryCount = OVL2_DF0->retryCount + 1;
                    return 0;
                }
                OVL2_DF0->retryCountInitialized = 0;
                resetMenuCardPorts();
                OVL2_DF0->readSlot = 0;
                return -1;
            }
            u = OVL2_DF0->readSlot * 0x180;
            t = b * 0x900 + 0x1080;
            func_800AF3E8(r, u + t, 0);
            read(OVL2_DF0->fileDescriptor, OVL2_DF0->saveRecords[OVL2_DF0->readSlot], 0x180);
            OVL2_DF0->transferPending = 1;
        }
        s = pollMenuCardEvent(a, 0);
        if (s == -1) {
            return 0;
        }
        close(OVL2_DF0->fileDescriptor);
        OVL2_DF0->transferPending = 0;
        if (s != 0) {
            if (OVL2_DF0->retryCount < 3) {
                OVL2_DF0->retryCount = OVL2_DF0->retryCount + 1;
                return 0;
            }
            OVL2_DF0->retryCountInitialized = 0;
            resetMenuCardPorts();
            OVL2_DF0->readSlot = 0;
            return -1;
        }
        seed = 0x41434533;
        q = (int *)OVL2_DF0->saveRecords[OVL2_DF0->readSlot];
        q++;
        n = 0x5E;
        do {
            seed ^= *q++;
        } while (--n >= 0);
        if (OVL2_DF0->saveRecords[OVL2_DF0->readSlot]->checksum != seed) {
            resetMenuCardPorts();
            OVL2_DF0->retryCountInitialized = 0;
            OVL2_DF0->readSlot = 0;
            return 2;
        }
    }
    if (OVL2_DF0->readSlot < 6) {
        OVL2_DF0->readSlot = OVL2_DF0->readSlot + 1;
        return 0;
    }
    if (c == 1) {
        resetMenuCardPorts();
    }
    OVL2_DF0->retryCountInitialized = 0;
    OVL2_DF0->readSlot = 0;
    return 1;
}

int stepSaveHeaderWrite(int a, int b)
{
    int r, s;

    if (stopMenuCardPollingAndCheckIdle() == 0) {
        return 0;
    }
    if (OVL2_DF0->retryCountInitialized == 0) {
        OVL2_DF0->retryCountInitialized = 1;
        OVL2_DF0->retryCount = 0;
    }
    if (OVL2_DF0->transferPending == 0) {
        r = open((char *)OVL2_DF0 + (a * 26 + 0x2B4), 0x8002);
        OVL2_DF0->fileDescriptor = r;
        if (r == -1) {
            if (OVL2_DF0->retryCount < 3) {
                OVL2_DF0->retryCount = OVL2_DF0->retryCount + 1;
                return 0;
            }
            resetMenuCardPorts();
            OVL2_DF0->retryCountInitialized = 0;
            return -1;
        }
        write(r, cardHeader, sizeof(CardHeader));
        OVL2_DF0->transferPending = 1;
    }
    s = pollMenuCardEvent(a, 0);
    if (s == -1) {
        return 0;
    }
    close(OVL2_DF0->fileDescriptor);
    OVL2_DF0->transferPending = 0;
    if (s != 0) {
        if (OVL2_DF0->retryCount < 3) {
            OVL2_DF0->retryCount = OVL2_DF0->retryCount + 1;
            return 0;
        }
        OVL2_DF0->retryCountInitialized = 0;
        resetMenuCardPorts();
        return -1;
    }
    if (b == 1) {
        resetMenuCardPorts();
    }
    return 1;
}

int stepAccountIndexWrite(int a, int b, int c)
{
    int r, s, seed, n;
    int *q;

    if (stopMenuCardPollingAndCheckIdle() == 0) {
        return 0;
    }
    if (OVL2_DF0->retryCountInitialized == 0) {
        OVL2_DF0->retryCountInitialized = 1;
        OVL2_DF0->retryCount = 0;
    }
    if (OVL2_DF0->transferPending == 0) {
        if (b >= 0) {
            OVL2_DF0->accountIndex->fields.occupied |= 1 << b;
            OVL2_DF0->accountIndex->fields.writeCount = OVL2_DF0->accountIndex->fields.writeCount + 1;
        } else {
            OVL2_DF0->accountIndex->fields.occupied = 0;
            OVL2_DF0->accountIndex->fields.writeCount = 0;
        }
        seed = 0x41434533;
        q = OVL2_DF0->accountIndex->words;
        q++;
        n = 0x1E;
        do {
            seed ^= *q++;
        } while (--n >= 0);
        r = open((char *)OVL2_DF0 + (a * 26 + 0x2B4), ((OVL2_DF0->accountIndex->fields.checksum = seed), 0x8002));
        OVL2_DF0->fileDescriptor = r;
        if (r == -1) {
            if (OVL2_DF0->retryCount < 3) {
                OVL2_DF0->retryCount = OVL2_DF0->retryCount + 1;
                return 0;
            }
            resetMenuCardPorts();
            OVL2_DF0->retryCountInitialized = 0;
            return -1;
        }
        func_800AF3E8(r, 0x280, 0);
        write(OVL2_DF0->fileDescriptor, OVL2_DF0->accountIndex, sizeof(McAccountIndex));
        OVL2_DF0->transferPending = 1;
    }
    s = pollMenuCardEvent(a, 0);
    if (s == -1) {
        return 0;
    }
    close(OVL2_DF0->fileDescriptor);
    OVL2_DF0->transferPending = 0;
    if (s != 0) {
        if (OVL2_DF0->retryCount < 3) {
            OVL2_DF0->retryCount = OVL2_DF0->retryCount + 1;
            return 0;
        }
        resetMenuCardPorts();
        OVL2_DF0->retryCountInitialized = 0;
        return -1;
    }
    if (c == 1) {
        resetMenuCardPorts();
    }
    return 1;
}

int stepAccountWrite(int a, int b, int c, int d)
{
    int r, s, seed, n;
    int *q;

    if (stopMenuCardPollingAndCheckIdle() == 0) {
        return 0;
    }
    if (OVL2_DF0->retryCountInitialized == 0) {
        OVL2_DF0->retryCountInitialized = 1;
        OVL2_DF0->retryCount = 0;
    }
    if ((unsigned int)c < 6) {
        OVL2_DF0->workingAccount->selectedSaveSlot = c;
        OVL2_DF0->workingAccount->saveMask = OVL2_DF0->accounts[b]->saveMask;
        OVL2_DF0->workingAccount->saveMask |= 1 << c;
    } else if (c == 6) {
        OVL2_DF0->workingAccount->selectedSaveSlot = 0;
        OVL2_DF0->workingAccount->saveMask = 0;
    }
    if (OVL2_DF0->transferPending == 0) {
        seed = 0x41434533;
        q = (int *)OVL2_DF0->workingAccount;
        q++;
        n = 0x11E;
        do {
            seed ^= *q++;
        } while (--n >= 0);
        r = open((char *)OVL2_DF0 + (a * 26 + 0x2B4), ((*(int *)OVL2_DF0->workingAccount = seed), 0x8002));
        OVL2_DF0->fileDescriptor = r;
        if (r == -1) {
            if (OVL2_DF0->retryCount < 3) {
                OVL2_DF0->retryCount = OVL2_DF0->retryCount + 1;
                return 0;
            }
            resetMenuCardPorts();
            OVL2_DF0->retryCountInitialized = 0;
            return -1;
        }
        func_800AF3E8(r, b * 0x480 + 0x300, 0);
        write(OVL2_DF0->fileDescriptor, OVL2_DF0->workingAccount, 0x480);
        OVL2_DF0->transferPending = 1;
    }
    s = pollMenuCardEvent(a, 0);
    if (s == -1) {
        return 0;
    }
    close(OVL2_DF0->fileDescriptor);
    OVL2_DF0->transferPending = 0;
    if (s != 0) {
        if (OVL2_DF0->retryCount < 3) {
            OVL2_DF0->retryCount = OVL2_DF0->retryCount + 1;
            return 0;
        }
        OVL2_DF0->retryCountInitialized = 0;
        resetMenuCardPorts();
        return -1;
    }
    if (d == 1) {
        resetMenuCardPorts();
    }
    return 1;
}

int stepSaveRecordWrite(int a, int b, int c, int d)
{
    int r, s, seed, n, t, u;
    int *q;

    if (stopMenuCardPollingAndCheckIdle() == 0) {
        return 0;
    }
    if (OVL2_DF0->retryCountInitialized == 0) {
        OVL2_DF0->retryCountInitialized = 1;
        OVL2_DF0->retryCount = 0;
    }
    if (OVL2_DF0->transferPending == 0) {
        seed = 0x41434533;
        q = (int *)OVL2_DF0->workingSave;
        q++;
        n = 0x5E;
        do {
            seed ^= *q++;
        } while (--n >= 0);
        r = open((char *)OVL2_DF0 + (a * 26 + 0x2B4), ((OVL2_DF0->workingSave->checksum = seed), 0x8002));
        OVL2_DF0->fileDescriptor = r;
        if (r == -1) {
            if (OVL2_DF0->retryCount < 3) {
                OVL2_DF0->retryCount = OVL2_DF0->retryCount + 1;
                return 0;
            }
            resetMenuCardPorts();
            OVL2_DF0->retryCountInitialized = 0;
            return -1;
        }
        u = c * 0x180;
        t = b * 0x900 + 0x1080;
        func_800AF3E8(r, u + t, 0);
        write(OVL2_DF0->fileDescriptor, OVL2_DF0->workingSave, 0x180);
        OVL2_DF0->transferPending = 1;
    }
    s = pollMenuCardEvent(a, 0);
    if (s == -1) {
        return 0;
    }
    close(OVL2_DF0->fileDescriptor);
    OVL2_DF0->transferPending = 0;
    if (s != 0) {
        if (OVL2_DF0->retryCount < 3) {
            OVL2_DF0->retryCount = OVL2_DF0->retryCount + 1;
            return 0;
        }
        resetMenuCardPorts();
        OVL2_DF0->retryCountInitialized = 0;
        return -1;
    }
    if (d == 1) {
        resetMenuCardPorts();
    }
    return 1;
}

void setActiveAccountName(const char *arg)
{
    char *p;

    p = (char *)OVL2_DF0->workingAccount;
    strcpy(p + 8, arg);
}
