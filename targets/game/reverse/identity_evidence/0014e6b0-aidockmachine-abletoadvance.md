# 0x0014E6B0 is `AIDockMachine::ableToAdvance` (retires the address-tagged twin)

Rows: `?ableToAdvance@Rva0014E6B0AIDockMachine@@SA_NPAVState@@PAX@Z` (0x0014E6B0,
63 bytes, `AIDockMachineAbleToAdvanceTwin.cpp`) and the same name's real TU
`game/GameEngine/Source/GameLogic/AI/AIDock.cpp`, where the body compiled two
bytes off retail and so never got a row.

## BFME 1 evidence

1. `tools/ilt_oracle.py check '?ableToAdvance@AIDockMachine@@SA_NPAVState@@PAX@Z'
   0x0014E6B0` -> `CONFIRMED p_false=6.52e-04 (exact)`; the address-tagged twin
   name is untestable (generator token). The ILT slot that reaches
   0x0014E6B0 therefore expects exactly this decorated name.
2. Retail's `AIDockMachine` state table (`AIDockMachineCtor.cpp`) stores this
   body's address with the plain name, which is the name the dir32 finding
   0x00438DE3 reports against.
3. The twin file records its own construction: it is a byte-exact copy of
   AIDock.cpp's `ableToAdvance` with the two retail offsets AIDock.cpp's
   helpers already expose -- `State::m_machine` at +0x1C (not this tree's
   +0x20) and `AIDockMachine::m_approachPosition` at +0x44 (not +0x38).

## Change

AIDock.cpp's body now reads the machine through its own
`bfmeRetailMachine()` helper and the approach position at +0x44, exactly like
its matched siblings in that file; the address-tagged twin file and row go
away, so the image carries one body under retail's name.

## Verdict

The 63 bytes at 0x0014E6B0 are AIDockMachine::ableToAdvance; the address-tagged
twin existed only because the real TU was two bytes off.
