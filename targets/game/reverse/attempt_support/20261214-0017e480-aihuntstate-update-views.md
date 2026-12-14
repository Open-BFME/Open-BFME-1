# 0x0017E480 AIHuntState::update: exact in AIStates.cpp, and why it uses BFME views (2026-12-14)

**Landed.** `?update@AIHuntState@@UAE?AW4StateReturnType@@XZ`, 800 bytes, 28 relocations, is now
real C++ in `game/GameEngine/Source/GameLogic/AI/AIStates.cpp` (104/104 rows) and replaces the
naked lift `AIHuntState_update_Thunk.cpp`. The BFME 2 donor (bfme2-rebuild 9bb461a5) pointed
to the inline current-state test; every offset, constant and callee comes from BFME 1 retail
evidence.

**Why the views are not renames.** The TU's Zero Hour headers do not describe BFME's layouts
at the offsets this body reads, so the body reads them through TU-local views whose names
keep the `BfmeHunt` prefix. The real classes keep their names and stay declared by those
headers. The views and the offsets they model:
- `BfmeHuntObject`: contain at +0x1FC, AI at +0x204, and the other offsets the body reads.
- `BfmeHuntAI`: BFME vtable slots up to 76.
- `BfmeHuntTeam`: prototype at +0x04.

The two BFME constants differ from the shared header, so they become TU-local enums instead
of edits to that header:
- scan rate 15 (header `ENEMY_SCAN_RATE` is 30)
- `AI_PICK_UP_CRATE` 0x27 (header value 0x26)

`name_regression.py` pairs these new tokens with header names by token alignment. Those are
false pairs: no existing name was replaced. `AIUpdateInterface`, `Object`, `Team` and the
header's `AI_PICK_UP_CRATE` are all still in use.

**Measured levers.**
- The inline `m_currentState ? m_currentState->slot34() : true` test replaces the bank's
  explicit local: 62 to 58 bytes.
- `StateMachine` getGoalObject, isInIdleState and getCurrentStateID are plain member calls,
  not member-pointer ILT bridges: 58 to 0. A bisect of 14 builds showed any one bridge brings
  back the ESI/EDI `this` mirror.
- In the home TU, `m_huntMachine` and `m_nextEnemyScanTime` are read as members.

**New pin.** `?isInIdleState@StateMachine@@QBE_NXZ` at 0x0016A190. `ilt_oracle` CONFIRMED it;
retail calls it through ILT 0x0001450B; it is the body of the gen-alias row `?dup_0016a190`.
