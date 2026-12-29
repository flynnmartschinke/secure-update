# Secure update system

Work in progress. A simulated device in C that accepts an update only
if it is signed with the right key, plus a Python tool that explains
what is inside an update package.

## What it stops

| Attack | Before signatures | Now |
|---|---|---|
| Payload swapped, same length | Accepted | Rejected |
| Version changed after signing | Accepted | Rejected |
| Signature removed, length adjusted | Accepted | Rejected |
| Signed with a different key | Accepted | Rejected |

**Not finished:** the device does not install updates yet, and it does
not block old versions that were genuinely signed.

## Build and test (Ubuntu)

    sudo apt install build-essential clang libsodium-dev python3
    make test

## How AI was used

Claude provided guidance, starter code, key handling and most of the
C tests. I wrote the length and version checks, the signing and
signature checks, and most of the code that writes a package. Claude
Code wrote the Python inspector from a spec, and I reviewed each
change. See INSPECTOR_SPEC.md and VERIFICATION_NOTES.md.
