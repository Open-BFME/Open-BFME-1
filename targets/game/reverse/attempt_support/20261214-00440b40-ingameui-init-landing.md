# 0x00440B40 InGameUI::init: landing notes (2026-12-14)

**Landed.** `?init@InGameUI@@UAEXXZ` is byte-exact in InGameUI.cpp (1091 B, 72 relocations;
the unit is 76/76). Identity: identity_evidence/0x00440b40-ingameui-init.md (vtable slot 1
via ILT 0x00425027; ilt_oracle CONFIRMED). It replaces the naked lift, which was misnamed
createReplayControl. Measured progress in differing bytes: 725 -> 477 -> 252 -> 0.

**Levers.**
- Retail-offset views for `this`, TheGlobalLanguageData, TheDisplay, TheTacticalView and
  TheWindowManager.
- The font copies use a one-pointer view with an inline `isNotEmpty()`
  (`m_data && m_data->length != 0`) and an inline `operator=` that calls
  `StringBase<char>::set`, written as the TU-local macro `BFME_INIT_FONT`.
- The window-file argument is
  `class BfmeInitWindowFile : private BannerStringBase<char>`, with an inline forwarding
  constructor and no destructor.
- The ControlBar is created as `new (BFME_INIT_CONTROL_BAR_SIZE) ControlBar`. Its placement
  operator new allocates 0x2F8 bytes, the size retail pushes and the extent of the matched
  ControlBarConstructor.cpp view, and it has a matching placement delete. The shared header
  is not edited.

**`TheBannerUI`.** 0x012F4B70 keeps its data row and definition in
InGameUICreateReplayControlThunk.cpp: `add_data_match.py` cannot repoint an existing row's
source. That file now holds only the definition; InGameUI.cpp declares it extern.

**Name-check false pairs.**
- `str` -> `BFME_INIT_FONT`: the body replaces the Zero Hour
  `font.name.str()[0] != 0` tests with the macro to get retail's inline sequence.
  `StringBase::str` is not renamed and is still used.
- `InGameUI` -> `BfmeDeletableSuperweaponInfo`: BfmeDeletableSuperweaponInfo already
  exists at HEAD (three occurrences). The checker aligned it against the InGameUI view
  that left the retired lift file. InGameUI keeps its name.
