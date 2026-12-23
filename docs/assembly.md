# Assembly inventory for Japanese Rev 1

At `6a2a68f`, the tracker counts 231 entries without matching C.
This inventory covers **128 entries totaling 8,648 bytes** in the
assembly category. The other 103 entries are pending game and SDK
functions tracked separately.

The boot program (`main`) accounts for 27 of the 128 entries and 472
bytes. The resident game (`ace3`) accounts for 101 entries and 8,176
bytes. None of these entries belong to the overlays.

An entry can be a label inside a routine or even data. The groups
below describe the evidence for each span. They give no credit toward
matching C and leave open which routines were originally handwritten.

## What the entries contain

| Group | `main` entries | `ace3` entries | Total entries | Bytes |
| --- | ---: | ---: | ---: | ---: |
| BIOS trampolines | 20 | 40 | 60 | 720 |
| Critical section traps | 2 | 2 | 4 | 64 |
| Startup labels | 4 | 4 | 8 | 384 |
| Patch routines and fragments | 0 | 13 | 13 | 1,004 |
| Geometry Transformation Engine (GTE) routines | 0 | 36 | 36 | 4,480 |
| LIBPRESS variable-length decoding | 0 | 2 | 2 | 892 |
| Dispatch with inline table | 0 | 1 | 1 | 1,064 |
| Possible SDK metadata | 1 | 2 | 3 | 24 |
| Unresolved | 0 | 1 | 1 | 16 |
| **Total** | **27** | **101** | **128** | **8,648** |

Each 12-byte BIOS trampoline jumps to vector `A0`, `B0` or `C0` and sets
the service selector in the delay slot. `EnterCriticalSection` and
`ExitCriticalSection` use `syscall` in both programs. Each program also
has four `crt0` labels (`__main`, `stup2`, `stup1` and `stup0`).
The patch group includes installers, code they copy and firmware
trampolines for memory cards, controllers and the GTE.

The GTE group includes direct coprocessor register access and the
`VectorNormal` family, which passes values between routines in registers.
At `800A70E8` and `800A7138`, a pair of short routines reads and writes
the GTE projection distance register `H`. The two LIBPRESS entries,
`DecDCTvlcSize2` and `DecDCTvlc2`, use signed `addi` instructions.

In `ace3`, the dispatch routine at `800AFD08` jumps through an embedded
pointer table at `800AFD30`. Its 1,064 bytes include that table. Direct
calls come from `ace3`, `ovl1` and `ovl2`.

## Four entries with uncertain roles

Three eight-byte spans begin with `Ps` at SDK object boundaries. Each
precedes a known callable entry and has no return instruction. They may
be SDK identification records.

| Program | Candidate address | Following entry |
| --- | --- | --- |
| `ace3` | `800A6268` | `InitGeom` at `800A6270` |
| `ace3` | `800AF2F8` | `_96_remove` at `800AF300` |
| `main` | `8012D008` | `_96_remove` at `8012D010` |

The 16 bytes at `800AFCF8` in `ace3` remain unresolved. The code loads a
word through the first argument into `v1` without using it locally. It
sets `v0` to zero, then overwrites it with −1 in the return delay slot.
Its purpose and relationship to the following dispatch routine are unknown.

A search of all six program images found no literal pointers or direct
`j` or `jal` instructions targeting any of these four addresses. Indirect
access is still possible.

## Checking an entry

Look up `main/asm` or `ace3/asm` in the [progress report](../progress/SLPS_020.20_rev1.json).
Each function record gives the name, byte size and virtual address in
decimal. The [boot split](../config/jpn1/main.yaml) and
[resident split](../config/jpn1/ace3.yaml) identify the assembly objects
by file offset. After `make split`, search for the label in the generated
assembly under `asm/jpn1/main` or `asm/jpn1/ace3`.

For this inventory, each label's program, address, name and length were
checked against the report and its bytes against the linked text image.
The grouping uses object boundaries, instructions and register usage.
