# AIFollowWaypointPathState::update at 0x001888B0

`?update@AIFollowWaypointPathState@@UAE?AW4StateReturnType@@XZ`, 835 bytes, `[0x001888B0, 0x00188BF3)`.

**Identity.** The constructor at 0x0017F980 installs the vtable at VA 0x0109A7B0. Slot 4 is the matched `onEnter` (0x0017A8E0). Slot 6 holds ILT 0x00047EEC, which jumps to 0x001888B0. The body calls the matched `computeGoal` and `getNextWaypoint` of the same class and `AIInternalMoveToState::update`, and logs `CritterDesync: ComputePath36` and `ComputePath37`.

**Extent.** The entry is `sub esp, 0x10` after padding and the last path ends in `ret` at 0x00188BF2. The retired row at 0x001888D9 (794 bytes, `__emit` data) was the tail of this body: it starts at `add eax, 0xC`, the middle of the `setGoalPosition(getLocation())` argument.

**Donor.** Open-BFME-2 `e2e99959950e`, `Code/GameEngine/Source/GameLogic/AI/AIStatesDerivedOnExit_ComputeGoal_ComputeGoal.cpp`, matched there at 0x00353F13. Applicable and adapted. BFME 1 differences: `Path::appendNode` takes no third argument, `adjustDestination` is lower case, and the goal update is `Pathfinder::updateGoal` with a source file and line. The donor showed that the two critter logs come after `friend_startingMove`, before `computePath`. The former bank had them on the failure paths.
