"""Run the inspector on small files where the right answer is known."""

import os
import struct
import subprocess
import sys
import tempfile
import unittest

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
INSPECTOR = os.path.join(ROOT, "src", "inspect_package.py")
PACK = os.path.join(ROOT, "pack")
KEYGEN = os.path.join(ROOT, "keygen")


def package(marker=b"SUPD", length=5, payload=b"hello"):
    """Build a package with format 1, version 2 and an empty signature."""
    return marker + struct.pack("<III", 1, 2, length) + payload + bytes(64)


def report(marker="'SUPD'", version=2, length=5):
    """The exact output expected when the header is shown."""
    return (f"Marker:            {marker}\n"
            "Format version:    1\n"
            f"Software version:  {version}\n"
            f"Payload size:      {length} bytes "
            "(claimed by the header, not checked)\n"
            "Structure: NOT CHECKED\n"
            "Signature: NOT CHECKED. This package may not be genuine.\n")


class InspectPackageTest(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.dir = tmp.name
        self.path = os.path.join(self.dir, "package")

    def check(self, args, code, stdout="", stderr=""):
        """Run the tool and compare everything it prints."""
        result = subprocess.run([sys.executable, INSPECTOR, *args],
                                capture_output=True, text=True)
        self.assertEqual(result.stderr, stderr)
        self.assertEqual(result.stdout, stdout)
        self.assertEqual(result.returncode, code)

    def check_file(self, data, code, stdout):
        with open(self.path, "wb") as f:
            f.write(data)
        self.check([self.path], code, stdout)

    def test_made_by_pack(self):
        source = os.path.join(self.dir, "in")
        with open(source, "wb") as f:
            f.write(bytes(1000))
        key = os.path.join(self.dir, "key")
        subprocess.run([KEYGEN, key, key + ".pub"], check=True,
                       stdout=subprocess.DEVNULL)
        subprocess.run([PACK, source, "70000", self.path, key], check=True,
                       stdout=subprocess.DEVNULL)
        self.check([self.path], 0, report(version=70000, length=1000))

    def test_too_short(self):
        for size in (0, 79):
            with self.subTest(size=size):
                self.check_file(
                    package()[:size], 1,
                    f"REJECTED: the file is too short. It has {size} bytes, "
                    "but a header and signature need at least 80.\n")

    def test_smallest_file(self):
        data = package(length=0, payload=b"")
        self.assertEqual(len(data), 80)
        self.check_file(data, 0, report(length=0))

    def test_huge_length_is_only_a_claim(self):
        self.check_file(package(length=0xffffffff), 0,
                        report(length=4294967295))

    def test_marker_is_escaped(self):
        self.check_file(package(marker=b"\x1b[2\xff"), 0,
                        report(marker=r"'\x1b[2\xff'"))

    def test_missing_file(self):
        self.check([self.path], 2, stderr=f"Cannot read '{self.path}': "
                   "No such file or directory\n")

    def test_file_name_is_escaped(self):
        self.check([self.path + "\x1b"], 2,
                   stderr=f"Cannot read '{self.path}\\x1b': "
                   "No such file or directory\n")

    def test_directory(self):
        self.check([self.dir], 2,
                   stderr=f"Cannot read '{self.dir}': Is a directory\n")

    def test_usage(self):
        for args in ([], ["a", "b"]):
            with self.subTest(args=args):
                self.check(args, 2,
                           stderr="usage: inspect_package.py package\n")


if __name__ == "__main__":
    unittest.main()
