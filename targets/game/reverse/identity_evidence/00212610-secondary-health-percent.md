# Secondary-interface health percent body at 0x00212610

## BFME 1 target evidence

- Boundary: `ret 8` ends at +0x11D and INT3 padding runs from 0x0021272D to
  the next row at 0x00212780, so the body is 285 bytes. Two stack arguments
  (a float and a byte flag) are popped.
- Entry: ILT thunk 0x000498D7 is the only thunk-table `jmp` to 0x00212610. Its VA
  0x004498D7 occurs as a pointer in at least ten .rdata tables (RVAs
  0x00CA776C, 0x00CA7D4C, 0x00CA8064, 0x00CA83F4, 0x00CA8644, 0x00CA883C,
  0x00CA8BFC, 0x00CA8E6C, 0x00CA9124, 0x00CA9374). They are probably sibling
  vtables that inherit one slot. Their classes and slot index are not
  established here.
- Receiver: the body reads floats at this+0x08, +0x0C, +0x10 and +0x1C. It
  loads the owning Object from this-8 and reads three floats at Object+0x38. It
  calls applyAt at this-0x10 through ILT 0x0003808C, which leads to
  0x002115C0, the same destination the matched forwardSourcePosition
  (0x00211890) uses. Its else arm calls vtable +0x80 on this with a float and
  an int zero. The receiver is therefore a secondary interface 0x10 bytes into
  the object that owns applyAt.
- Strings: the three GetGameLogicRandomValueReal calls (pinned ILT 0x0002CCA5)
  pass `F:\bfme\Code\gameengine\Source\GameLogic\Object\Body\ActiveBody.cpp`
  (VA 0x010A7650) with lines 1156, 1157 and 1158.

## Donor source (Open-BFME-2 e2e99959950e6eebfe1ced5663aa05de320afc52)

`Code/GameEngine/Source/GameLogic/Object/Body/ActiveBody.cpp` defines
`ActiveBody::setInitialHealth(Real, Bool)`. Its row there is 0x004C0642,
319 bytes, and it is described as BodyModuleInterface slot 21 at secondary
this+0x10. `bfme2_sweep compile` of that TU with the BFME 1 toolchain emits
285 bytes, and `bfme2_sweep match` places them near (0.954) at 0x00212610.
After the line directive is changed to BFME 1's file and line 1156, one
scheduling residue remains in the donor TU: retail issues `fadd [esi+8]`
before `push 1.0f`. The donor also notes that a visible side-distributor
definition preserves the native vector-copy scheduling.

## Structural inferences and what stays unproven

- The BFME 1 source computes the scaled maximum into a local before saving
  the previous value: `target = maximum * (percent * 0.01f); previous =
  current; current += target - current;`. That spelling and a TU in which
  applyAt's definition is visible give the exact 285 bytes. The donor's
  in-place `+=` form and every respelling tested in a TU without applyAt's
  definition kept the scheduling residue or rescheduled the vector copy.
- The donor name and the shared ActiveBody file string make
  ActiveBody::setInitialHealth a strong lead, but they do not prove it. The
  BFME 1 vtable owners, the slot index and the ActiveBody layout at these
  offsets have not been reconciled. An earlier row also noted a conflict
  with a vtable pointer at +0x10 in the ActiveBody constructor. The body
  therefore keeps the address-derived `Rva00212610Owner::operation` name.
