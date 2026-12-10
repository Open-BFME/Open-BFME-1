# gameTooltip at RVA 0062CFF0 (1656 B)

All identity facts below come from BFME 1 retail 1.03. Zero Hour's
`GeneralsMD/.../GameNetwork/GameSpy/LobbyUtils.cpp` supplied the statement
shape.

## Identity (established)

- The matched `GrabWindowInfo` (0x0062D810, `LobbyUtils.cpp`) does
  `push 0x00A2CFF0` at +0x160 and passes it to `winSetTooltipFunc` for the
  `WOLCustomLobby.wnd:ListboxGamesLarge` window. That is Zero Hour's
  `listboxLobbyGamesLarge->winSetTooltipFunc(gameTooltip)` in the same
  function.
- The push is the body's direct address, not an incremental-link thunk. That
  fits Zero Hour, where `gameTooltip` is a `static` function of
  `LobbyUtils.cpp` taken by address inside its own unit.
- The body is Zero Hour's `gameTooltip` statement for statement:
  - the same tooltip string literals (`TOOLTIP:UnknownGame`, `PingInfo`,
    `NumberOfPlayers`, `GameInfoGameName`, `GameInfoLadderName`,
    `InvalidGameVersion`, `GameInfoMap`, `GameInfoPlayer`,
    `GUI:EasyAI/MediumAI/HardAI`);
  - the same column tests;
  - the same slot loop.

## ILT oracle

`tools/ilt_oracle.py check ?gameTooltip@@YAXPAVGameWindow@@PAVWinInstanceData@@I@Z
0x0062CFF0` gives CONTRADICTED (slot 15342, window 11083-11086). Every other
parameter-key spelling (`PAU`/`PAV`, `H`/`I`) gives the same verdict, because the
name prefix sets the window. The oracle models externally named functions; this
body is a static whose own unit references it directly. So the verdict does not
outweigh the matched caller. The name stays the ledger's existing one; no
rename is made.

## Boundary

Retail: 0x0062CFF0 through `ret` at +0x677, then `int3` at +0x678, 1656 B.
This matches the lift row and Ghidra.

## Body

`game/GameEngine/Source/GameNetwork/GameSpy/LobbyUtilsGameTooltip.cpp`,
EXACT modulo relocation slots (`tools/probe.py`). It replaces the naked
`__emit` lift `GameTooltipThunk.cpp`.

The last residue was a scratch-register rotation. Writing the CRC test as Zero
Hour does, with inline room getters
(`room->getExeCRC() != hookedCRC(...) || room->getIniCRC() != ...`), fixed all
579 differing bytes. The previous bank instead used a hoisted `exeCRC` local
and direct member reads.
