#include "common.h"

/* These labels point into the save menu, separate from the record viewer. */
extern char saveMissionText00[], saveMissionText01[], saveMissionText02[];
extern char saveMissionText03[], saveMissionText04[], saveMissionText05[];
extern char saveMissionText06[], saveMissionText07[], saveMissionText08[];
extern char saveMissionText09[], saveMissionText10[], saveMissionText11[];
extern char saveMissionText12[], saveMissionText13[], saveMissionText14[];
extern char saveMissionText15[], saveMissionText16[], saveMissionText17[];
extern char saveMissionText18[], saveMissionText19[], saveMissionText20[];
extern char saveMissionText21[], saveMissionText22[], saveMissionText23[];
extern char saveMissionText24[], saveMissionText25[], saveMissionText26[];
extern char saveMissionText27[], saveMissionText28[], saveMissionText29[];
extern char saveMissionText30[], saveMissionText31[], saveMissionText32[];
extern char saveMissionText33[], saveMissionText34[], saveMissionText35[];
extern char saveMissionText36[], saveMissionText37[], saveMissionText38[];
extern char saveMissionText39[], saveMissionText40[], saveMissionText41[];
extern char saveMissionText42[], saveMissionText43[], saveMissionText44[];
extern char saveMissionText45[], saveMissionText46[], saveMissionText47[];
extern char saveMissionText48[], saveMissionText50[], saveMissionText51[];
extern char saveMissionText52[], saveMissionText53[], saveMissionText54[];
extern char saveMissionText55[], saveMissionText56[], saveMissionText57[];
extern char saveMissionText58[], saveMissionText59[], saveFactionText00[];
extern char saveFactionText01[], saveFactionText02[], saveFactionText03[];
extern char saveFactionText04[], saveFactionText05[], saveDifficultyText00[];
extern char saveDifficultyText01[], saveDifficultyText02[], saveDifficultyText03[];

char *saveMissionNames[61] = {
    saveMissionText00, saveMissionText01, saveMissionText02, saveMissionText03,
    saveMissionText04, saveMissionText05, saveMissionText06, saveMissionText07,
    saveMissionText08, saveMissionText09, saveMissionText10, saveMissionText11,
    saveMissionText12, saveMissionText13, saveMissionText14, saveMissionText15,
    saveMissionText16, saveMissionText17, saveMissionText18, saveMissionText19,
    saveMissionText20, saveMissionText21, saveMissionText22, saveMissionText23,
    saveMissionText24, saveMissionText25, saveMissionText26, saveMissionText27,
    saveMissionText28, saveMissionText29, saveMissionText30, saveMissionText31,
    saveMissionText32, saveMissionText33, saveMissionText34, saveMissionText35,
    saveMissionText36, saveMissionText37, saveMissionText38, saveMissionText39,
    saveMissionText40, saveMissionText41, saveMissionText42, saveMissionText43,
    saveMissionText44, saveMissionText45, saveMissionText46, saveMissionText47,
    saveMissionText48, saveMissionText19, saveMissionText50, saveMissionText51,
    saveMissionText52, saveMissionText53, saveMissionText54, saveMissionText55,
    saveMissionText56, saveMissionText57, saveMissionText58, saveMissionText59,
    saveMissionText19,
};

char *saveFactionNames[6] = {
    saveFactionText00, saveFactionText01, saveFactionText02, saveFactionText03,
    saveFactionText04, saveFactionText05,
};

u8 saveMissionFactions[61] = {
    1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 5, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 3, 3, 3, 3, 3, 2, 2, 2, 2, 2, 3, 3, 3,
    3, 5, 2, 2, 2, 2, 1, 2, 2, 3, 3, 5, 5,
};

char *saveDifficultyNames[4] = {
    saveDifficultyText00, saveDifficultyText01, saveDifficultyText02, saveDifficultyText03,
};

char *saveShortDifficultyNames[2] = {
    saveDifficultyText00, saveDifficultyText01,
};
