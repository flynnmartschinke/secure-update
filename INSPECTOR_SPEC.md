# Package inspector: spec

## 1. What is it for?

Update packages are stored as raw bytes, which programs can read
easily but people can't. This tool translates a package into plain
English, so a developer can see what is inside it and why it might
be rejected.

## 2. What goes in?

One package file. The tool does not trust it, because we don't know
where it came from or whether someone tampered with it. Every number
in the file is checked before it is used. 

A package is laid out like this, with no gaps. Positions count from 0.

| Position | Size in bytes | Field | Type |
|---|---|---|---|
| 0 | 4 | Marker | the ASCII letters `SUPD` |
| 4 | 4 | Format version | unsigned 32-bit number, currently 1 |
| 8 | 4 | Software version | unsigned 32-bit number |
| 12 | 4 | Payload length (N) | unsigned 32-bit number |
| 16 | N | Payload | raw bytes |
| 16 + N | 64 | Signature | raw bytes |

All numbers are little-endian: the least significant byte comes first.
For example, 5 is stored as `05 00 00 00`.

## 3. What does it show for a good package?

- Marker: whether the file starts with SUPD
- Format version
- Software version
- Payload size in bytes (not the payload itself, as it could be huge)
- Structure: OK
- Signature: NOT CHECKED, with a warning that the package may not be
  genuine

## 4. What problems does it detect?

- The file does not exist or cannot be read
- The file is empty, or too short to hold a header and a signature
  (under 80 bytes)
- The file is over the 16 MB limit
- It does not start with SUPD
- The format version is not one we know
- The payload length does not match the space really in the file. Show
  both numbers: what the header claims and what is really there.
For each problem, it says what is wrong in plain English.

## 5. What must it never do?

- Say a broken package is valid
- Say a package is safe or genuine just because its lengths are
  correct. The signature has not been checked.
- Crash or show a Python error on a broken file. It always gives a
  clear message.
- Run, install or change anything in the package

## 6. How will I know it works?

I will test it with files where I already know the right answer:
- A package made by pack: structure OK, signature not checked
- A fake package with a correct structure ("evil!"): the same result,
  because only a signature check can tell them apart
- An empty file, and a file one byte too short to hold a header and
  signature (79 bytes): too short
- A file starting with NOPE: wrong marker
- An unknown format version: rejected
- A payload length changed to 4,294,967,295: wrong length, showing
  both numbers
- A file that does not exist: a clear message, not a Python error
