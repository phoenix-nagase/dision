"""Read the fixed-width credit labels from the player's International overlay."""
from pathlib import Path
import sys

# Offset to the first row and stored count, including the two unused rows.
ROWS = {"usa": (0x11840, 196), "eur": (0xFD6C, 199)}


def fields(data, offset, count):
    for index in range(count):
        start = offset + 72 * index + 4
        label = data[start:start + 64]
        if len(label) != 64 or b"\0" not in label:
            raise ValueError(f"invalid credit label {index}")
        # Preserve bytes after the first NUL too. Octal escapes are independent
        # of the compiler's source encoding and adjacent digits.
        escaped = "".join(f"\\{c:03o}" for c in label)
        yield f'#define CREDIT_TEXT_{index} "{escaped}"'
        yield f"DISC_TEXT({index});"


if __name__ == "__main__":
    region = sys.argv[1]
    image = Path("disc", region, "ovl3.text").read_bytes()
    for line in fields(image, *ROWS[region]):
        print(line)
