# 0x004BE210: the text entry cursor helper keeps an address-qualified name

- `tools/ilt_oracle.py check` answers CONTRADICTED for
  `?GadgetTextEntrySetCursorPosition@@YAXPAVGameWindow@@I@Z` at `0x004BE210`
  (p_false=1.96e-04). Eight other signatures of that name and fourteen other
  spellings were tried; none fits the ILT window.
- The pin was already in `ilt_contradicted_baseline.txt`, and earlier attempts
  in `re_attempts.log` refused the name for the same reason.
- The body moves the cursor of a text entry gadget and scrolls the visible text,
  which is what the old words say. They stay, with the address added, as for
  the Pathfinder pins in `20261220-issue-210-pin-retirement.md`.

pin-identity-override: ?GadgetTextEntrySetCursorPositionRva004BE210@@YAXPAVGameWindow@@I@Z 0x000148A8 caller=0x004BE340 the matched hand-written GadgetTextEntrySystem calls ILT 0x000148A8 under the address-qualified name; the old GadgetTextEntrySetCursorPosition pin is retired as ILT-contradicted
