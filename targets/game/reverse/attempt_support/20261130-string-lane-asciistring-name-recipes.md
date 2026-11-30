# The strings name lane: what lands, what needs a header, what is a trap

Context: the `strings` family in `targets/game/reverse/link_queue.csv` (11 rows,
4.4 kB at the top) is almost entirely one defect: a **TU-local `AsciiString`
stand-in declares a member that retail does not hold**, so the unit references a
name with no definition (`unresolved`) or a COMDAT copy that is not retail's
body (`losers`, `wrong_selected`). Measured 2026-11-30, squads 14.

## 1. Works: put the member on the TU-local `StringBase<char>` (no header edit)

Every string member retail *does* hold has a matched row in
`game/Libraries/Source/string/StringBase.cpp`. Spell that name and the reference
resolves and stays faithful to retail's call target:

| member | matched name | body |
| --- | --- | --- |
| isEmpty | `?isEmpty@?$StringBase@D@@QBE_NXZ` | 0x0005E4C0 (22) |
| isNone | `?isNone@?$StringBase@D@@QBE_NXZ` | 0x008881A0 (16) |
| str | `?str@?$StringBase@D@@QBEPBDXZ` | 0x0005F270 (16) |
| getLength | `?getLength@?$StringBase@D@@QBEHXZ` | 0x0005E4A0 (14) |
| set(const char*, int) | `?set@?$StringBase@D@@QAEXPBDH@Z` | 0x00887D20 (50) |
| releaseBuffer | `?releaseBuffer@?$StringBase@D@@AAEXXZ` | **0x00887940 (134)** |
| clear | `?clear@?$StringBase@D@@QAEXXZ` | 0x000680C0 (5, `jmp 0x00887940`) |
| ~StringBase | `??1?$StringBase@D@@AAE@XZ` | 0x0005E490 (5) |

Steps that actually worked (commits 62ee574ffb, ca8f9bcc52, 9bd9bae94d,
24726413e3 on origin/master):

1. **Read retail's call site first.** `python3 tools/dis_retail.py <rva> <size>`
   and note the numeric target of the call: retail's string release is the
   *body* at **0x00887940**, not the `clear` thunk at 0x000680C0. Spelling
   `clear` there changes the relocation target and the census re-judges the
   whole body "not retail's body" — the exact regression this lane produced
   once.
2. Move the member onto the TU-local `template <typename T> class StringBase`
   (declare it, do not define it, when retail holds an out-of-line body), and
   reach it with the file's own idiom: `((StringBase<char> *)&x)->set(...)` or a
   `friend class <Owner>;` when the access digit must stay private (`AAE`).
3. Delete the `/alternatename:` pragma that used to paper over the missing
   definition. Nobody may re-add one: link_check ignores it and AGENTS.md rules
   it out.
4. `./build.sh <unit>`: expect `Functions: OK` and `DIR32 addresses: OK`, then
   `strings -a build/match/<obj>` to confirm the object holds only the
   `?$StringBase@D@@` spelling.
5. `python3 tools/link_check.py <unit>` before/after: the unit's
   `comdat/selected` line and the AsciiString-level names must disappear. A
   unit newer than the census (2026-11-29 bae96e9c26) reports
   `LINKED PREVIEW UNKNOWN` with a long stale-name list; the pass signal is the
   named finding going away, not the LINKED byte count.

## 2. Needs a header edit (do not do it per-file): the `ascii_string.h` forwarders

`game/Libraries/Source/WWVegas/WWLib/ascii_string.h` forwards `str`,
`getLength`, `isNone`, `isEmpty`, `clear`… to `StringBase<char>` with inline
wrappers, so **every** TU that includes it and calls them emits an
`?x@AsciiString@@` COMDAT copy that retail never linked (retail has one identity
per body). That is the real cause of `?getLength@AsciiString@` (2 files, 962 B),
`?str@AsciiString@` (214 B) and most of the ~100 duplicate `?compare@AsciiString@`
copies. Fixing it means editing the shared header and paying the full gate; a
per-TU call-site cast only helps a TU whose calls you convert (that is what
BfmeObjectReferenceStoreClear.cpp, doSingleBoneName.cpp and the two
`Rva00769?60StringForwarder.cpp` units did: the forwarders' `local.set(...)`
now reaches the 0x00887C90 `?set@?$StringBase@D@@QAEXABV1@@Z` row, which is
the address retail's own `call 0xc87c90` at +0x0065 names).

## 3. Measured traps (re_attempts.log has the rows; do not redo these)

- `??1UnicodeString@@QAE@XZ` in GameSpyAddText.cpp: the trivial `~UnicodeString()`
  is load-bearing. Giving it release semantics emits retail's 5-byte tail jmp but
  transposes the by-value `UnicodeString` parameter cleanup and
  `?GameSpyAddText` stops byte-matching.
- `??_7BfmeDBaseB@@6B@` / `??_7Gen_0042B9F0@@6BBfmeDBaseB@@@`
  (0x010EAD58 / 0x010F3554): ICF-fold knot, not rename debt. Those addresses
  already carry five other recorded names, so
  `build.unrecorded_dir32_problem` refuses any reference there (`others =
  at[base] - {sym}`) even when the name *is* recorded. Hoisting the stand-in's
  namespace to the global spelling does not clear the row and the scoped gate
  reports 0 baselined findings either way.
- 177 files still declare a local `void clear();`; the ones that matter are the
  files whose `clear` call retail resolves to a *call* (not an inline). Check
  each unit's bytes, never sweep.
