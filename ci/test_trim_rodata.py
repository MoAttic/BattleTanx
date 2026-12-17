"""Check section sizing with a synthetic object."""
import struct
import unittest

from trim_rodata import trim


class JumpTableSize(unittest.TestCase):
    def setUp(self):
        self.data = bytearray(224)
        self.data[:6] = b"\x7fELF\x01\x02"
        struct.pack_into(">I", self.data, 32, 52)
        struct.pack_into(">HHH", self.data, 46, 40, 3, 1)
        struct.pack_into(">I", self.data, 108, 172)
        self.data[173:181] = b".rodata\0"
        struct.pack_into(">I12xII", self.data, 132, 1, 192, 32)

    def test_trim_changes_only_size(self):
        expected = self.data.copy()
        struct.pack_into(">I", expected, 152, 20)
        trim(self.data, 20)
        self.assertEqual(self.data, expected)

    def test_preserves_nonzero_tail(self):
        self.data[-1] = 1
        with self.assertRaises(ValueError):
            trim(self.data, 20)

    def test_rejects_excess_padding(self):
        with self.assertRaises(ValueError):
            trim(self.data, 16)
