# Original Japanese pressing. The boot executable is identical to Rev 1.
include config/jpn1/region.mk
BOOT_LAYOUT := jpn1
OVL_ADDR    := 0x800CC018
OVL_GP      := 0x800BCBA0
ASM_PROGRAMS := ace3 ovl1 ovl2
