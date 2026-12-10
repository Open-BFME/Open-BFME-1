# CastleBehavior nearest/farthest member body at 0x00373090

## BFME 1 target evidence

- Boundary: `ret 0xC` at +0x13A ends the body and INT3 padding starts at
  +0x13D, so the body is 317 bytes. Every branch target lies inside the
  range. It is a thiscall with three stack arguments.
- Entry: ILT thunk 0x0002D015 (`jmp 0x00373090`, gen-thunk row
  `?j_0002d015@@YAXXZ`). `tools/callers_of.py 0x00373090` lists one caller,
  the matched `Rva002FE590ScriptActions::apply` (0x002FE590,
  Rva002FE590CastleBuild.cpp).
- Receiver: in that caller, ecx is the module that `Object::findModule`
  returns for `nameToKey("CastleBehavior")`. The same pointer is passed to
  0x0036FE10 (`NearestTemplate0036FE10::find`, through ILT 0x00026DEB)
  first, and to 0x00372FA0 (`Rva00372FA0Owner::method`, through ILT
  0x0000983B) on the other branch. Nothing names the method. The row keeps
  the bank's names `SelectProjectile00373090::select` and `Range00373090`
  (name_regression refused the address-only `Rva00373090::method` in their
  place). The return and position types follow the caller (it reads EAX as
  `Object*` and passes a `Coord3D*`), so the symbol is
  `?select@SelectProjectile00373090@@QAEPAVObject@@PAXPBUCoord3D@@H@Z`
  instead of the bank's `?select@SelectProjectile00373090@@QAEHPAXPBMH@Z`.
  These names are not proven: `SelectProjectile00373090` is a view of the
  CastleBehavior members, and renaming is left to the naming tools.
- Arguments: the caller passes the template from the thing factory, the
  address of a Coord3D copied from the object 0x0036FE10 returned, and a
  parameter word; it reads EAX as `Object*`. The body tests the template
  only through the sign bit of its dword at +0xCC and forwards it as the
  helper's third argument; it reads x and y of the Coord3D; the third
  argument selects mode 0 or 1, and any other value returns 0.
- Layout: the body reads the ObjectID vectors at +0xB8 and +0xDC (begin and
  end words) and the word at +0xA0, as 0x00372FA0 does on the same receiver
  (see 00372fa0-castlebehavior-id-vector-select.md). Object fields: +0x04
  template, +0x38/+0x3C position x/y, +0x74 ID (object.h).
- Member tests: a member is skipped when `findObjectByID` returns null, when
  its final template (`getFinalOverride` on a non-null override chain) has
  bit 0x200000 in the dword at +0xD8, or when
  `getProjectileUpdateInterface` returns null or its slot 3 answers true.
  The matched `Rva00372E40` (Rva00372E40.cpp) makes the same three tests.
- Distance and selection: retail computes the squared XY distance inline
  (`fld/fsub` on +0x38 and +0x3C, two products, `faddp`). Mode 0 starts
  from 0x4B18967F (9999999.0f) and keeps a member when `best >= dist`
  (`test ah, 1` / `jne`); mode 1 starts from 0.0f and keeps it when
  `best <= dist` (`test ah, 0x41` / `jp`). The kept ID is loaded before the
  bound is stored.
- Callees (`tools/callees.py 0x00373090 317`): `GameLogic::findObjectByID`
  via ILT 0x0001F253, `Overridable::getFinalOverride` via ILT 0x000022BB,
  `Object::getProjectileUpdateInterface` via ILT 0x0000DE9F, and
  `Rva00372E40` (`int __cdecl (void*, int, const void*, bool)`) via ILT
  0x000386FE with (+0xA0 word, kept ID, template, 0). Its result is returned.
- EA file evidence (ea_evidence.csv, wb1-run) puts 0x00373090 in
  GameEngine/Source/GameLogic/System/CastleSystem.cpp, like 0x00372FA0 and
  0x00372E40. This repo has no unit at that path, so the body goes in its
  own unit, following the CastleBehaviorRvaXXXXXXXX.cpp siblings.

## Donor evidence (Open-BFME-2 e2e99959950e)

- `CastleBehavior::rva0039815B(ThingTemplate*, const Coord3D*, int)` in
  Code/GameEngine/Source/GameLogic/Object/Behavior/CastleBehaviorNearestTemplate.cpp,
  BFME 2 retail 0x0039815B (232 bytes, ret 0xC). The same donor unit holds
  `rva00397429`, the donor of BFME 1's 0x0036FE10, which the BFME 1 caller
  calls just before 0x00373090 on the same receiver.
- Discovery: `bfme2_sweep.py compile` of the 30 CastleBehavior and
  CastleMember donor units never compiled before, then a shift-tolerant
  comparison of their COMDATs with the open BFME 1 rows. It ranked this donor
  body for 0x00373090 (mnemonic ratio 0.628, cosine 0.908). That is a lead,
  not identity. None of the 52 earlier re_attempts entries for 0x00373090
  mentions this donor.
- Carried from the donor: the control flow (null-template return, the mode
  switch that sets the bound before the loop, the list choice, the skip
  tests, the second mode switch with `best >= dist` / `best <= dist`, the ID
  stored before the bound) and the single helper call at the end.
- Not carried: BFME 2's offsets (+0x50/+0x74 lists, +0x38 helper context),
  its template KindOf tests (`m_kindof[2] & 0x1`, `m_kindof[4] & 0x400000`),
  its out-of-line distance helper 0x002615E3 (BFME 1 retail computes it
  inline), its template read without the override chain, and its names.

## Compiler result

- Flags, includes and the Object/ThingTemplate/override views follow the
  matched Rva00372E40.cpp.
- The earlier best source (re_attempts: 327 bytes, 225 non-relocation
  differences, shape 0.956) kept mode 1 as `best < d`. The donor-shaped body
  is EXACT: probe printed "EXACT (modulo relocation slots)" at 317/317, and
  add_match printed "Functions: OK 1/1 matched" and "verified OK — row is
  live".
- Single check: the same body with mode 1 written `best < dist` gives
  317/317 bytes with "1 non-reloc byte(s); first at +226" (the `test ah`
  mask), so retail's mode-1 test is `<=`. The other differences from the
  earlier source were not bisected.
