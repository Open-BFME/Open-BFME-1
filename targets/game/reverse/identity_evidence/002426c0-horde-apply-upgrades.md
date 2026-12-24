# Horde upgrade distribution at 0x002426C0

Replaces the placeholder `?Rva002426C0@@YAXXZ` (an assembly dump) with the thiscall method
`Rva002426C0HordeInterface::rva002426C0(const mask &, const AsciiString *)`.

BFME 1 evidence:
- ECX is an interface 0xE4 bytes into the horde contain: the body passes `this - 0xE4` to the
  matched `BfmeHordeContainRoster::bfmeMemberNameMatches` (0x00242630) and walks the object list
  at contain +0x38.
- `ret 8`, with a 192-bit mask by reference and an optional name.
- Each set bit goes to the matched upgrade lookup 0x0010A950 on `TheUpgradeCenter`. The results go
  to the matched `Object::affectedByUpgrade` and `Object::giveUpgrade`.

Structure donor: Open-BFME-2 `HordeContainApplyUpgradeMask.cpp` (0x00472444), the same method on
the same interface with a wider mask. No caller names the BFME 1 method, so its name stays
address-derived.

The C++ source compiles to all 610 bytes, which ends the codegen blocker recorded in
`002426c0-masm-codegen-blocker.md`. The three remaining bytes depended on the helper loop: the
count has to be a second variable of the `for` header, not a statement before the loop.
