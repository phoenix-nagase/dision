# Assembly inventory

## Japanese Rev 1

The linked images contain **977,920 tracked code bytes** in 3,049 entries.
Matching C accounts for 967,616 bytes in 2,914 entries. The remaining
**10,304 bytes in 135 entries** are preserved as assembly and records
embedded in the code region. The tracker credits both groups. An entry
may be an internal label or a record, so these counts do not describe
3,049 separate source functions.

The classifications below are reconstruction decisions based on the
retail instructions. Original source listings could establish whether
a particular sequence came from an assembly file or an inline macro.
The build still takes retained bytes from the user's own images.

## Standalone assembly

The [boot inventory](../config/jpn1/hasm.main.tsv) and
[resident inventory](../config/jpn1/hasm.ace3.tsv) identify each span by
program, linked address, name and size. The boot program contributes
472 bytes, and the resident program contributes 8,176 bytes. All overlay
code is in C.

| Group | Boot | Resident | Entries | Bytes |
| --- | ---: | ---: | ---: | ---: |
| BIOS trampolines | 20 | 40 | 60 | 720 |
| Critical section traps | 2 | 2 | 4 | 64 |
| Startup labels | 4 | 4 | 8 | 384 |
| Patch routines and fragments | 0 | 13 | 13 | 1,004 |
| Geometry Transformation Engine routines | 0 | 36 | 36 | 4,480 |
| LIBPRESS variable-length decoding | 0 | 2 | 2 | 892 |
| ULZ decoder and embedded dispatch table | 0 | 1 | 1 | 1,064 |
| ULZ block prefix | 0 | 1 | 1 | 16 |
| SDK identification records | 1 | 2 | 3 | 24 |
| **Total** | **27** | **101** | **128** | **8,648** |

Each 12-byte BIOS trampoline jumps to vector `A0`, `B0` or `C0` and sets
the selector in the delay slot. The critical section services use
`syscall`. Startup labels cover the runtime hook, initialization and
transfer of control. The patch group contains firmware calls, installers
and the fragments they copy.

The geometry routines use direct coprocessor register transfers,
explicit instruction spacing and private register conventions. The
`VectorNormal` family shares a register-based core. The pair at
`800A70E8` and `800A7138` reads and writes projection distance register
`H`. The two LIBPRESS entries use trapping signed additions and explicit
register scheduling in the variable-length decoder.

### SDK records

Three eight-byte records begin with `Ps`. Each starts an SDK object
before its first callable entry. The identifier following the prefix
is 9 for the geometry library and 0 for the API library. The last
halfword is 0x45 in the resident program and 0x43 in the boot program.
The same layout and library identifiers occur in Ace Combat 2. The
intervening fields are left uninterpreted.

| Program | Record | Following entry |
| --- | --- | --- |
| Resident | `800A6268` | `InitGeom` at `800A6270` |
| Resident | `800AF2F8` | `_96_remove` at `800AF300` |
| Boot | `8012D008` | `_96_remove` at `8012D010` |

These records have no return sequence. No direct jump, call or literal
pointer to any of the three was found in the six images. They remain in
the original code denominator and receive no additional data credit.

### ULZ block

