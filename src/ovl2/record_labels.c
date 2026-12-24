#include "common.h"

/* Keep the text in the overlay string pool. Slots 19, 49 and 60 share a label. */
extern const char recordMissionText00[], recordMissionText01[], recordMissionText02[];
extern const char recordMissionText03[], recordMissionText04[], recordMissionText05[];
extern const char recordMissionText06[], recordMissionText07[], recordMissionText08[];
extern const char recordMissionText09[], recordMissionText10[], recordMissionText11[];
extern const char recordMissionText12[], recordMissionText13[], recordMissionText14[];
extern const char recordMissionText15[], recordMissionText16[], recordMissionText17[];
extern const char recordMissionText18[], recordMissionText19[], recordMissionText20[];
extern const char recordMissionText21[], recordMissionText22[], recordMissionText23[];
extern const char recordMissionText24[], recordMissionText25[], recordMissionText26[];
extern const char recordMissionText27[], recordMissionText28[], recordMissionText29[];
extern const char recordMissionText30[], recordMissionText31[], recordMissionText32[];
extern const char recordMissionText33[], recordMissionText34[], recordMissionText35[];
extern const char recordMissionText36[], recordMissionText37[], recordMissionText38[];
extern const char recordMissionText39[], recordMissionText40[], recordMissionText41[];
extern const char recordMissionText42[], recordMissionText43[], recordMissionText44[];
extern const char recordMissionText45[], recordMissionText46[], recordMissionText47[];
extern const char recordMissionText48[], recordMissionText50[], recordMissionText51[];
extern const char recordMissionText52[], recordMissionText53[], recordMissionText54[];
extern const char recordMissionText55[], recordMissionText56[], recordMissionText57[];
extern const char recordMissionText58[], recordMissionText59[], recordGroupText0[];
extern const char recordGroupText1[], recordGroupText2[], recordGroupText3[];
extern const char recordGroupText4[], recordGroupText5[];

/* Same byte sequence as pictureSelectionIds, stored separately. */
u8 recordSelectionIds[20] = {
    2, 4, 6, 7, 8, 9, 10, 11, 12, 16,
    18, 19, 21, 23, 25, 27, 28, 30, 0, 0,
};

const char *recordMissionNames[61] = {
    recordMissionText00, recordMissionText01, recordMissionText02, recordMissionText03,
    recordMissionText04, recordMissionText05, recordMissionText06, recordMissionText07,
    recordMissionText08, recordMissionText09, recordMissionText10, recordMissionText11,
    recordMissionText12, recordMissionText13, recordMissionText14, recordMissionText15,
    recordMissionText16, recordMissionText17, recordMissionText18, recordMissionText19,
    recordMissionText20, recordMissionText21, recordMissionText22, recordMissionText23,
    recordMissionText24, recordMissionText25, recordMissionText26, recordMissionText27,
    recordMissionText28, recordMissionText29, recordMissionText30, recordMissionText31,
    recordMissionText32, recordMissionText33, recordMissionText34, recordMissionText35,
    recordMissionText36, recordMissionText37, recordMissionText38, recordMissionText39,
    recordMissionText40, recordMissionText41, recordMissionText42, recordMissionText43,
    recordMissionText44, recordMissionText45, recordMissionText46, recordMissionText47,
    recordMissionText48, recordMissionText19, recordMissionText50, recordMissionText51,
    recordMissionText52, recordMissionText53, recordMissionText54, recordMissionText55,
    recordMissionText56, recordMissionText57, recordMissionText58, recordMissionText59,
    recordMissionText19,
};

const char *recordGroupNames[6] = {
    recordGroupText0, recordGroupText1, recordGroupText2,
    recordGroupText3, recordGroupText4, recordGroupText5,
};

/* Same indices as the save screen. The record screen computes its group
 * independently in selectMenuStageGroup. */
u8 recordMissionFactions[61] = {
    1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 5, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 3, 3, 3, 3, 3, 2, 2, 2, 2, 2, 3, 3, 3,
    3, 5, 2, 2, 2, 2, 1, 2, 2, 3, 3, 5, 5,
};
