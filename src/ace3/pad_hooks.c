#include "common.h"

/* _patch_pad installs the two BIOS entry points used by EnablePAD and DisablePAD. */
void (*padEnableHook)(void);
void (*padDisableHook)(void);

/* _remove_ChgclrPAD saves ra across its BIOS calls. */
u32 padClearSavedReturn;
