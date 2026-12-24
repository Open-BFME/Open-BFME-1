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
