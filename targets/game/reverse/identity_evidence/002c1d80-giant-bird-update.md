# 0x002C1D80 is `GiantBirdAIUpdate::update`

Retail 1.03, 1015 bytes: 956 of code, then the two switch tables.

- **Thunk table.** `tools/ilt_oracle.py check` reports CONFIRMED (exact, p_false
  5.22e-04) for `?update@GiantBirdAIUpdate@@UAE?AW4UpdateSleepTime@@XZ` on this
  address (thunk 0x000133D6).
- **Class layout.** The body receives `this` 0x10 into the object: it reads the
  owner object at -8 and calls slot +0x214 of the vtable at -0x10 and slot 0 of the
  vtable at +0x10. The second of those is the `aiDoCommand` base that the matched
  constructor 0x002C2430 installs at +0x20 (`GiantBirdAIUpdate_aiDoCommand.cpp`).
- **Relative.** Battle for Middle-earth 2 has the same method. Reference:
  Open-BFME-2 `e2e99959950e`,
  `Code/GameEngine/Source/GameLogic/Object/Update/AIUpdate/GiantBirdAIUpdate.cpp:583`.
  The stored command replay, the two decays (0.8 and 0.9), the height status bit 6,
  the push handling and the state switch agree.

## What differs from the later game

- No orders-manager call and no status scope at the top, and no null test on the
  current locomotor.
- The pushed position is the last position with z + 4; the later game's unused
  vector sums are absent.
- States 1020 and 1023 have no arm.

## Names

Member names follow the later game's meaning where one is known
(`m_storedCommand`, `m_curLocomotor`, `m_stateMachine`); the others keep their
offset. `doLocomotor` is the later game's name for the slot +0x214 call.
The body of `Thing::bfmeRelativeAngleTo` repeats the matched one at 0x00150510.
