"""Generate ACE3 fixed-point lookup tables from their mathematical definitions."""
import math
import sys

TURN = 1 << 14
QUARTER = TURN // 4


def sine(i):
    phase = i % TURN
    value = round(TURN * math.sin(math.tau * phase / TURN))
    # The positive full-scale plateau is only seven samples wide in jpn1.
    # The negative trough retains the ordinary rounded values.
    if value == TURN and abs(phase - QUARTER) > 3:
        return TURN - 1
    return value


def tables():
    # Cosine shares the sine table at a quarter-turn offset. Each table
    # includes its endpoint, then repeats it to end on a word boundary.
    for name, last, sample in (
        ("angleSinTable", TURN + QUARTER, sine),
        ("angleAtanTable", 2048, lambda i: round(math.atan(i / 2048) * TURN / math.tau)),
        ("angleAsinTable", TURN, lambda i: round(math.asin(i / TURN) * TURN / math.tau)),
    ):
        values = [sample(i) for i in range(last + 1)]
        values.append(values[-1])
        yield name, values


def pairs():
    # A separate 12-bit angle convention packs sine in the low halfword
    # and cosine in the high halfword of each little-endian word.
    for i in range(4096):
        phase = math.tau * i / 4096
        yield round(4096 * math.sin(phase)) & 0xFFFF
        yield round(4096 * math.cos(phase)) & 0xFFFF


def ratan():
    # A 3/8-bin offset reproduces all 1025 samples in jpn1. The original
    # generator is unknown. This SDK routine uses 4096 units per turn.
    for i in range(1025):
        yield round(math.atan((i + 3/8) / 1024) * 4096 / math.tau)


def emit(declaration, values):
    print(f"{declaration}[] = {{")
    for i in range(0, len(values), 12):
        print("    " + ", ".join(map(str, values[i:i + 12])) + ",")
    print("};")


if __name__ == "__main__":
    if sys.argv[1:] == ["--pairs"]:
        emit("u16 anglePairs", list(pairs()))
    elif sys.argv[1:] == ["--ratan"]:
        emit("s16 sdkAtanTable", list(ratan()))
    elif not sys.argv[1:]:
        for name, values in tables():
            emit(f"const s16 {name}", values)
    else:
        sys.exit("usage: angle_tables.py [--pairs | --ratan]")
