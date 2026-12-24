# 0x000DFCD0: PlayerList::observeNextPlayer

Row: `?observeNextPlayer@PlayerList@@QAEX_N@Z`, 726 bytes. It replaces the byte
dump `?d_000dfcd0@@YAXXZ`.

- Both callers load ThePlayerList (0x012ED748) into ECX and push 1 or 0. The one
  at 0x00589900 is registered under the string
  "AptPalantir::OnBttnObserveNextPlayer"; it passes 1.
- The body reads the argument as a byte and steps the player index by +1 or -1,
  then shows "GUI:PlayerObservingAll" or "GUI:PlayerObservingSpecificHuman".
- `tools/ilt_oracle.py check` confirms this decorated name (chance match below
  0.0004). It contradicts the same signature under the older stand-in
  `BfmeGlob938A::bfmeTail938A`.
- BFME 2 has the same body at 0x002A8306.

The draft called the taint manager's forwarder `TaintManager::m`. The ledger pins
0x00880E10 as `?m_00880E10@Gen_012ED5C0@@QAEXP6AXXZ@Z`, so the source uses that.
