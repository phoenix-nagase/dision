"""Check the jpn1 reciprocal table and the bounds used by the vector helper."""
from itertools import combinations_with_replacement
import unittest

from angle_tables import inverse_sqrt_mantissas


def lookup(d):
    # The two shifts in InvSquareRoot and the vector helper, for positive d.
    zeros = (32 - d.bit_length()) & ~1
    m = d << (zeros - 24) if zeros >= 24 else d >> (24 - zeros)
    return m - 64, (31 - zeros) >> 1


class ReciprocalRoots(unittest.TestCase):
    def test_halfwords(self):
        table = inverse_sqrt_mantissas()
        self.assertEqual(len(table), 192)
        for m, f in enumerate(table, 64):
            # Characterize the truncated reciprocal without using isqrt.
            self.assertLessEqual(m * f * f, 1 << 30)
            self.assertGreater(m * (f + 1) ** 2, 1 << 30)

    def test_vector_coverage(self):
        indices = set()
        for x, y, z in combinations_with_replacement(range(22), 3):
            d = x * x + y * y + z * z
            if d:
                indices.add(lookup(d)[0])
        self.assertEqual(indices, set(range(192)))

        self.assertEqual({lookup(x * x)[0] for x in range(1, 512)}, indices)
        self.assertEqual(lookup(511**2), (191, 8))

    def test_largest_magnitudes(self):
        d = 32765**2 + 31090**2 + 10361**2
        self.assertEqual(d, 0x7FFFFFFE)
        self.assertEqual(lookup(d), (63, 15))
        self.assertEqual(lookup(0x7FFFFFFF), (63, 15))
        self.assertEqual(lookup(1 << 30), (0, 15))

    def test_component_extremes(self):
        table = inverse_sqrt_mantissas()
        # For fixed |x|, adding y² and z² can only reduce the scale.
        # It decreases within each exponent and across the 255 -> 64 wrap.
        self.assertEqual(table, sorted(table, reverse=True))
        self.assertLessEqual(table[0], 2 * table[-1])
        outputs = {}
        for x in range(-32768, 32768):
            if x:
                i, e = lookup(x * x)
                outputs[x] = (x * table[i]) >> e
        self.assertEqual((min(outputs.values()), max(outputs.values())), (-4128, 4127))
        self.assertEqual((outputs[-8255], outputs[8255]), (-4128, 4127))


if __name__ == "__main__":
    unittest.main()
