# PlayerLeaveStatus: constructor 0x00386070 and destructor 0x00386080

GameLogic holds eight 0x1C-byte records at +0x1B0. The tree named the record's
constructor `??0Rva00386070@@QAE@XZ` and its destructor
`?invoke@Rva00386080@@QAEXXZ`, with a third spelling
(`Rva00386080AsciiStringElement`) in the GameLogic destructor and reset units.

BFME 1 retail facts:

- `??0GameLogic` 0x003928E0 passes thunks 0x0042E02D -> 0x00386070 and
  0x0042A8E2 -> 0x00386080 with element size 0x1C and count 8 to the vector
  constructor iterator, so both bodies belong to one element class.
- 0x00386070 (10 B) clears the string at +0x18 and returns this. 0x00386080
  (8 B) adds 0x18 to ecx and tail-jumps to StringBase<char>::releaseBuffer.
- `python3 tools/ilt_oracle.py check` CONFIRMS both names exactly:
  `??0PlayerLeaveStatus@@QAE@XZ` at 0x00386070 (p_false 5.22e-04) and
  `??1PlayerLeaveStatus@@QAE@XZ` at 0x00386080 (p_false 1.30e-04). Three other
  spellings tried (PlayerLeaveInfo, PlayerQuitStatus, PlayerStatus) are contradicted.

Donor lead: Open-BFME-2 e2e9995995, Code/GameEngine/Source/GameLogic/System/
GameLogicInit.cpp, declares `struct PlayerLeaveStatus` with the same 0x1C layout
and the member name m_playerLeaveStatus. The donor supplied the spelling; the
BFME 1 thunk table is the proof.
