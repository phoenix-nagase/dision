# SCES-02066. ACE.BIN is compared after unpacking. ACE.EXE has
# a Japanese area string even on this disc.
VERSION     := SCES_020.66
REGION_TAG  := SCES
LOAD_ADDR   := 0x80160000
ENTRY       := 0x80176210
ace3_ENTRY  := 0x8002521C
aux_ADDR    := 0x80010000
aux_ENTRY   := 0x80016BE8
aux_GP      := 0
aux_AREA    := SLPS
OVL_ADDR    := 0x800C9DC0
OVL_GP      := 0x800BA9F4
PROGRAMS    := ace3 aux ovl1 ovl2 ovl3 ovl4 ovl5