The [resident decoder](runtime.md#resident-ulz-decompression) at
`800AFD08` dispatches through the inline table at `800AFD30`. Its handlers
use trapping arithmetic, register-based dispatch and explicit delays.
The same object contains the incremental decoding entries.

The preceding 16 bytes at `800AFCF8` are the least certain classification.
The entry reads a word through `a0` into `v1`, writes zero to `v0`, then
overwrites that zero with −1 in the return delay slot. Its zero assignment
uses the same immediate form as the end of this block at `800B0124`.
Across all six images the only other occurrence of that instruction with
the same destination is in `SquareRoot0`. The unused write has no alternate
entry established by a direct jump or literal pointer.

In the earlier Japanese release and the US and European releases, this
sequence occurs once and travels with the entire 1,080-byte block.
All 14 changed words in each comparison resolve to internal jumps, table
addresses or the decoder's shared context. The instruction pattern,
discarded result and consistent placement support retaining the prefix
with the assembly decoder. Its original purpose and callers remain
unknown. Revisit this decision if an object boundary, caller or credible
compiler output points to an independent C routine.

## Assembly retained in SDK source units

Seven additional entries are marked `HASM` at their inclusion sites.
Their [review records](../drafts/parked.txt) identify the owning program.

| Routine | Entries | Bytes | Evidence |
| --- | ---: | ---: | --- |
| `setjmp`, `longjmp` | 4 | 240 | Mirrored transfer of 12 caller registers |
| `_ExitCard` | 1 | 112 | Firmware patch convention with a global return slot |
| `RotMatrix`, `RotMatrixYXZ` | 2 | 1,304 | Shared angle sequence and split reads of the multiply result |
| **Total** | **7** | **1,656** | |

Both context pairs match the corresponding Ace Combat 2 instructions
byte for byte. They save or restore the stack pointer and return address
along with the saved registers. The restore path returns the supplied
value even when zero.

`_ExitCard` saves the return address through `800CBC88`, calls BIOS vector
`B0` with selector `56` and copies 12 bytes. The save and restore patterns
also occur in the card and GTE patch installers. The corresponding AC2
routine uses different scheduling.

Each rotation matches its AC2 counterpart after accounting for six
table references and three jumps. Together they contain all six branches
in the tracked code that test a just-negated angle for nonnegativity
and target the instruction immediately after the delay slot. Both
paths reach the same instruction after masking the angle. Each routine
has 14 multiplies and 15 static reads of LO because the last result can
be consumed on different paths. This supports a shared assembly macro.
It does not establish the language of the surrounding source file.

## Verification

Run `make split`, `make` and `make progress` with the local reference disc.
Check the program, name, address and size against the
[report](../progress/SLPS_020.20_rev1.json). Unlisted standalone symbols
stay unmatched. A stale or duplicate record fails report generation.
The tracker tests reconcile the two groups with total code coverage.
C coverage and non-asset data progress remain separate measures.

## International releases

The US and European inventories describe the same set of retained spans
at different addresses. They use the same evidence rules as the Japanese
inventory. The local tracker counts these spans separately from matching C.

| Program | US | Europe | Entries per release | Bytes per release |
| --- | --- | --- | ---: | ---: |
| Boot | [US boot](../config/usa/hasm.main.tsv) | [European boot](../config/eur/hasm.main.tsv) | 30 | 808 |
| Resident | [US resident](../config/usa/hasm.ace3.tsv) | [European resident](../config/eur/hasm.ace3.tsv) | 104 | 9,688 |
| Auxiliary | [US auxiliary](../config/usa/hasm.aux.tsv) | [European auxiliary](../config/eur/hasm.aux.tsv) | 17 | 652 |

The boot group contains 22 BIOS trampolines, two critical section traps,
the API record, two context routines and three startup spans. Two
trampolines select A0 services 51 and 71 (hexadecimal). The boot API
record ends in 0x45.

The entry point clears BSS, sets the stack and global pointers, saves
the return address in BSS, calls `InitHeap` and transfers control to
`main`. It traps if `main` returns. The call at `80163590` in both
images enters the first of two adjacent runtime hook walkers.

Both walkers save `s0`, `s1` and `ra` at offsets 4, 8 and 12 within a
16-byte frame. That uses the space normally reserved for outgoing
arguments. They call through `t0` and decrement the count in the delay
slot. Each loads the start of the data section and a two-instruction
linker constant of zero for the count. The loops therefore call no hooks
in these images. The paired register convention and link-time table
setup support retaining them with startup assembly. The second walker
tests the same flag with the opposite condition. Its caller is unknown.

The auxiliary executable has nine BIOS trampolines, two critical section
traps, the API record, both context routines and the same three startup
roles. Its entry is `80016BDC` in the US and `80016BE8` in Europe. The
first hook walker, `__main`, loads the start of the TIM as its table
pointer. Its zero count skips the loop, so it never calls image data.

In the resident program the startup labels, vector normalization paths,
adjacent BIOS calls and API record have distinct boundaries. Intervening
alignment words stay outside the inventory. The resident copy of the
context pair, both rotation routines and the card exit patch are standalone
spans here. The Japanese build includes these in C units.

Comparing each resident inventory with Japanese Rev 1 leaves 106 changed
words per release. They resolve to 37 jumps or calls, 66 address operands
and three ULZ dispatch entries. Each dispatch entry still points to the
same offset within the decoder. The projection distance accessors and the
decoder keep their shared Japanese symbol names. Use the address column
for their local addresses.
