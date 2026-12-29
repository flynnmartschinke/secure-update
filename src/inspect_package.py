"""Show the header of an update package in plain English.

The package is not trusted, and nothing in it is run or changed.
"""

import struct
import sys

# These match package.h.
HEADER_SIZE = 16
SIG_SIZE = 64
MIN_SIZE = HEADER_SIZE + SIG_SIZE

# Little-endian: 4-byte marker, then three unsigned 32-bit numbers.
HEADER = struct.Struct("<4sIII")


def main(argv):
    if len(argv) != 2:
        print("usage: inspect_package.py package", file=sys.stderr)
        return 2
    path = argv[1]

    # Only the header is shown, so never read more than the minimum size.
    try:
        with open(path, "rb") as f:
            data = f.read(MIN_SIZE)
    except OSError as e:
        # ascii() escapes odd bytes that could upset the terminal.
        print(f"Cannot read {ascii(path)}: {e.strerror}", file=sys.stderr)
        return 2

    if len(data) < MIN_SIZE:
        print(f"REJECTED: the file is too short. It has {len(data)} bytes, "
              f"but a header and signature need at least {MIN_SIZE}.")
        return 1

    marker, fmt, version, payload_len = HEADER.unpack_from(data)
    # latin-1 turns any byte into a character, so decoding cannot fail.
    print(f"Marker:            {ascii(marker.decode('latin-1'))}")
    print(f"Format version:    {fmt}")
    print(f"Software version:  {version}")
    print(f"Payload size:      {payload_len} bytes "
          "(claimed by the header, not checked)")
    print("Structure: NOT CHECKED")
    print("Signature: NOT CHECKED. This package may not be genuine.")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
