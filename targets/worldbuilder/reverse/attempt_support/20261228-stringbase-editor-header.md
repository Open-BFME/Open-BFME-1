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

## Still open in the family (all have a clean extent and nameable callees)

First-draft sizes, object against retail, `engine-speed` unless noted:
`startsWith(T*,int)` 69/67, `startsWithNoCase(T*,int)` 70/73, `endsWith(T*,int)` 87/85,
`endsWithNoCase(T*,int)` 91/91 with different bytes, `startsWithNoCase(const StringBase &)`
98/104, `removeLastChar` 58/61 narrow and 60/63 wide. `trim` (0x0012D640) and the
`AsciiString`/`UnicodeString` members that convert between the two were not tried.
`ascii_string.cpp` and `unicode_string.cpp` here still include the game header (a bare `string_base.h`, so the editor header must
not sit in their folder); none of
their rows touches a layout field.
