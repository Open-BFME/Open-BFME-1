# Lane B (wave 2): stale queue rows, one landed datum, and the leads left open

Census 0a8783cc46 (fetched 2026-12-07; the queue predates several wave-1
landings, so check the provider before working a served row).

## Rows the queue still serves that are already fixed or already link

Verify with `--census-only` before spending time; each was confirmed here.

| served row | verdict measured |
| --- | --- |
| 0x00005696 `?bfmeDrop1024@BfmeN1024@@QAEXH@Z` (BfmeConv1024.cpp, 1,314 B) | **LINKS already** at this census, 1,314 B credited. Nothing to land. |
| `?g_Rva0130A708@@3QBDB` (V2FeslResultCursors.cpp, 1,639 B) | fixed by wave 1 (a2498692c9, after the census); provider sits in V2FeslTxnRequests.cpp:120. Census verdict stale. |
| `?StaticGameLODNames@@3PAPBDA` (INI_fieldParsers.cpp, 624 B) | fixed by wave 1 (147c89255c); `data_rows.csv` has the row. Census verdict stale. |
| `?compare@AsciiString@@QBEHPBD@Z` (StatsCollector.cpp, 1,882 B) | see the family note `20261207-asciistring-compare-comdat-family.md`; retail's copy is the 5-byte ILT thunk at 0x0004B01A, ours is a full body, so the same "remove the wrong emitter without changing the inlined call site" wall applies. |

Landed here: `?g_0130A5F4@@3PBDB` @ 0x0130A5F4 (Rva007F14B0BlobWriter.cpp,
564 B), a loader-zero cell with one absolute retail `.text` reference at
0x007F14C1.

## Leads left open

1. **`?bfmeSpecialBlock1286` / `?Effects0040A260` / `?bfmeMemCopy` had no
   address when this lane looked**: only `dir32_addresses.csv` rows give an
   address-derived datum a place to land. `?g_bfmeSpecialBlock1286@@3DA` is at
   0x012D5598 (dir32) with five absolute `.text` refs, so it is *not* a
   single-reference loader-zero cell like the Fesl ones: settling what those
   five sites read is the prerequisite.
2. **`?bfmeDeleteSelf@BfmeOwnedD@@QAEPAXI@Z`** (link_queue rank 39, 690 B;
   blocks Bfme5SelfRangeClears.cpp and Rva00241F10MemberAttackTarget.cpp) is an
   ILT thunk per its own comment: retail 0x0000E4A8 -> 0x001CBDC0. Resolve it as
   `?j_XXXXXXXX` by address, not as a new provider.
3. **`?bfmeStop@BfmeStopF@@QAEXXZ`** has no definition and no reference outside
   the three Bfme5 range units; `??0/??1_Loc_init@ios_base@_STL@@QAE@XZ` is the
   known dllimport/`__imp_` problem documented in `game/stlport/X4Filebuf.cpp`
   and `game/stlport/FilebufShowmanycChar.cpp` — read those two first.
4. **`Bfme5VectorMemberDtors.cpp` does not take the memmove repair.** Its
   matched `??0Gen_00366B90` row (0x00366B90) calls retail's memmove
   *indirectly* through the IAT (`ff 15 5c 94 35 01` at +0x95) while the
   `extern "C" __declspec(dllimport) memmove` form emits a direct `e8` to the
   0x009F6EC6 thunk. That unit needs the function-pointer shape and therefore a
   provider answer for the IAT slot itself, which a program definition cannot
   give.
5. **The rest of the Bfme5 synthetic units** (Bfme5ClearsWithTails,
   Bfme5SelfRangeClears, Bfme5WideStringRanges, Rva00900E40Constructor,
   Rva00900FF0Destructor) each need two to four more `?bfme*` / `GenBase*` /
   `BfmeThing*` providers. They are cheap individually but share no cause, so
   each is its own identity question.
