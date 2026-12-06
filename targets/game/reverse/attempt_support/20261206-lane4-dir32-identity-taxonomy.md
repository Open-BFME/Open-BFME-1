# Gate debt, duplicate identities: what closes a dir32 row and what cannot

Lane 4 of dispatch 2026-12-06 worked the 36 `dir32` baseline rows in
`build/dispatch100/lane4-items.txt`. Six closed, the rest fall into five shapes
listed here so the next agent does not repeat the investigation.

## How a row closes

`tools/build.py <source>` runs `build.unrecorded_dir32_problem` for every DIR32 in
the unit's matched rows. It returns None (the row passes, so its baseline line can
go) only in these cases:

1. `sym` is in `dir32_addresses.csv` (recorded) -- the address agrees.
2. `sym` is in `data_rows.csv` at that VA.
3. `sym` is in `symbols.csv` and `body_guard.callee_twin`/the ILT reaches it.
4. The name spells no address, a data row owns the address, or a primary vtable
   `??_7C@@6B@` whose retail slots reach a matched, non-generated `??_G`/`??_E`
   row of class C.
5. The name spells an address equal to `base` or `base - 0x400000`.

`tools/repair_queue.py pass-test '<line>'` deletes the line, runs the gate, and
restores it on failure. It needs a source: `locate_source` resolves a row whose
name a unit spells, which a decorated COFF name never is. The identifier fallback
added in this lane (commits d9082945, 48b4ae4c) resolves 23 of the 36 rows; the
remaining 13 stay ambiguous because several units spell the identifier, and the
`pass-test` answer for them is "no source spells ...; nothing left to verify".

## The shapes that closed (landed)

- **The private class IS the recorded class** (`??0BfmeElemBW` in
  Rva008947A0OwnerCtor.cpp is `??0Rva008947A0Elem` at 0x00C92B80): rename the
  private view to the recorded name, declare the destructor instead of defining
  it, and both references become owned.
- **The name spells the wrong address**: 0x0051B5F0 was a *different* matched
  function (`?copyPreset@Rva0051B5F0Owner`); naming the member `Rva004442AB`
  after its own address closes it.
- **One class name cannot spell both the constructor's address and the table's**:
  drop `virtual` from the class and store the table through a first member at +0,
  which keeps the constructor's bytes (`mov eax,ecx / mov [eax],offset table / ret`
  for the 9 B vfptr ctors, `mov [ecx],offset table / mov [ecx+4],eax / ret` for the
  18 B CullLink one) and lets the reference carry the table's address. The file's
  own precedent is `Rva007F5540VfptrCtor` taking `?g_bfmeVftBTWB` in
  game/GameEngine/Source/Common/UnclaimedVfptrCtors.cpp. Where nothing owns the
  table, reference it as `g_Va<VA>` (that spelling is what rule 5 accepts).

## The shapes that do not close (each needs a decision outside this lane)

- **Two recorded aliases at the address** (`dir32,0x004463AD` holds three
  destructor names; 0x01081238 holds six). Renaming to any one leaves the others,
  and `unrecorded_dir32_problem` reports "already recorded as <first other>".
  Retiring an alias needs `tools/dir32_record.py retire OLD --for NEW`, which
  refuses unless NEW is ledger-owned at that VA -- for a private class that means
  a matched, non-generated `??_G<OurClass>` deleting destructor, which none of
  these placeholders has.
- **The recorded identity is a different kind of datum**: 0x010860B0, 0x01095FBC,
  0x01083CFC and 0x01083D34 are recorded as scalars (`?g_target_...@@3HA`,
  `?R2Data...@@3HA`, `?Gen...@@3HA`) while our reference is a vtable; 0x010956C4 is
  recorded as a pointer table (`?g_010956C4@@3PAPBXA`). Naming our vtable after
  the scalar would compile to a different mangling and would assert something
  false, so it is not a repair.
- **One class, two retail addresses** (`??1Rva006967A0` at 0x004046F6 and
  `??0Rva006967A0` at 0x00431EDF; `??1Rva001976F0` at 0x001976F0 and
  `??0Rva001976F0` at 0x00439C2A; the StringBase singleton's static and its `??_B`
  guard). One name cannot encode both, and the other address's own row pins the
  name, so renaming trades one finding for another. `??1Rva00386070` (0x0042A8E2,
  recorded as `??1Rva00386080AsciiStringElement`) additionally collides with the
  matched constructor row `??0Rva00386070@@QAE@XZ` at 0x00386070.
- **The repair crosses into lane 5's list** (`dir32,0x004128FA,??1BfmeGdElem36`):
  renaming the element to the recorded `GdElemSlot` closes all six references but
  moves its constructor reference to `??0GdElemSlot@@QAE@XZ` at 0x00436E7B, which
  only `dir32,0x00436E7B,??0BfmeElemBW...` -- lane 5 item 16 -- excuses under the
  old name. Removing the user constructor instead is refuted: 4 of 10 rows stop
  byte-matching.
- **The reference comes from a shared header** (`dir32,0x0107388B,?TheNullChr@...`
  lives in game/Libraries/Source/WWVegas/WWLib/string_base.h): a header edit costs
  the full gate.

## Tools

`build/scratch/` in a worker worktree is untracked; the useful helpers were
`pt.py` (delete one line, build the named sources, restore on failure -- pass-test
with an explicit source) and `probe_all.py` (candidate units from a row's
identifiers, each built with the line deleted).
