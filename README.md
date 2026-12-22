# Ace Combat 3: Electrosphere decompilation

A matching decompilation of *Ace Combat 3: Electrosphere* (Namco, 1999)
for the PlayStation. The build combines reconstructed C with instructions
extracted from your disc to reproduce the retail executables byte for byte.

This repository excludes original binaries and assets. Building requires your own
copy of the game.

## Progress

The reference is the Japanese release (Rev 1). Progress measures how much
code and data the project has reconstructed in C.

| Release | Code | All data | Non-asset data | Embedded assets |
|---|---|---|---|---|
| Japan Rev 1 (SLPS-02020, `jpn1`) | [![code](https://api.decmp.dev/badge/phoenix-nagase/dision.svg?version=SLPS_020.20_rev1&category=all&measure=matched_code_percent&label=code)](https://decmp.dev/phoenix-nagase/dision?version=SLPS_020.20_rev1&category=all) | [![all data](https://api.decmp.dev/badge/phoenix-nagase/dision.svg?version=SLPS_020.20_rev1&category=all&measure=matched_data_percent&label=all%20data)](https://decmp.dev/phoenix-nagase/dision?version=SLPS_020.20_rev1&category=all) | [![non-asset data](https://api.decmp.dev/badge/phoenix-nagase/dision.svg?version=SLPS_020.20_rev1&category=nonasset&measure=matched_data_percent&label=non-asset%20data)](https://decmp.dev/phoenix-nagase/dision?version=SLPS_020.20_rev1&category=nonasset) | [![assets](https://api.decmp.dev/badge/phoenix-nagase/dision.svg?version=SLPS_020.20_rev1&category=assets&measure=matched_data_percent&label=assets)](https://decmp.dev/phoenix-nagase/dision?version=SLPS_020.20_rev1&category=assets) |

**All data** includes embedded assets and zero-initialized storage.
The two data categories partition those bytes. Each unit also belongs to
one program. decmp.dev and ByteMatch receive the same categorized report.
The [build report](progress/SLPS_020.20_rev1.json) retains the original
object boundaries. Splitting payloads changes unit counts only.
The upload for commit `1d01f2e` omitted assets from the overall total.

### Embedded assets

The [jpn1 inventory](config/jpn1/assets.tsv) identifies 739,669 embedded
bytes. Each payload has its own unit in the asset category. The badge
measures matched bytes. Identifying or extracting a range earns no credit.

| Payload | Bytes |
| --- | ---: |
| Boot sound bank | 378,816 |
| Boot and overlay graphics uploads | 329,856 |
| Drawing scripts | 21,192 |
| Indexed TIM image | 6,208 |
| Compressed VLC table | 3,597 |

Asset completion requires documented formats and a verified byte-for-byte
round trip from the user's disc. This inventory covers the six linked
programs, not every file on the disc.

Run `python3 scripts/tracker.py` with Python 3.12 and the tools submodule
to inspect the committed totals without a disc. Pass an output path to
write the tracker JSON. `make progress` uses the local build.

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

For direct Stagecoach compiler probes, run
`export MASPSX_DIR=scripts/assembler` in this checkout first. This selects
the same driver as Make. It preserves load delays when the next load uses
an explicit `%lo(symbol)` displacement with a freshly loaded base register.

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
scripts/        disc extraction, table generation and assembler driver
progress/       progress reports, for decmp.dev
tools/          the toolkit (Stagecoach), as a submodule
```

Stagecoach documents the method and tools in
[`tools/docs/new-game.md`](https://github.com/phoenix-nagase/stagecoach/blob/a12871571e62f9cc79a54bc95d4eb6d44a74eeb1/docs/new-game.md) and
[`tools/docs/workflow.md`](https://github.com/phoenix-nagase/stagecoach/blob/a12871571e62f9cc79a54bc95d4eb6d44a74eeb1/docs/workflow.md).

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
MIT-licensed ([`tools/LICENSE`](https://github.com/phoenix-nagase/stagecoach/blob/a12871571e62f9cc79a54bc95d4eb6d44a74eeb1/LICENSE)).
