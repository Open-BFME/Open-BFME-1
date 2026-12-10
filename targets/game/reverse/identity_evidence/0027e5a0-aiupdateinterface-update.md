# AIUpdateInterface::update at RVA 0027E5A0 (843 B)

All identity facts below come from BFME 1 retail 1.03; the BFME 2 donor
(Open-BFME-2 76f0baefa6 `AIUpdateInterfaceUpdate.cpp`) only supplied the
statement shape.

## Identity (established)

- `tools/ilt_oracle.py check ?update@AIUpdateInterface@@UAE?AW4UpdateSleepTime@@XZ 0x0027E5A0`
  gives CONFIRMED (exact, p_false 5.87e-04). symbols.csv already pins that
  name at ILT 0x00028772, the thunk that jumps here.
- The matched `DeployStyleAIUpdate::update`
  (`game/GameEngine/Source/GameLogic/Object/Update/AIUpdate/DeployStyleAIUpdate_update_BFME.cpp`)
  calls `AIUpdateInterface::update()` through that thunk.
- The body's receiver is the +0x10 UpdateModuleInterface subobject:
  `mov edi,[esi-8]` loads the owner Object and feeds direct
  `Object::setStatus` calls.

## Retired name

The lift row called this body `??1AnimalAIUpdate@@UAE@XZ`. The ILT oracle
contradicts that name here (slot 32329, window 20136-20144). AnimalAIUpdate's
vtable 0x010C5668 slot 0 (the ??_G wrapper 0x002B3130) calls 0x002B2F60, which
restores the six vtables the AnimalAIUpdate constructor installs: that is its
destructor, already ledgered as `??1Rva002B2F60FlatDtor@@UAE@XZ`. See the
`re_attempts.log` verdicts for 0x0027E5A0.

## Boundary

843 B, 0x0027E5A0 through `ret` at +0x34A, the same extent as the lift row.
The verified C++ reproduces every instruction (`tools/probe.py`: EXACT
modulo relocation slots).

## Callees pinned by address

0x00273F90 (ILT 0x0000DA80) and 0x0027C250 (ILT 0x00020FA9) are gen-dump
bodies with no name. Both are thiscall with no stack arguments (plain `ret`);
the two calls are the branches of one if/else whose eax result becomes the
sleep value. They are pinned as
`AIUpdateInterface::rva00273F90` / `rva0027C250` (ABI-only, identity
unproven).
