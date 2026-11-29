# 0x00173470 AIMoveToState::onEnter — 321/322 B, shape 0.952, allocator residue

Preferred stash: `targets/game/reverse/attempts/0x00173470.cpp` (replaces the
0.55 draft). Verify with
`python3 tools/probe.py <copy under game/> '?onEnter@AIMoveToState@@UAE?AW4StateReturnType@@XZ' 0x00173470`.

## What is proven
* Identity: the LIFT name came with the naked thunk; both tails are `jmp` to the
  matched `?onEnter@AIInternalMoveToState@@…` thunk 0x00021E27, and the ctor at
  0x00173430 stores vtable 0x01098F08. Class home AIStates.cpp.
* Body = the already-landed sibling entry `AIMoveToStateSA::onEnter` (0x001737C0,
  `AIMoveToStateSA_onEnter_rva001737C0.cpp`) minus its formation tail plus the
  projectile half-height block. Six `StateMachine::getGoalObject` calls, one
  `AIUpdateInterface::getIgnoredObstacleID`, one
  `GeometryInfo::getMaxHeightAbovePosition`, one `Overridable::getFinalOverride`
  through ILT 0x000022BB, and `fmul ?g_bfmeK1253@@3MB` at 0x0107533C (not a
  literal 0.5f: retail reads the global).
* Offsets confirmed by the disassembly and reused from the landed siblings:
  StateMachine::m_owner +0x10 / m_goalPosition +0x24, Object::m_template +0x04 /
  m_position +0x38 / m_id +0x74 / geometry +0xac / m_ai +0x204,
  ThingTemplate::m_kindOf +0xc8 (0x02000000 = KINDOF_PROJECTILE),
  AIInternalMoveToState::m_machine +0x1c / m_goalPosition +0x24 /
  m_adjustDestinations +0x4c.
* The two critter-desync strings are the same pair the 0x001737C0 sibling uses
  ("setAdjustDestination(TRUE) 4" / "(FALSE) 5"): 0x01096494 and 0x01098F70.

## What is left (allocator only, no source lever found)
6 structural differences, all register materialisation:
1. the `else` copy: retail keeps `m_machine` in ecx across the `je`
   (`add ecx,0x24`) while ours reloads into edx (7 B for 3 B);
2. the template load: retail materialises `owner+4` in eax
   (`add eax,4; mov eax,[eax]`), ours folds the displacement (`mov eax,[ecx+4]`);
3. retail pops edi inside the projectile tail, ours shares one epilogue.
Tried and inert: `machine` hoisted before the `if` (317 B, loses a load),
`machine` assigned in both branches (321 B, banked), `StateMachine::getGoalPosition()`
accessor vs direct member copy, `int goalID` local for the id compare (needed —
it is in the bank), pointer-arithmetic template slot spelling, geometry via
pointer accessor (needed — bank), `ai` hoisted to the top (needed — bank; without
it the prologue pushes edi late and every offset shifts).

## Next lever to try
The then-branch wants `mov edi,[esi+0x1c]` (machine cached in edi after `ai`
dies). Something that makes retail's `machine` a *second* live local across the
mid-section, e.g. assign `machine = m_machine` right after the
`ignoredObstacleID` compare block and keep using it only through the template
test, then re-read `m_machine` for the goal calls.
