# 0x0038D100: GameLogic load screen step

`?rva0038D100@GameLogic@@QAE_NXZ`, 1516 bytes including its jump table. The
real name is not recovered, so the function keeps its address.

- Its `this` is a GameLogic: it calls `destroyLoadScreen` (0x00382CE0) on
  itself, reads m_frame at +0x3C through TheGameLogic, and uses m_loadScreen
  at +0x118 the way 0x00382CE0 does. Both callers pass TheGameLogic.
- 0x00382CC0 is called on the same `this` with an integer load progress.
- 0x004893C0, 0x004893D0, 0x004893E0 and 0x00489410 are called on the pointer
  that also receives `setGroup`, `reverse` and `isFinished`, that is
  TheTransitionHandler. They are named by address on that class.
- 0x0038BD90 builds, from an AsciiString passed by value, the one-pointer
  holder that goes by value to `postTimedOp`. The ledger names that body
  `Rva0038BD90NamedPtr`, so this file uses that class and calls the matched
  `postTimedOp` through a pointer type that takes it. The `postTimedOp` row
  calls the same one-pointer holder `LoadGameFadeHolder`.
- It is not `deleteLoadScreen`, the name its two callers borrowed. It returns
  a Bool, and the delete-and-clear body is the separate function 0x00382CE0
  that it calls. The pin `deleteLoadScreen@GameLogicClientUpdate` is removed
  and the callers use the address-derived name.
- 0x012F089C is a float loaded, converted to int for 0x00382CC0 and stepped by
  0.25. No name is known for it.

Shape: the two fade posts go through one forced-inline helper. Its scope gives
the group name's temporary a stack slot apart from the scoped guard's.

pin-identity-override: ?rva0038D100@GameLogic@@QAE_NXZ 0x00040791 caller=0x0006B910 the client update calls thunk 0x00040791 (jump to 0x0038D100) on TheGameLogic; the body returns al=1 on every exit and calls the real delete-and-clear body 0x00382CE0, so the borrowed name deleteLoadScreen is wrong
pin-identity-override: ?rva0038D100@GameLogic@@QAE_NXZ 0x0038D100 caller=0x0006B910 the row for the same body: the client update reaches 0x0038D100 through thunk 0x00040791, and the borrowed deleteLoadScreen name belongs to 0x00382CE0
