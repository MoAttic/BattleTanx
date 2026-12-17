"""Exercise report classification without a cartridge or toolchain."""
import unittest

from cake import classify


class SourceClassification(unittest.TestCase):
    row = {"symbol": "readPage", "vram": "0x1000", "body": "C"}
    addresses = {"readPage": 0x1000}
    include = 'INCLUDE_ASM("main", readPage);'
    source = "int readPage(void) { return 1; }"

    def test_assembly_cannot_earn_exact_credit(self):
        with self.assertRaises(ValueError):
            classify(self.row, self.include, self.addresses, {})

    def test_wrong_link_address(self):
        with self.assertRaises(ValueError):
            classify(self.row, self.source, {"readPage": 0x2000}, {})

    def test_guarded_source_stays_fuzzy(self):
        row = dict(self.row, body="draft")
        text = f"#ifdef NON_MATCHING\n{self.source}\n#else\n{self.include}\n#endif"
        self.assertEqual(classify(row, text, self.addresses, {"readPage": 0.999}), ("fuzzy", 0.999))

    def test_source_forms(self):
        self.assertEqual(classify(self.row, self.source, self.addresses, {}), ("exact", 1))
        row = dict(self.row, body="asm")
        self.assertEqual(classify(row, self.include, self.addresses, {}), ("unmatched", 0))
