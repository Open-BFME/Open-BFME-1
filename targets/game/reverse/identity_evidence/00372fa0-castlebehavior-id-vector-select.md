# CastleBehavior ID-vector selection body at 0x00372FA0

## BFME 1 target evidence

- Boundary: `ret 0xC` at +0xB2 (0x00373052) ends the body and INT3 padding
  starts at +0xB5, so the body is 181 bytes. Every branch target lies inside
  the range. It is a thiscall with three stack arguments.
- Entry: ILT thunk 0x0000983B (`jmp 0x00372FA0`). Four call sites use it:
  `ScriptActions::doBuildBaseBuilding` and `doBuildBaseBuildingInSlot`
  (ScriptActionsBuildBase.cpp), `Rva002FE590ScriptActions::apply`
  (Rva002FE590CastleBuild.cpp) and the open dump 0x00377550.
- Receiver: in all three matched callers, ecx is the module that
  `Object::findModule` returns for `nameToKey("CastleBehavior")`; the same
  pointer is passed to 0x00371340 first. 0x00372B10, the matched
  `CastleBehavior::getModuleNameKey`, gives that module name. The receiver is
  therefore the CastleBehavior module. Nothing names the method. The row
  keeps the established bank name `?method@Rva00372FA0Owner@@QAEHPBXH_N@Z`
  (name_regression refuses `method` -> an address name). In the source,
  `Rva00372FA0Owner` is a view of the CastleBehavior members; renaming the
  owner is left to the naming tools.
- Layout: the body reads an ObjectID vector at +0xB8 and another at +0xDC,
  and the word at +0xA0. The CastleBehavior destructor 0x003728E0 frees
  vectors at +0xB8 and +0xDC, and the matched
  CastleBehavior::rva00371b00 (CastleBehaviorRva00371B00.cpp) walks both as
  ObjectID vectors. The source uses the same member view.
- Arguments: the first is tested only through the sign bit of its dword at
  +0xCC and is forwarded as the helper's third argument. The second is an
  index: -2 selects the loop over every ID, and other values are clamped to
  `[0, size-1]` with an unsigned upper comparison. The third is forwarded as
  the helper's fourth argument, which the matched helper declares bool.
- Callee: `Rva00372E40` (matched, `int __cdecl (void*, int, const void*,
  bool)`) through ILT 0x000386FE, twice. Retail returns its first non-zero
  result, otherwise 0.
- EA file evidence (ea_evidence.csv, wb1-run) puts 0x00372FA0, 0x00372E40 and
  0x00372BD0 in GameEngine/Source/GameLogic/System/CastleSystem.cpp. This
  repo has no unit at that path. The body therefore goes in its own unit,
  following the CastleBehaviorRvaXXXXXXXX.cpp siblings.

## Donor evidence (Open-BFME-2 e2e99959950e)

- `Rva003980BF::rva003980BF` in Code/GameEngine/Source/Common/
  Rva003980BFSelect.cpp, BFME 2 retail 0x003980BF (156 bytes, ret 0xC). It
  has the same algorithm: choose one of two ID lists by a template bit, then
  either try every ID through a cdecl helper with four arguments, or clamp
  the index and try once.
- Discovery: a shift-tolerant comparison of BFME 2 retail bodies with open
  BFME 1 rows ranked it first for 0x00372FA0 (mnemonic ratio 0.738, cosine
  0.947). That is a lead, not identity.
- Carried from the donor: the control-flow shape, the block-scope ID and
  result locals before each helper call, and the `else if (size() > 0)`
  form. Not carried: BFME 2's offsets (+0x38, +0x50, +0x74, template +0x108
  bit 0x1), its extra non-empty test on the alternate list, its element type
  or its names.

## Compiler result

- The banked source (targets/game/reverse/attempts/0x00372fa0.cpp, 0.9227)
  gave 181/181 bytes with 14 differences. Retail loads the ID into EAX and
  the +0xA0 word into EDX at both call sites. The bank used the opposite
  registers, and at the second site it loaded the flag first.
- The donor shape is EXACT (probe: "EXACT (modulo relocation slots)").
  Bisection: dropping the loop's `ObjectID id = *it;` local gives 31
  differences, starting at +0x00. Dropping the else-branch ID local gives 8,
  starting at +0x90. Dropping the `int index = which;` copy changes nothing.
