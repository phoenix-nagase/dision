# Ace Combat 3: Electrosphere decompilation

A matching decompilation of *Ace Combat 3: Electrosphere* (Namco, 1999)
for the PlayStation. The build combines reconstructed C with code and assets
extracted from your disc to reproduce the retail executables byte for byte.

This repository excludes original binaries and assets. Building requires your own
copy of the game.

[Build the game](#building) · [Find a subsystem](docs/source-layout.md) ·
[Runtime notes](docs/runtime.md) · [International differences](docs/international.md) ·
[Run tests](#running-checks-without-a-disc)

## Progress

| Release | Code | Non-asset data | Unit map |
|---|---|---|---|
| Japan Rev 1 (SLPS-02020, `jpn1`) | [![code](https://api.decmp.dev/badge/phoenix-nagase/dision.svg?version=SLPS_020.20_rev1&category=all&measure=matched_code_percent&label=code)](https://decmp.dev/phoenix-nagase/dision?version=SLPS_020.20_rev1&category=all) | [![non-asset data](https://api.decmp.dev/badge/phoenix-nagase/dision.svg?version=SLPS_020.20_rev1&category=nonasset&measure=matched_data_percent&label=non-asset%20data)](https://decmp.dev/phoenix-nagase/dision?version=SLPS_020.20_rev1&category=nonasset) | [ByteMatch](https://bytematch.dev/phoenix-nagase/dision/SLPS_020.20_rev1) |
| Japan original (SLPS-02020, `jpn`) | [![code](https://api.decmp.dev/badge/phoenix-nagase/dision.svg?version=SLPS_020.20&category=all&measure=matched_code_percent&label=code)](https://decmp.dev/phoenix-nagase/dision?version=SLPS_020.20&category=all) | [![non-asset data](https://api.decmp.dev/badge/phoenix-nagase/dision.svg?version=SLPS_020.20&category=nonasset&measure=matched_data_percent&label=non-asset%20data)](https://decmp.dev/phoenix-nagase/dision?version=SLPS_020.20&category=nonasset) | [ByteMatch](https://bytematch.dev/phoenix-nagase/dision/SLPS_020.20) |
| US (SLUS-00972, `usa`) | [![code](https://api.decmp.dev/badge/phoenix-nagase/dision.svg?version=SLUS_009.72&category=all&measure=matched_code_percent&label=code)](https://decmp.dev/phoenix-nagase/dision?version=SLUS_009.72&category=all) | [![non-asset data](https://api.decmp.dev/badge/phoenix-nagase/dision.svg?version=SLUS_009.72&category=nonasset&measure=matched_data_percent&label=non-asset%20data)](https://decmp.dev/phoenix-nagase/dision?version=SLUS_009.72&category=nonasset) | [ByteMatch](https://bytematch.dev/phoenix-nagase/dision/SLUS_009.72) |
| Europe (SCES-02066, `eur`) | [![code](https://api.decmp.dev/badge/phoenix-nagase/dision.svg?version=SCES_020.66&category=all&measure=matched_code_percent&label=code)](https://decmp.dev/phoenix-nagase/dision?version=SCES_020.66&category=all) | [![non-asset data](https://api.decmp.dev/badge/phoenix-nagase/dision.svg?version=SCES_020.66&category=nonasset&measure=matched_data_percent&label=non-asset%20data)](https://decmp.dev/phoenix-nagase/dision?version=SCES_020.66&category=nonasset) | [ByteMatch](https://bytematch.dev/phoenix-nagase/dision/SCES_020.66) |

The badges link to decmp.dev. The code total counts matching C and
[reviewed assembly](docs/assembly.md) for each release. All four releases
cover **100% of tracked code**.

In the Japanese releases, C accounts for **967,616 of 977,920 code bytes** in Rev 1 and **967,780
of 978,084** in the original. Both retain 10,304 bytes of assembly and
embedded records.
After building, `make progress REGION=<region>` prints matching C, retained
assembly and unmatched code bytes by program, then the tracker totals.
It uses the linked build, including code compiled from shared include files.
The badge uses `matched_code_percent`. The report's separate
`complete_code_percent` counts only units whose code **and** data are
both complete.

Non-asset data includes tables, variables and zero-initialized storage.
Rev 1 has **2,382 unresolved bytes** and the original has **2,390**.
The original includes two additional four-byte gaps in the resident
and title images.

### Original Japanese release

The first Japanese pressing (`jpn`) also rebuilds byte for byte. Both
releases now use the same source tree for the boot program, the resident
game and all four overlays. The [resident game](docs/runtime.md#japanese-resident-revisions),
[menus](docs/runtime.md#japanese-menu-revisions) and
[console](docs/runtime.md#console-player-names) preserve their release-specific
behavior. Each report uses its own linked addresses and unit sizes.

### Embedded assets

The game stores graphics, sound and some text inside its executables and
overlays. The build reads these resources from your disc and puts them
back at their original addresses. You don’t need to convert or repack them.

For [display text](docs/runtime.md#shared-text-and-menu-labels), we recover
the pointer tables and selection logic in C. The inventory counts verified
disc text as an asset. Format strings, file paths, diagnostics and keyboard
input tables stay in C.

The [Rev 1](config/jpn1/assets.tsv) and [original](config/jpn/assets.tsv)
inventories each cover 753,506 bytes,
including 12,165 bytes of display text and its verified alignment.
[All data](https://decmp.dev/phoenix-nagase/dision?version=SLPS_020.20_rev1&category=all)
includes those bytes. The [asset category](https://decmp.dev/phoenix-nagase/dision?version=SLPS_020.20_rev1&category=assets)
can show 0% matched even when every asset is present and the build is
byte-identical.

With Python 3.12 and the tools submodule, `python3 scripts/tracker.py`
reads the committed Rev 1 report without a disc. Use `--region jpn`,
`--region usa` or `--region eur` to select another release. Pass an output
path to write the categorized JSON used by the progress trackers.

After a verified build, refresh the corresponding raw report in
[progress/](progress/). For example, the US command is
`python3 tools/objdiff_report.py usa -o progress/SLUS_009.72.json`.
The [progress workflow](.github/workflows/progress.yml) publishes all
four versions on pushes to main. ByteMatch and [recomp.board](https://recomp.fyi/)
read the same objdiff artifacts. The [project manifest](.recomp.json)
lists the supported discs with Japan Rev 1 first.

### Running checks without a disc

With the tools submodule, Python 3.12 and Clang with UndefinedBehaviorSanitizer,
run the same regression scripts as the [audit workflow](.github/workflows/audit.yml).

```sh
make test PYTHON=python3
```

This runs every `scripts/test_*.py` module. The runtime tests compile
selected game functions with synthetic state. Full image verification still requires your own disc.

## Building

Requirements: Python 3.12+, `clang`, `git`, and GNU binutils for
`mipsel-linux-gnu` in `PATH`. On macOS, install `byacc` before building
the CDK compiler.

```sh
git clone --recurse-submodules https://github.com/phoenix-nagase/dision.git
cd dision
python3 -m venv .venv && ./.venv/bin/pip install -r requirements.txt

make setup DISC="/path/to/Ace Combat 3 - Electrosphere (Japan, Asia) (Disc 1) (Rev 1).bin"
make toolchain      # build game and SDK compilers and fetch maspsx
make split          # generate assembly and linker scripts
make                # build and verify
```

`make` ends with `Ace Combat 3: Electrosphere [jpn1] rebuilds byte-identical.`
`make diff` shows where a build diverges and `make progress` prints
detailed counts.

Both Japanese releases use the same boot filename. `make setup` selects the
release by the creation date of the Disc 1 volume. For the original Japanese
release, use the same toolchain and run these commands in the checkout.

```sh
make setup DISC="/path/to/Ace Combat 3 - Electrosphere (Japan) (Disc 1).bin"
make split REGION=jpn
make REGION=jpn
```

You can keep all extractions in one checkout. The default remains `jpn1`.

Japanese verification requires all six programs. The [Rev 1](config/jpn1/images.sha256) and
[original](config/jpn/images.sha256) baselines each pin the six images and their executable forms, including the synthetic overlay
headers. The tracker tests also check code boundaries independently of symbol
names so regional work can rename functions without moving them in Rev 1.

For direct Stagecoach compiler probes, run
`export MASPSX_DIR=scripts/assembler` in this checkout first. This selects
the same driver as Make. It preserves load delays when the next load uses
an explicit `%lo(symbol)` displacement with a freshly loaded base register.

### Ace Combat 3 International

The US (`usa`, SLUS-00972) and European (`eur`, SCES-02066) releases share
the [boot program](src/boot_menu.c), including the International
[PS-Y decoder, word sum and launch routine](src/international/psy.inc).
All four releases share [resident startup](src/ace3/resident_startup.c),
[scene dispatch](src/ace3/scene_dispatch.c),
[controller input and text formatting](src/ace3/pad_and_format.c),
[pad effects](src/ace3/pad_and_cd.c), [CD streaming](src/ace3/stream_playback.c),
[terrain, models and HUD rendering](docs/source-layout.md#resident-program),
[projectiles and effects](src/ace3/projectiles.c),
[flight](src/ace3/player_flight.c) and [cameras](src/ace3/flight_camera.c),
[object steering](src/ace3/object_steering.c),
[controller tables](src/ace3/game_pad.c) and parts of the SDK in both programs.

Both International releases cover **100% of tracked code**. Matching C
accounts for **899,700 of 910,848 bytes** in the US and **893,512 of
904,660 bytes** in Europe. Each retains 11,148 bytes of
[reviewed assembly and embedded records](docs/assembly.md#international-releases).

Each release has its own link maps and embedded resource inventory
([US](config/usa/assets.tsv), [Europe](config/eur/assets.tsv)).
Use `make progress REGION=usa` or `make progress REGION=eur` for the
linked build. To export a local categorized report, run
`python3 scripts/tracker.py --region usa --live build/usa/report.json`
or substitute `eur` in both places.
See the [regional differences](docs/international.md) for timing, overlays
and archive layout.

```sh
make setup DISC="/path/to/disc.bin"
make split REGION=eur
make REGION=eur
```

Use `REGION=usa` for the US disc. [US](config/usa/images.sha256) and
[European](config/eur/images.sha256) verification checks eight images and
their executable forms per release. It checks the original packed `ACE.BIN`
by hash and compares the rebuilt game with the unpacked image. The PS-X
header for the game and the five overlay headers are generated locally.
The build does not repack `ACE.BIN`. The separate `ACE.EXE` retains its
Japanese area string on both discs. Its [display loop](src/international/aux/display.c)
scrolls a six-tile image using the same GPU and interrupt code as the boot program.

Use the existing source file when it fits both versions. Keep small differences
local with `REGION_INTERNATIONAL`, `REGION_USA` or `REGION_EUR`. Put separate
implementations in `src/international/`. Each International release lists its
C files per program in [stagecoach.toml](stagecoach.toml), alongside a
corresponding split in `config/<region>/`. An empty list keeps the program
in assembly.

## The programs

| Program | Japanese releases | Loads at |
|---|---|---|
| `main` | `SLPS_020.20`, the boot program, resident | `0x80120000` |
| `ace3` | `ACE3.BIN`, the game | `0x80010000` |
| `ovl1`–`ovl4` | entries 1–4 of the `ACE.BPB` archive, overlays sharing one slot after the game's data | `0x800CBFE8` (Rev 1), `0x800CC018` (original) |

Both International boot programs load at `0x80160000`. The unpacked game
and the separate `aux` program both load at `0x80010000`. The overlay table
selects archive entries 1–5. On both discs the fourth slot extends four bytes past
its stored image.

| Release | Overlay table | Shared slot |
|---|---|---|
| US | `0x800AE918` | `0x800CA908` |
| Europe | `0x800AE544` | `0x800C9DC0` |

Use the [runtime notes](docs/runtime.md) to look up program behavior by
topic. The [assembly inventory](docs/assembly.md) explains which entries
still come from the assembly split and where their roles remain uncertain.

## Layout

```
src/            shared game code, Japanese overlays and SDK units
src/international/   regional replacements, auxiliary program and overlays
docs/           source guide, runtime notes and assembly inventory
include/        headers
config/         splat configuration and symbols, per release
scripts/        disc extraction, table generation and assembler driver
progress/       raw objdiff reports for the progress trackers
tools/          the toolkit (Stagecoach), as a submodule
```

Stagecoach documents the method and tools in
[`tools/docs/new-game.md`](https://github.com/phoenix-nagase/stagecoach/blob/92e62e609d8b60a0ab72ce57280a4d5fc9b2dac2/docs/new-game.md) and
[`tools/docs/workflow.md`](https://github.com/phoenix-nagase/stagecoach/blob/92e62e609d8b60a0ab72ce57280a4d5fc9b2dac2/docs/workflow.md).

## Reconstruction status

All four releases rebuild byte for byte. The remaining non-asset data
includes storage without a confirmed owner and tables with uncertain
bounds. See the [Japanese data notes](#progress) and
[International data inventory](docs/international.md#data-and-disc-resources).
A reference to a specific byte, an indexed access or an original object
boundary can help resolve a gap. The existing build preserves its bytes.

## Acknowledgements

Built on the decompilation community's tools:
[splat](https://github.com/ethteck/splat),
[spimdisasm](https://github.com/Decompollaborate/spimdisasm),
[maspsx](https://github.com/mkst/maspsx),
[old-gcc](https://github.com/decompals/old-gcc),
[m2c](https://github.com/matt-kempster/m2c),
[decomp-permuter](https://github.com/simonlindholm/decomp-permuter) and
[objdiff](https://github.com/encounter/objdiff)'s report format.

Contributors use Claude and Codex to help reconstruct, test and document
the code. A function counts as matched only when the whole build
reproduces the retail bytes.

## Licence

*Ace Combat 3: Electrosphere* is © Namco. The tools in `tools/` are
MIT-licensed ([`tools/LICENSE`](https://github.com/phoenix-nagase/stagecoach/blob/92e62e609d8b60a0ab72ce57280a4d5fc9b2dac2/LICENSE)).
