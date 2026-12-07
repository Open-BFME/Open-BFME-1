# The AsciiString `?compare` COMDAT family: 83 units, one emitted copy they must not emit

Census 0a8783cc46. `link_check.py --census-only` on every member of the family
reports the same single blocker:

    comdat  ?compare@AsciiString@@QBEHABV1@@Z  (retail: unproven and differs from the kept copy)

Family: the 83 `game/**.cpp` units whose TU-local `class AsciiString` view
carries the memcmp `compare` member inline (the string/stlport `[skip]` set in
`link_check.py near`). `rg -l 'int compare\(const AsciiString' game/` lists them.

## Measured facts

- The ledger row `?compare@AsciiString@@QBEHABV1@@Z` is 0x0005FEB0, 92 B,
  `matched` in `game/Libraries/Source/string/StringBase.cpp` with
  `object-symbol=?compare@?$StringBase@D@@QBEHABV1@@Z;C++ alias`. It is the one
  copy of this shape in the retail image: a byte scan of
  `inputs/baselines/bfme1/retail-1.03-unpacked/files/lotrbfme.exe` for the
  20-byte prologue
  `8b442404 8b00 85c0 53 7406 0fb75804 eb02 33db 85c0 5657 8d7808`
  finds exactly one hit, RVA 0x5FEB0.
- Retail's copy ends `85 c0 75 04 2b d3 8b c2 5b c2 04 00` (`sub edx,ebx;
  mov eax,edx`), i.e. the **assign form** of `StringBase<char>::compare`
  (`if (result == 0) result = myLen - len; return result;`).
- The family's own emission is also 92 B and differs in exactly that tail:
  `85 c0 75 04 8b c2 2b c3 5b c2 04 00` (`mov eax,edx; sub eax,ebx`), the
  **early-return form** (`if (result != 0) return result; return myLen - len;`).
- The family's 24 matched `_M_find` rows require the early-return form: switching
  the member to the assign form byte-fails 23 of 24 rows, target
  `... 85 db 75 08 2b ea 8b dd 85 db 74 06 ...` against compiled
  `... 85 db 75 08 2b ea 89 6c 24 10 74 06 ...` (a stack temp instead of `ebx`).
  So the call sites and the out-of-line copy demand *different* source shapes,
  which is why the row's alias to StringBase's body cannot be spelled from this
  class view at all.

## Why the copy is emitted (objdump of the TU's own object)

`?compare@AsciiString@@QBEHABV1@@Z` (section 3) is referenced only from
`??8@YA_NABVAsciiString@@0@Z` (the static `operator==`) and from
`??R?$equal_to@VAsciiString@@@_STL@@QBE_NABVAsciiString@@0@Z`. The out-of-line
`equal_to` copy inlines `operator==` but leaves a direct call to `compare`, so
`compare` is referenced and cannot qualify for `link_census.keep_rule`'s
`unreferenced` exemption.

## Hypotheses tested and ruled out

1. **Declare `compare` only and inline the comparison into the free
   `operator==`.** Fails to compile: `StringBase::m_data` is private and
   `string_base.h` only has `friend class AsciiString; friend class
   UnicodeString;`, so a free function (friend or not) cannot read it.
   (C2248 on four lines.)
2. **Adopt retail's assign form verbatim** to make our copy identical to the
   kept one. Links in principle, but byte-fails 23/24 rows (see above).
3. **`__forceinline` on the member.** All 24 rows stay byte-exact, but the
   symbol is still emitted, and still referenced by the `equal_to` copy.
4. **`__forceinline` on the free `operator==`.** Same result: both
   `?compare@AsciiString@@QBEHABV1@@Z` and `??8@YA_NABVAsciiString@@0@Z` are
   still emitted because the `equal_to` copy is the referencer.

## What the next agent should try

- Settle the identity first: `python3 tools/one_identity.py` on 0x0005FEB0. If
  retail has no out-of-line `AsciiString::compare` at all (only
  `StringBase<char>::compare(const StringBase<char> &)`, which the C++ alias
  suggests), this row's `?compare@AsciiString` name is a second real name at one
  address — an over-claim to retire per AGENTS.md, and the census message
  "retail: unproven" already says it cannot judge. Retiring the alias should let
  all 83 units link with no source change; that is a ledger decision, not a
  linking respell, which is why it was not taken here.
- Otherwise the copy has to stop being referenced: the only remaining lever is
  the `equal_to` out-of-line instantiation, which comes from `_STL` headers we
  may not edit.
- A per-TU workaround (renaming the member so no retail name is emitted) was
  considered and rejected: it invents a class member name and leaves a
  fabricated COMDAT in every one of the 83 objects.

## State left behind

`game/Libraries/Source/WWVegas/WWLib/RvaHashFindAsciiString.cpp` is unmodified
(`git checkout` restored). Nothing in `game/` is non-matching. Claim on
0x000B8A10 released.
