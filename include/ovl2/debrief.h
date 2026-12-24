#ifndef OVL2_DEBRIEF_H
#define OVL2_DEBRIEF_H

/* The font strings occupy word-aligned slots. Several IDs share a slot. */
typedef struct {
    char labelSAM[4];
    char labelIRBM[8];
    char labelUI4053[8];
    char labelUI4052[8];
    char labelR701[8];
    char labelR808[8];
    char labelR531[8];
    char labelR501[8];
    char labelR505U[8];
    char labelEC17U[8];
    char labelV22B[8];
    char labelAH66B[8];
    char labelB1C[8];
    char labelC17B[8];
    char labelKC777[8];
    char labelUI4054[8];
    char labelX49[8];
    char labelXR900[8];
    char labelR352[8];
    char labelR311[8];
    char labelR103[8];
    char labelR211[8];
    char labelR102[8];
    char labelR201[8];
    char labelR101[8];
    char labelSu43[8];
    char labelSu37[8];
    char labelR201U[8];
    char labelR101U[8];
    char labelF16XFU[8];
    char labelFA18U[8];
    char labelMiG33[8];
    char labelEF2000E[8];
    char labelRF12A2[8];
    char labelXFA36A[8];
    char labelFA32C[8];
    char labelF22C[8];
    char labelAF117X[12];
    char labelF15SMT[12];
    char labelF16XA[8];
    char labelF16XF[8];
    char labelFA18I[8];
    char labelNON[4];
    char labelNONTGT[8];
    char labelMSSL[8];
    char labelGUN[4];
    char labelGROUNDTGT[12];
    char labelAIRTGT[8];
} DebriefLabelText;

extern const DebriefLabelText debriefLabelText;
extern const char *debriefUnitLabels[48];
extern const char *debriefTargetLabels[5];
extern short debriefDurations[2];

/* The rating label and background names share one assembly pool. The
 * bytes after the label and the last name are nonzero and unexplained. */
typedef struct {
    char rating[19];
    unsigned char unknown13;
    struct {
        char name[7];
        unsigned char tail;
    } backgrounds[40];
} DebriefTextPool;

extern const DebriefTextPool debriefTextPool;
extern const char *menuBgNames[40];

#if defined(__clang__) && defined(__mips__)
_Static_assert(__builtin_offsetof(DebriefTextPool, backgrounds) == 0x14, "first background name");
_Static_assert(sizeof(debriefTextPool.backgrounds[0]) == 8, "background name stride");
_Static_assert(sizeof(DebriefTextPool) == 0x154, "debrief text pool");
#endif

#endif
