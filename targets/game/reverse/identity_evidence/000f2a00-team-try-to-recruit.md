# Team::tryToRecruit at 0x000F2A00

BFME 1 evidence:
- `tools/ilt_oracle.py check "?tryToRecruit@Team@@QAEPAVObject@@PBVThingTemplate@@PBVCoord3D@@M@Z" 0xF2A00`
  answers CONFIRMED (exact). The struct-key spelling `PBUCoord3D` is CONTRADICTED.
- `AIPlayer::selectTeamToReinforce` calls ILT 0x0001A2B2 (0x000F2A00) where Zero Hour
  calls `Team::tryToRecruit`.
- Retail returns with `ret 12` at +0x29F; the body is 674 bytes.
- It calls 0x000F10F0 three times through ILT 0x0000103C with its own `teamHome`
  argument, so the helper receives the same class-key `Coord3D *`.

The row of 0x000F10F0 is unchanged. Its class-key spelling is only added to
`symbols.csv` as an `abi-view` pin for this caller.

The banked attempt called the thunk 0x0000103C through a file-local wrapper named
`candidatePasses`. That was never a name for the retail function: the ledger row is
`Rva000F10F0`, and the landed file calls it by that name.

The older row `?tryToRecruit@Team@@...PBUCoord3D@@M@Z` at 0x0076E90A is a false identity
(see re_attempts.log) and is left alone here.

Structure donor: Open-BFME-2 e2e9995, `Code/GameEngine/Source/Common/RTS/TeamGetControllingPlayer.cpp`.
