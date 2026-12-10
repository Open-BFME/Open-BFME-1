# Owner deadline and revert body at 0x0037C600

## BFME 1 target evidence

- Boundary: `ret` at +0x1FB ends the body and INT3 padding runs from
  0x0037C7FC to the next row, `Emotion::xfer` at 0x0037C880, so the body is
  508 bytes. It pops no stack argument. Every branch target lies inside the
  range.
- Entry: ILT thunk 0x00015E2E is the only `jmp` to 0x0037C600 and nothing calls
  the body directly. Six call sites use the thunk: 0x0028EFE6, 0x0028F44C,
  0x002901CB, 0x00290EC4, 0x00291575 and 0x0029158A. The last three lie in
  the open 2,052-byte dump at 0x00290E50. Its re_attempts.log rows identify
  that dump as EmotionTrackerUpdate::update: constructor 0x00290740 installs
  vtable 0x010BE1D8, and slot 0 of that vtable reaches it. Those rows also
  list this body's ABI as unverified. It is a thiscall with no stack
  argument.
- Receiver: the same owner as the matched `Rva0037C310Owner::apply0037C030`
  (0x0037C030, in this unit). It holds the object at +0x00, the data block at
  +0x04, the target ID at +0x08, the template ID (16 bits) at +0x0C and the
  activation frame at +0x30, which apply0037C030 writes. The body adds a
  deadline word at +0x10 and two maps at +0x14 (int key, operator[] through
  ILT 0x000033AA) and +0x20 (unsigned short key, operator[] through ILT
  0x00028D0D). The matched `Emotion::xfer` (0x0037C880) serializes the same
  +0x08, +0x0C and +0x10 fields, the two maps at +0x14 and +0x20 (through
  the same two operator[] ILTs) and the words at +0x2C and +0x30, so the
  layouts agree.
- Data block: the body reads three delays at +0x10, +0x14 and +0x18 and adds
  each to GameLogic's frame word (+0x3C, read from 0x012F0898). It also reads a
  second FX list at +0x38 (apply0037C030 uses +0x30), the AI state selector at
  +0x4C, a second pair of model-condition masks at +0x7C and +0xCC
  (apply0037C030 uses +0xA4 and +0x54), and the delay +0x40, flag byte +0x44
  and value +0x48 that gate the attribute modifier.
- Calls, in body order: the two map operator[] ILTs; `queryAt001CF980` (ILT
  0x0002BE77) with its slot +0x4C object; `GameLogic::findObjectByID` (ILT
  0x0001F253); `FXList::bfmeIsBlocked` then `FXList::doFXObj` (ILTs 0x00011F77
  and 0x00022BBA), as in apply0037C030; the AI state-machine wrapper through
  pinned ILT 0x000486FD with the AI at Object+0x204; `Object::rva001CD300`
  or `Object::clearAndSetModelConditionFlags`, chosen by queryAt001CF980, as
  in apply0037C030; `notifyModelConditionChanged` after clearing bit 30 of the
  model-condition word at Object+0x124, the bit apply0037C030 sets;
  `copyString0037B0D0` (ILT 0x00041BF0) twice; and
  `Object::applyAttributeModifier` (ILT 0x00037A56), with releaseBuffer for
  each temporary string.
- Placement: targets/game/reverse/ea_evidence.csv gives EA's source file
  `GameEngine/Source/GameLogic/System/EmotionNugget.cpp` for 0x0037C600 by the
  wb1 route. That is the unit that holds apply0037C030.

## Donor source (Open-BFME-2 e2e99959950e6eebfe1ced5663aa05de320afc52)

`Code/GameEngine/Source/GameLogic/Object/Update/EmotionNugget.cpp` defines
`EmotionNugget::OnDeactivation()`. Its row there is 0x004DD2C0 (457 bytes).
The donor calls it a WorldBuilder call-graph lead, not a proof. A `bfme2_sweep
compile` of that unit with the BFME 1 toolchain emits 530 bytes. A
shift-tolerant alignment (difflib over the instruction sequences) scores it
0.883 on mnemonics and 0.734 on operands against this body: the same
deadline, FX, AI, model-condition and attribute-modifier blocks in the same
order. Earlier BFME 1 attempts (13 rows, best 505 bytes
with 355 differences) had not used it.

## Adaptations and what stays unproven

- BFME 1 differs from the donor in: GameLogic's frame at +0x3C rather than
  +0x40; the AI at Object+0x204, with no BFME 2 flag-184 store; the member
  `FXList::doFXObj` behind an explicit `bfmeIsBlocked` test (the sibling's
  form) rather than the donor's static call; and the BFME 1 data-block
  offsets above.
- Three source details give the exact bytes. The frame comes from an inline
  getter, as in the donor. The attribute delay and value come from inline
  getters on the data block. With direct member reads, the deadline add, the
  delay comparison and the argument push used other registers (21, then 9,
  then 4 differing bytes).
- The donor name is a lead only. The callers (Gen_0028EFD0::bfmeClear,
  Gen_0028F3E0::bfmeSet, Gen_002901C0::bfmeClear, 0x00290E50) and the owner
  have no proven EA names yet, so the body keeps the address-derived
  `Rva0037C310Owner::rva0037C600` name.

## Naming lead from the ILT oracle (2026-12-10, not applied)

The donor's names were tested against retail's incremental-link thunk table
with `python3 tools/ilt_oracle.py check NAME 0xRVA`. This tests six names
taken from the donor; it is not a brute-force search. Output as printed:

- `?OnDeactivation@EmotionNugget@@QAEXXZ` at 0x0037C600: `CONFIRMED
  p_false=2.61e-04  (exact)`; at 0x0037C030: `CONTRADICTED`.
- `?OnActivation@EmotionNugget@@QAEXPAVObject@@@Z` at 0x0037C030:
  `CONFIRMED  p_false=1.96e-04  (exact)`; at 0x0037C600: `CONTRADICTED`.
- `?OnActivation@EmotionNugget@@QAEXPBVObject@@@Z` (const target):
  `CONTRADICTED` at both addresses.
- For the owner: `?CanBeActivatedFor@EmotionNugget@@QAE_NHHPBVObject@@@Z`
  at 0x0037C310 (open, same owner layout): `CONFIRMED  p_false=8.48e-04
  (exact)`.

BFME 1's OnActivation takes one argument; the donor's BFME 2 spelling
`?OnActivation@EmotionNugget@@QAEXPAVObject@@H@Z` adds a duration. The
ledger rows keep their address-derived names (`Rva0037C310Owner::
apply0037C030`, `Rva0037C310Owner::rva0037C600`). The rename involves a
class change on hand-written bodies, which `ilt_repair.py` does not apply
mechanically, so it is left to the naming tools.
