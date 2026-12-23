# GadgetTextEntryInput at 0x004BEBD0

`?GadgetTextEntryInput@@YA?AW4WindowMsgHandledType@@PAVGameWindow@@III@Z`, 2,155 bytes, `[0x004BEBD0, 0x004BF43B)`: code through the shared `ret` at 0x004BF301, then the two switch tables (9 pointers and 21 selector bytes, 10 pointers and 211 selector bytes).

**Identity.** ILT 0x00028033 jumps here, and `tools/ilt_oracle.py check` reports the decorated name CONFIRMED (exact) for that slot. The body reads the entry record through `winGetUserData`, handles the IME character, key, mouse and hover messages, and calls `GadgetTextEntryInsertCharacter`, `GadgetTextEntryUpdateComposition` and `GadgetTextEntrySetCursorPosition`. The adjacent matched `GadgetTextEntrySystem` (0x004BE340) has the same signature.

**Donor.** Open-BFME-2 `e2e99959950e`, `Code/GameEngine/Source/GameClient/GUI/Gadget/GadgetTextEntryInput.cpp`, matched there at 0x00320DA9. Applicable and adapted. BFME 1 differences, all read from retail: message numbers 0x4030 and 0x4031 where BFME 2 has 0x4031 and 0x4032; hover cursor 0x2D where BFME 2 has 0x2C; Backspace has no test for an anchor above zero; Tab fetches the parent window inside each shift branch; carriage return leaves the function directly.

**Callee note.** The ledger row `GadgetTextEntryUpdateComposition` (0x004BE800) is declared `void`, but retail tests AL after both calls here. This unit keeps the ledger name and reads the result through a cast.
