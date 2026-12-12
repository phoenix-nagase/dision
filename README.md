# Ace Combat 3: Electrosphere decompilation

A matching decompilation of *Ace Combat 3: Electrosphere* (Namco, 1999)
for the PlayStation. The C source compiles, with the compiler and assembler
the game was built with, to executables byte-identical to the retail ones.

This repository contains no game code or assets. Building requires your own
copy of the game.

## Progress

The Japanese release (Rev 1) is the reference: it is the one the
[Load Word Team](https://loadwordteam.com/categories/ace-combat-3/) English
translation applies to. Functions not yet in C are assembled from the
original instructions, so every commit builds a complete, identical game.

| Release | Serial | `REGION` | Code | Data |
|---|---|---|:-:|:-:|
| Japan (Rev 1) | SLPS-02020 | `jpn1` | [![code](https://api.decmp.dev/badge/phoenix-nagase/dision.svg?label=code&measure=matched_code_percent&version=SLPS_020.20_rev1)](https://decmp.dev/phoenix-nagase/dision?version=SLPS_020.20_rev1) | [![data](https://api.decmp.dev/badge/phoenix-nagase/dision.svg?label=data&measure=matched_data_percent&version=SLPS_020.20_rev1)](https://decmp.dev/phoenix-nagase/dision?version=SLPS_020.20_rev1) |

**Code** is the share of compiled code matched by C; **data** the share of
the game's data defined in C.

## Building

Requirements: Python 3.12+, `clang`, `git`, and GNU binutils for
`mipsel-linux-gnu` in `PATH`.

```sh
git clone --recurse-submodules https://github.com/phoenix-nagase/dision.git
cd dision
python3 -m venv .venv && ./.venv/bin/pip install -r requirements.txt

make setup DISC="/path/to/Ace Combat 3 - Electrosphere (Japan, Asia) (Disc 1) (Rev 1).bin"
make toolchain      # build GCC 2.8.1 and fetch maspsx
make split          # generate assembly and linker scripts
make                # build and verify
```

`make` ends with `Ace Combat 3: Electrosphere [jpn1] rebuilds byte-identical.`
`make diff` shows where a build diverges and `make progress` prints
detailed counts.

## The programs

| Program | From | Loads at |
|---|---|---|
| `main` | `SLPS_020.20`, the boot program, resident | `0x80120000` |
| `ace3` | `ACE3.BIN`, the game | `0x80010000` |
| `ovl1`–`ovl4` | entries 1–4 of the `ACE.BPB` archive, overlays sharing one slot after the game's data | `0x800CBFE8` |

## Layout

```
src/            C source, one file per translation unit
include/        headers
config/         splat configuration and symbols, per release
scripts/        the game's extract hook (the archive and its overlays)
progress/       progress reports, for decmp.dev
tools/          the toolkit (Stagecoach), as a submodule
```

The method and the tools are documented in Stagecoach:
[`tools/docs/new-game.md`](tools/docs/new-game.md) and
[`tools/docs/workflow.md`](tools/docs/workflow.md).

## Roadmap

- [x] The Japanese (Rev 1) release rebuilds byte-identical
- [ ] Every compiled function in C
- [ ] Data in C, with types and names
- [ ] The other releases (Japan, USA, Europe) from the same source

## Acknowledgements

Built on the decompilation community's tools:
[splat](https://github.com/ethteck/splat),
[spimdisasm](https://github.com/Decompollaborate/spimdisasm),
[maspsx](https://github.com/mkst/maspsx),
[old-gcc](https://github.com/decompals/old-gcc),
[m2c](https://github.com/matt-kempster/m2c),
[decomp-permuter](https://github.com/simonlindholm/decomp-permuter) and
[objdiff](https://github.com/encounter/objdiff)'s report format.

The decompiled code, tools and documentation are written with Anthropic's
Claude models under human direction. A function counts as matched only when
the whole build reproduces the retail bytes.

## Licence

*Ace Combat 3: Electrosphere* is © Namco. The tools in `tools/` are
MIT-licensed ([`tools/LICENSE`](tools/LICENSE)).
