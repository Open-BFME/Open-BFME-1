# The editor's StringBase header, and the 48 bodies it released

Date: 2026-12-28. Model: claude-opus-5-6. Supersedes Wall 5 / lead 2 of
`20261211-laneWB-wave11-engine-walls.md` and wall 1 of
`20261211-laneD-wave10r2-shadow-tu-vein.md` for this class.

`worldbuilder/Libraries/Source/string/string_base.h` is the editor's own
`StringBase<T>`. Its buffer header has one extra leading dword (contents not
established), then `ref_count` +4, `length` +8, `capacity` +0xA, `data` +0xC.
Witnesses: 0x0001E627, 0x0001E687, 0x0012C400, 0x0012C490. `peek()` is out of line.

- `string/StringBase.cpp` (`engine-size`): 24 new rows, the size-optimised COMDATs.
- `string/StringBaseSpeed.cpp` (`engine-speed`): 24 new rows, the 0x0012B8A0-0x0012DC40
  block, where `strlen` is expanded in place.

## Shapes worth reusing

- The verifier counts every PROC in the listing, inlined helpers included. Use
  explicit specialisations, not `static __forceinline` helpers.
- `extern template` on an inline member stops the PROC but also stops the inlining.
- A file that expands `str()` in place without owning it can name the constant by its
  export, `?TheNullChr@?1??str@...`; the operand is checked against the export table.
- Wide `toLower`/`toUpper` need the character read into a `wchar_t` local first.

## Second pass, same day: 12 more bodies on the same header

`StringBaseSpeed.cpp` gained the pointer-and-length `startsWith`/`endsWith` forms and
their no-case twins, `startsWithNoCase(const StringBase &)`, both `removeLastChar` and
the narrow `trim`. `StringBase.cpp` gained `operator<<`. `AsciiString.cpp` and
`XferAsciiString.cpp` are new. What decided the shapes:

- The no-case comparisons import `_memicmp`, not `_strnicmp`.
- `removeLastChar` calls `ensureUniqueBufferOfSize` first and reloads the length after.
- Declaring `~StringBase()` without a body stops files over this header from emitting
  the destructor.

## Still open in the family

- `translate` (0x0012DA90, 0x0012DC40), `AsciiString::operator=` (0x0012DB40) and
  `operator+=` (0x0012DB80) taking the other string class. All four come out
  byte-exact in scratch under `engine-speed`, written as
  `format(AsciiString("%ls"), that.str())` with the constructor inline in the class.
  The file then also emits `??0AsciiString@@QAE@PBD@Z`, `??0UnicodeString@@QAE@PBG@Z`
  and `str()`, whose rows belong to `engine-size` sources, so the exact-definition rule
  refuses it. Passing a `StringBase<char>` instead avoids the extra bodies, but swaps
  two instructions.
- Both `format(AsciiString, ...)` members and `AsciiString(const UnicodeString &)`
  (0x0012DA20, 0x0012DBD0, 0x0012DAD0) push an exception handler address in `.text`
  that has no export to name it.
- `ascii_string.cpp` and `unicode_string.cpp` under `WWVegas/WWLib` still include the
  game header (a bare `string_base.h`, so the editor header must not sit in their
  folder); none of their rows touches a layout field.
