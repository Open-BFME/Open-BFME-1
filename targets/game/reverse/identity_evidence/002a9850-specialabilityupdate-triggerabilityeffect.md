# 0x002A9850 SpecialAbilityUpdate::triggerAbilityEffect (2,403 bytes of code, 2,531 with its switch tables)

- `tools/ilt_oracle.py check ?triggerAbilityEffect@SpecialAbilityUpdate@@MAEXXZ 0x002A9850`: CONFIRMED (exact, p_false 9.78e-04).
  The IAE, UAE and QAE spellings are CONTRADICTED.
- The derived overrides at 0x00298680, 0x0026DA00, 0x0026C9E0 and 0x00267D80 (`?triggerAbilityEffect@...@@MAEXXZ`) call this body
  first, through ILT 0x0003FA30, with their own this pointer and no arguments.
- The body follows Zero Hour's SpecialAbilityUpdate::triggerAbilityEffect: experience and skill points for triggering, the trigger
  sound, a switch on the special power type, loss of stealth. Its strings are "AutoHealBehavior", "SpecialDisguiseUpdate" and "StealthUpdate".
- The old row name `??1WeaponSetSpecialAbilityUpdate@@UAE@XZ` is wrong. That destructor is the matched body at 0x0026DCB0
  (`??1WeaponSetSpecialAbilityUpdate@@MAE@XZ`). A destructor does not award experience or play a sound.
- name_corrections.json lists two false pairs (`Player`, `rvaSlot00`): the banked attempt called these callees through address-named
  function pointers. The new file declares their owner classes. No descriptive name was replaced.
