# Combo box factory at 0x0047F6E0

`?gogoGadgetComboBox@Rva0047F6E0GameWindowManager@@UAEPAVGameWindow@@PAURva0047F6E0FactoryInput@@PAU_ComboBoxData@@PAVGameFont@@_N@Z`, 1,240 bytes, `[0x0047F6E0, 0x0047FBB8)`, in `GameWindowManagerGogoGadgetComboBox.cpp`.

**Extent.** The entry follows INT3 padding and installs the exception frame. Every path reaches the single `ret 0x10` at 0x0047FBB5. The retired MASM row at 0x0047F757 (1,121 bytes) began in the middle of this body, after the title-length test, so it was not a function.

**Operation.** The base window manager vtable at VA 0x00CF8B60 holds the ILT thunk 0x0001E4DE, which jumps here, in slot 24. That is one slot after the matched text entry factory (slot 23) and one before the default gadget look (slot 25), the Zero Hour declaration order. The body tests style 0x8000 (combo box), creates the window through slot 29, then creates a push button (slot 14), a text entry (slot 23) and a list box (slot 19), and ends in `GadgetComboBoxSetIsEditable`, `GadgetComboBoxSetMaxChars` and `GadgetComboBoxSetMaxDisplay`.

**Signature.** Four stack words: creation record, combo box data, font, flag. The record is the one the matched text entry (0x0047FCF0) and slider (0x0047D2B0) factories read: parent +0x00, status +0x04, width +0x10, height +0x14, instance data +0x30. The former ten-argument Zero Hour decoration cannot return with `ret 0x10`. The record's real type name is unknown, so no EA decoration can be produced and the ILT oracle contradicts any spelling of it. The owner therefore keeps an address-derived name, as the text entry factory does.

**Donor.** Open-BFME-2 `e2e99959950e`, `Code/GameEngine/Source/GameClient/GUI/GameWindowManager_gogoGadgetComboBox.cpp`, matched there at 0x002C2AF8. Applicable and adapted: BFME 1 vtable slots, no BFME 2 toolchain flags. One statement order differs: BFME 1 sets the list box style bits before clearing the image status bit, as Zero Hour does. The text entry label is one space, at VA 0x0108ED1C.
