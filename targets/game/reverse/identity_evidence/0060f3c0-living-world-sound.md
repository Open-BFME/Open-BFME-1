# 0x0060F3C0 and the thin living world audio constructor at 0x000B4780

- The call at 0x0060F3F9 goes to ILT 0x00009250, which jumps to 0x000B4780.
- 0x000B4780 (145 bytes) and 0x000B4690 (192 bytes) are two compiled copies of
  the same constructor, `AudioEventRTS(const AsciiString &, LivingWorldID)`.
  The ledger gives the plain C++ name to 0x000B4690 and the stand-in name
  `thinLivingWorldCtor` to 0x000B4780, see `AudioEventRTSThinExtraCtor.cpp`.
- A C++ caller cannot spell the stand-in name, because it is a method name
  without a return type. The caller therefore builds an `Rva000B4780AudioEvent`,
  a class derived from `AudioEventRTS` that adds only that constructor. Its
  name is pinned to ILT 0x00009250. The implicit destructor calls the recorded
  `AudioEventRTS` destructor through ILT 0x00026F35.
- `tools/ilt_oracle.py check` contradicts `playSound` as a method of
  `BfmeLivingWorldManager` at 0x0060F3C0: the name is outside every window of
  the thunk slot (p_false 3.26e-04). No other source names this method, so it
  keeps an address-derived name.

pin-identity-override: ??0Rva000B4780AudioEvent@@QAE@ABVAsciiString@@W4LivingWorldID@@@Z 0x00009250 caller=0x0060F3C0 the only call to ILT 0x00009250; the body is the thin twin of a constructor whose C++ name belongs to 0x000B4690 and its stand-in name cannot be spelled by a C++ caller
