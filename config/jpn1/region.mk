# Per-release settings for the Makefile, Ace Combat 3: Electrosphere (Japan,
# Rev 1), SLPS-02020. The boot file's name, its entry point and the region
# string of the PS-X EXE headers (tools/psxexe.py); the game program's entry
# point; the overlays' slot (the end of the game program's cleared data) and
# the game's $gp, which the overlays' made-up headers carry
# (scripts/ac3disc.py writes the same).
VERSION     := SLPS_020.20
ENTRY       := 0x801255AC
REGION_TAG  := SLPS
ace3_ENTRY  := 0x8002572C
OVL_ADDR    := 0x800CBFE8
OVL_GP      := 0x800BCB74
