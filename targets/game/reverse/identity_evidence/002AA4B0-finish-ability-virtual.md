# SpecialAbilityUpdate::finishAbility 0x002AA4B0 is virtual

The row was named `?finishAbility@SpecialAbilityUpdate@@QAEXXZ`, a public
non-virtual member. The function and its class are unchanged; only the
access and virtual code is corrected, to `MAEXXZ`.

BFME 1 retail facts:

- Slot 17 of the SpecialAbilityUpdate vtable 0x010C37B8 holds thunk 0x004392B1,
  which jumps to 0x002AA4B0. The table's slot 0 is the matched
  `??_GSpecialAbilityUpdate@@UAEPAXI@Z`. `update()` 0x002AA9D0 calls slot 17.
- The matched siblings in the same table are protected virtuals: `onExit`
  (slot 11), `approachTarget` (12), `continuePreparation` (14) and
  `triggerAbilityEffect` (15) are all `MAE`.
- Zero Hour's SpecialAbilityUpdate.h declares finishAbility under `protected:`,
  next to triggerAbilityEffect.

Thunk table: `MAEXXZ` hashes to bucket 27494 and the old `QAEXXZ` to 27490. Both
fit the slot's window, so the table alone does not choose. `UAEXXZ` shares
bucket 27494, so public versus protected rests on the siblings and Zero Hour.

Consequence: the old spelling is an anchor in ilt_windows.tsv (slot 46012), and it
pins the previous slot, 46011 (thunk 0x004392AC -> 0x00387FB0), to bucket 27490
alone. `??1vector<UpdateModule*>` hashes to 27494, so ilt_oracle.py rejects it
there. That rejection rests on this wrong anchor.
