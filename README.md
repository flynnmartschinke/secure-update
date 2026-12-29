# Secure update system

Work in progress. A simulated device in C that will install only
genuine, intact and newer updates, plus a Python tool that explains
what is inside an update package.

**Not finished:** signatures are not checked yet, so a fake package
with a correct structure is still accepted.

## Build and test (Ubuntu)

    sudo apt install build-essential clang libsodium-dev python3
    make test

## How AI was used

Claude Code wrote the Python inspector and its tests from a spec, and
I reviewed each change. Claude also provided guidance, starter code
and C tests. See INSPECTOR_SPEC.md and VERIFICATION_NOTES.md.
