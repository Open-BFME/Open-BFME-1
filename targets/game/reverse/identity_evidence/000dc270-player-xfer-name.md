# 0x000DC270 is not named ?xfer@Player@@...@Z

The saved draft called this body `?xfer@Player@@MAEXPAVXfer@@@Z`. The code is
Zero Hour's `Player::xfer` carried over to BFME's Xfer, and it is slot 3 of the
vftable at 0x010840CC, but the retail incremental-link thunk table rules the
name out for every access level:

    python3 tools/ilt_oracle.py check '?xfer@Player@@MAEXPAVXfer@@@Z' 0x000DC270
    CONTRADICTED  p_false=1.96e-04

The protected (M), public (U), private (E) and non-virtual (Q) spellings all
give the same answer, so the row uses the address-derived class
`Rva000DC270Player` until the real name is known.

## Three false pairs in name_corrections.json

When the commits that land 0x000DC270 and 0x008D0080 are compared as one range,
`git diff -M1%` pairs the deleted attempt `0x000dc270.cpp` with
`Rva008D0080CreateObject.cpp`, an unrelated Apt function. The name check then
reads `version`, `xferAsciiString` and `xferInt` as renamed. They are not:
that file never had them. In the real successor, `PlayerXfer.cpp`, `version` is
still there, and the two transfer calls are written as `*xfer == value` with the
operators of the shared `xfer.h` instead of slots declared in the file.
