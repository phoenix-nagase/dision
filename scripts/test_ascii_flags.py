"""Exercise the table and label checks without a disc."""
import unittest

from check_ascii_flags import ascii_flags, bindings, check


LABELS = """
asciiClassTable = 0x10FF;
asciiFlags = 0x1100; // size:0x80
nextLabel = 0x1180;
consoleColumn = 0x118F; // size:0x4
consolePending = 0x1193; // size:0x4
"""
TABLE = bytes(ascii_flags(chr(i)) for i in range(128))


class AsciiFlags(unittest.TestCase):
    def test_classes(self):
        for chars, flags in [
            ("\0\x1f\x7f", 32), ("\t\n\v\f\r", 8), (" ", 24), ("!/~", 16),
            ("09", 4), ("AF", 65), ("af", 66), ("GZ", 1), ("gz", 2),
        ]:
            for c in chars:
                self.assertEqual(TABLE[ord(c)], flags, repr(c))

    def test_table_location(self):
        labels = bindings(LABELS)
        check(bytes(1) + TABLE + bytes(23), 0x10FF, labels)
        for image in (bytes(1) + TABLE[:-1], bytes(1) + TABLE * 2,
                      b"x" + TABLE + bytes(23), bytes(1) + TABLE + b"x" + bytes(22),
                      bytes(1) + TABLE + bytes(14)):
            with self.assertRaises(ValueError):
                check(image, 0x10FF, labels)

    def test_label_boundaries(self):
        for before, after in [
            ("0x10FF", "0x10FE"), ("0x1100", "0x1101"), ("0x1180", "0x117F"), ("0x1180", "0x1181"),
            ("0x118F", "0x118E"), ("0x1193", "0x1194"),
        ]:
            with self.subTest(before=before, after=after), self.assertRaises(ValueError):
                check(bytes(1) + TABLE + bytes(23), 0x10FF, bindings(LABELS.replace(before, after)))

    def test_ambiguous_or_wrong_size(self):
        for text in (LABELS * 2, LABELS.replace("size:0x80", "size:0x81"),
                     LABELS.replace("size:0x4", "")):
            with self.assertRaises(ValueError):
                bindings(text)


if __name__ == "__main__":
    unittest.main()
