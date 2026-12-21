"""Run the pinned maspsx with correct load delays for explicit low relocations."""
from pathlib import Path
import re
import runpy
import sys


def main():
    checkout = Path(__file__).resolve().parents[2] / "tools" / "maspsx"
    sys.path.insert(0, str(checkout))
    import maspsx

    original = maspsx.uses_at

    def uses_at(line):
        # An explicit %lo displacement already fits the instruction. The
        # assembler emits no address materialization through $at, so a load
        # producing the base register still needs its normal delay slot.
        instruction = maspsx.strip_comments(line).split(None, 1)
        if len(instruction) == 2 and instruction[0] in maspsx.load_mnemonics:
            if re.fullmatch(r"\$\w+,\s*%lo\([^()]+\)\(\$\w+\)", instruction[1]):
                return False
        return original(line)

    maspsx.uses_at = uses_at
    runpy.run_path(str(checkout / "maspsx.py"), run_name="__main__")


if __name__ == "__main__":
    main()
