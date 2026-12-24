# Name pairings from the removed draft of 0x001BB530

`targets/game/reverse/attempts/0x001bb530.cpp` was a draft. The exact body is now in
`game/GameEngine/Source/GameLogic/Object/LocomotorMovementSteps.cpp`. Compared over a
range of several commits, `tools/name_regression.py` pairs names of the draft with
unrelated names of the new sources.

- `move` to `rva001B7200`: the draft called the function at 0x001B7200
  `Rva001B7200Locomotor::move`. That body is matched in `functions.csv` as
  `?rva001B7200@Rva001B7200Locomotor@@QAE_NPAVObject@@PAVRva001B7200IdRecord@@@Z`
  (`Locomotor_rva001B7200.cpp`), so the new source calls it by its row name.
- `getFormationMovementSpeed` to `bfmeSetBlock`: not a rename. The draft called the
  thunk 0x000230AB by that name. The new source calls the same thunk through the pinned
  name `effectiveMaxSpeed`. `bfmeSetBlock` is the matched function at 0x001B51C0, which
  copies a 48-byte block.
- `Overridable` to `Rva0037C310Owner`: not a rename. `Overridable` is still declared in
  `LocomotorMovementSteps.cpp`. `Rva0037C310Owner` belongs to
  `EmotionTrackerUpdate_update.cpp`, which has nothing to do with this draft.
