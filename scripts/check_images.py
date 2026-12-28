"""Require all reference images, even if the local extraction manifest lost a program."""
import hashlib
from pathlib import Path
import sys

ROOT = Path(__file__).resolve().parents[1]


def fingerprints(region):
    path = ROOT / "config" / region / "images.sha256"
    expected = {}
    for line in path.read_text().splitlines():
        digest, name = line.split()
        if name in expected or Path(name).name != name or len(bytes.fromhex(digest)) != 32:
            raise ValueError(f"Invalid fingerprint in {path}: {name}")
        expected[name] = digest
    if not expected:
        raise ValueError(f"Empty image list in {path}")
    return expected


def check_images(folder, expected):
    for name, digest in expected.items():
        path = folder / name
        if hashlib.sha256(path.read_bytes()).hexdigest() != digest:
            raise ValueError(f"Wrong image for this release: {path}")


if __name__ == "__main__":
    try:
        region = sys.argv[1]
        expected = fingerprints(region)
        check_images(ROOT / "disc" / region, expected)
        # Stagecoach verifies the six common programs. The US release also
        # has an auxiliary executable and a fifth archive overlay.
        if region == "usa":
            for name in ("aux.text", "aux.exe", "ovl5.text", "ovl5.exe"):
                check_images(ROOT / "build" / region, {name: expected[name]})
                print(f"  OK   {name}")
    except (OSError, ValueError) as error:
        sys.exit(str(error))
