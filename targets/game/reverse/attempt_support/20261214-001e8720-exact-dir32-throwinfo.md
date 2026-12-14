# 0x001E8720 Weapon::reloadWithBonus: exact, landing blocked by Weapon.cpp's DIR32 (2026-12-14)

**State.** The bank `targets/game/reverse/attempts/0x001e8720.cpp` is byte-exact: 371/371 B,
14 relocations, `tools/probe.py` EXACT. The home-TU variant (the `#if 0` Zero Hour copy in
`game/GameEngine/Source/GameLogic/Object/Weapon.cpp` replaced by this body) is also exact.
In that variant the scoped build has 52/52 rows matched, and four sibling rows were probed
exact (getClipReloadTime, loadAmmoNow, clipToTerrainExtent, getStatus).

**Lever.** The bank was 15 diffs. Inside the inlined ammo-provider `count()` helper, copy the
argument of the +0x100 virtual call into a local before the call:
`{ BfmeHostERT *h = const_cast<BfmeHostERT*>(&at04->at4e8); return contain->at100(h); }`.
This one-step scratch-register rotation fixes all three sites:
- +0xF7: the bonus argument goes to EAX.
- +0x108: TheGameLogic is loaded into ECX.
- +0x151: the shared-reload loop compares before it stores.

The loop's "store order" was a register-allocation side effect; writing the order literally
in source does not move it. The BFME2-Rebuild donor (9bb461a5) has only BFME 2's simpler
164-byte body, so it was used as a semantic cross-check only.

**Blocker.** `add_match --replace-existing` into Weapon.cpp fails on DIR32. The failure is
pre-existing: HEAD's Weapon.cpp fails identically. `Weapon::xfer` +0x98 references the
compiler-generated `__TI1?AVXferException@@` throw info, whose retail VA 0x011DFE5C is
recorded only under placeholders (`g_guardTargetTypeThrowInfo` and three more). Any edit to
Weapon.cpp re-verifies the unit and is refused until that throw-info record is resolved
(BuffTransfer0040A260.cpp is blocked the same way).

**To land once it is resolved.** Replace the `#if 0` copy and its `present-unmatched` marker
with the body. Then run `add_match ... 0x001E8720 371 Weapon.cpp --replace-existing` and
delete `Weapon_reloadWithBonus_Thunk.cpp`. No new pins or data rows are needed.
