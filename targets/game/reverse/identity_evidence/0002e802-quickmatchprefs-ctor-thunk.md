# 0x0002E802 is emitted under its own row name

`targets/game/reverse/functions.csv` rows 0x0002E802 as
`??0Rva0002E802QuickMatchPreferences@@QAE@XZ`, size 5, but the row's note carried
`object-symbol=?forward@Rva0002E802QuickMatchPreferences@@QAEXXZ`, because the
source emitted a plain member function called `forward` whose body is the
constructor thunk.

Consequences of that mismatch, both observed in this checkout:

- the matched 5-byte body is a thiscall tail call (`jmp`) to the matched
  QuickMatchPreferences constructor at 0x000AB6D0, i.e. exactly a constructor
  thunk, so the row name describes the body's role;
- consumers (`GameClient/GUI/GUICallbacks/Apt/OnlineQuickMatchConstructor.cpp`)
  construct the member subobject, which emits a reference to the row name. No
  object defines that name, so the unit could not link, and the alias that had
  been added for it (`= ?j_0002e802`) named a symbol the ledger has no row or pin
  for, which alias_guard cannot judge -- it fails the pre-commit hook for every
  author, not just the file's owner.

Repair: emit the body under the row's own name -- a constructor that forwards to
0x000AB6D0 -- so the row is satisfied natively and the consumer's reference
resolves with no alias. The body stays five bytes: the same tail call, only the
emitted symbol changes.

Boundary evidence: the row's own extent (5 bytes, 0x0002E802) and route
0x000AB6D0; `tools/pin_consistency.py --symbol` walked 0x0002E802 -> 0x000AB6D0
and reported the walked body as the QuickMatchPreferences constructor.
