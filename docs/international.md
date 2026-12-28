# Ace Combat 3 International

The US and European discs share a boot format and a resident program with
five overlays. Each disc supplies its own inputs. The build verifies the
unpacked images, so the packed game and the stream archive remain separate
from C reconstruction.

## Regional differences

| Location | US | Europe |
|---|---|---|
| Boot decoder | `801641D0` | `801641E4` |
| Video mode call in device initialization | `800257B0`, mode 0 | `80025650`, mode 1 |
| HUD timer | `8005BAD8`, 30 ticks per second | `8005B908`, 25 ticks per second |
| Scene table used by dispatch | `800AE918` | `800AE544` |
| Overlay slot | `800CA908` | `800C9DC0` |

The three boot routines share [one C file](../src/international/psy.c).
The boot loader's nine direct jump and call fields relocate between discs.

The Japanese `drawHudTimer` also reproduces the US instructions in isolation.
The European timer switches display formats at 1,500 ticks instead of 1,800.
It displays hundredths as the remainder modulo 25 times four, tests bit zero
of `frames * 4 / 25` for the normal blink, and places digits at y = 231
instead of 211. These changes reproduce the European body in isolation.
Overlay 5 uses a different clock in its final routine, dividing by 60 in
the US and 50 in Europe before converting seconds to minutes. Choose timing
and coordinates per use. A single global adjustment would miss these differences.

The flight update at `800715FC` (US) and `80071358` (Europe) has two
different sample arguments in the site approach path. The calls to the
sample player pass 90 and 91 in the US, 95 and 98 in Europe. Check argument
values before inferring a change in flight behavior.

## Overlays and archive

Both scene tables use the same ten 16-byte rows by role. Rows 3, 4, 7, 8
and 9 select archive entries 2, 1, 3, 4 and 5 respectively. The end of the
fourth overlay slot lies four bytes past the stored image on both discs.

Overlays 1 and 4 contain tables of five language labels on **both** discs.
The order differs between overlays. In overlay 1, the second entry in the
dispatch table at `800D5EE0` (US) or `800D5940` (Europe) selects the
language screen. The five-label draw functions are `800D13A0` and
`800D0E78` respectively.

When state 0 returns `0x100`, the US dispatcher goes straight to state 2
at `800CB674`. The European dispatcher checks bit 0 of the word at offset
`0x970` from the pointer stored at `800BACD0`. If clear, it selects state 1
at `800CB104` and shows the language screen. If set, it proceeds to state 2.
The state 1 handler sets that bit at `800D1540` on its completion path.
This establishes a difference on that transition. Other entry paths
would need separate verification.

A character spacing routine with a 23-way switch and its string renderer
recur in US overlays 1–4 and European overlays 1, 2 and 4. In overlay 4,
the pair starts at `800CE0C4` and `800CEF8C` in the US, `800CDB24` and
`800CEB68` in Europe. The two bodies together grow from 5,380 to 5,796
bytes. European overlay 3 lacks that full pair. Compare these helpers
separately from overlay-specific logic.

Both `ACE.BPH` tables have 127 entries. Only 24 entries have identical
payloads at the same index and 79 differ in length. The stream tables have
88 US entries and 72 European entries. Keep archive indices and sizes
specific to each disc.

European `ACE.DAT` has 20,672 logical sectors of 2,048 bytes. All but 40
are zero. The remaining sectors contain two repeating patterns. None of
the eight load images contains the filename. The current executable
rebuild needs no bytes from this file. Its runtime purpose is unresolved.
