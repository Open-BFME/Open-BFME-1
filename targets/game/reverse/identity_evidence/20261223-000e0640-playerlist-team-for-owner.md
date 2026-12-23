# 0x000E0640: PlayerList resolves an owner string to a team

Row: `?Rva000E0640@PlayerList@@QAEPAVTeam@@VAsciiString@@PAVMapObject@@@Z`,
897 bytes. It replaces `?addSide@SidesList@@QAEXPBVDict@@@Z`, a guess the byte
lift carried.

- The body ends in `ret 8`, destroys its first argument as a by-value
  AsciiString and returns a pointer on every exit. `addSide(const Dict *)` takes
  one argument and returns nothing.
- The only caller, 0x0038F7B0 through the thunk 0x0001BE82, loads ThePlayerList
  (0x012ED748) into ECX, pushes an AsciiString copy and its MapObject, and
  compares the result with the neutral player's default team.
- The tail reads `this + 0x14`, the matched PlayerList bodies' m_players[0].
- Zero Hour's `PlayerList::validateTeam` starts and ends the same way, and BFME 2
  has the same body under that name. `tools/ilt_oracle.py check` contradicts
  `validateTeam` with these arguments, so the method keeps an address name.

The caller's source still binds this call through the thunk name and its comment
still quotes the old row. It is left alone because the same file holds
startNewGame, which does not verify under Wine even without a change.
