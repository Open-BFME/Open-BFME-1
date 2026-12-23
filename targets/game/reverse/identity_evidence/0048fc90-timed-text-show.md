# Timed text display at 0x0048FC90

Replaces the placeholder `?Rva0048FC90@@YAXXZ` (an assembly dump) with the thiscall method
`Rva0048FAC0Owner::rva0048FC90(const UnicodeString &, int)`.

BFME 1 evidence:
- ECX is the object and the body ends in `ret 8` with a text reference and a number of seconds.
- It passes the same ECX to 0x0048FAC0 and 0x0048F8C0, which are the matched
  `Rva0048FAC0Owner::appendWord` and `flushLine`. So the method belongs to that class.
- The line record on the stack is the matched `Rva0048FAC0Line`, and the list at +0x0C is the
  owner's entry list.
- The last loop calls the matched `layoutRva0048E730` through ILT 0x0001D30E.

Structure donor: Open-BFME-2 `IngameNoticeDisplay::Start`, the same method with the same calls. The
ILT oracle contradicts the decorations tried for descriptive names, so the BFME 1 name stays
address-derived.

The C++ source compiles to all 898 bytes, which ends the codegen blocker recorded in
`0048fc90-masm-codegen-blocker.md`. Two things were missing in the earlier draft:
- the body of 0x0048E730 has to be visible in the file, which fixes the slot of its result;
- the placement step adds the width returned by the element's own position setter, which fixes the
  ECX and EDX choice in the inlined loop.
