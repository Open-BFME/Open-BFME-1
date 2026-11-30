# ??_7ProcessAnimateWindow@@6B@ at 0x00CFA200 — what blocks the SlideFromRight dtor

State: the base vftable is emitted by `ProcessAnimateWindow.cpp` (the real upstream TU, which
includes `GameClient/ProcessAnimateWindow.h`) — its object defines `??_7ProcessAnimateWindow@@6B@` —
but nothing in the ledger records it, so `ProcessAnimateWindowSlideFromRight`'s complete destructor
(0x00495690, retail `c7 01 00 a2 0f 01 c3` = `mov dword ptr [ecx],0x010FA200; ret`) fails the DIR32
gate on that store. Retail's 28 bytes at RVA 0x00CFA200:
`20 1d 40 00 | 00 c5 c8 00 x4 | f6 0c 43 00 | 00 00 00 00` = slots 0x00401D20, four `__purecall`,
0x00430CF6, then the dword before the next table.

## Two routes tried, both refused, with the exact refusals

1. **Data row.** `python3 tools/add_data_match.py '??_7ProcessAnimateWindow@@6B@' 0x00CFA200 --rva
   --size 24 --model … --evidence … ProcessAnimateWindow.cpp` refuses:
   `add_data_match: no size is proven for ??_7ProcessAnimateWindow@@6B@: ??_7ProcessAnimateWindow@@6B@
   cannot be named from its TU` — the size is derived by compiling a probe TU that `sizeof`s the
   symbol, and `data_rows._cpp_data_access` has no C++ expression for a vftable (same grammar limit
   that refuses private static members). A vftable therefore cannot enter `data_rows.csv`.
2. **The gate's own vtable route (no record needed).** `build.unrecorded_dir32_problem` accepts a
   fresh `??_7…@@6B@` reference when `dir32_record_guard.function_owner_problem` proves ownership, and
   that function reports the *real* missing ledger entry:
   `no matched, non-generated ??_G/??_E deleting destructor row of ProcessAnimateWindow proves its
   vtable`. The other 7 classes of the family all have their `??_G…@@UAEPAXI@Z` row; the abstract base
   does not. `code_references(0x010FA200)` passes, so the table start itself is fine.

## The exact next measurement

Slot 0 of the base table is 0x00401D20, i.e. the base's scalar deleting destructor. Recording
`??_GProcessAnimateWindow@@UAEPAXI@Z` at RVA 0x00401D20 (30 B, as for the seven derived classes) is
refused: `range [0x00401D20, 0x00401D3E) overlaps matched row
?xfer00401C70@Path@@QAEXPAVXfer@@@Z [0x00401C70, 0x00402022)`
(`game/GameEngine/Source/GameLogic/Pathfinder/pathfinder_path.cpp`). So before this row can land,
someone must decide which of the two is wrong:

* that pathfinder row claims 946 bytes starting at 0x00401C70 and swallowing 0x00401D20, or
* slot 0 of 0x00CFA200 is not a function RVA at all (a secondary/adjustor slot, or the base image
  base is not the one the guard assumes).

Once the deleting-destructor row exists at the right RVA, the DIR32 store in 0x00495690 clears with no
`dir32_addresses.csv` edit and no full gate, and the family's last two rows land with the standard
recipe: `??1ProcessAnimateWindow@@UAE@XZ` at 0x004978B0 (pins 0x00015203 / 0x00043FB8, both claimed by
squad11 at the time of writing), the new `??_G…UAEPAXI@Z` row, and removal of the duplicate dtor
definition in `ProcessAnimateWindow.cpp`.

## Verdict on 0x00401D20 (settled by disassembly)

**0x00401D20 is not a function start.** `?xfer00401C70@Path@@QAEXPAVXfer@@@Z` opens at 0x00401C70
with a textbook SEH prologue (`6a ff | 68 90 ff 01 01 | 64 a1 00 00 00 00 | 50 |
64 89 25 00 00 00 00 | 83 ec 44`), and 0x00401D20 falls *inside* its instruction stream: the raw bytes
are `... 3b fb | 89 5c 24 5c | 89 7c 24 14 ...` (`cmp edi,ebx` at 0x00401D1D, then
`mov dword ptr [esp+0x5c], ebx` starting at 0x00401D1F). `tools/dis_retail.py 0x00401D1E 64` therefore
decodes `fb / sti` and `0x00401D20 48` decodes `5c / pop esp`, both impossible prologues — the
signature of an address one byte into an instruction. So the Path row's extent is legitimate and the
overlap refusal was correct: **slot 0 of the 0x00CFA200 table is not a deleting-destructor RVA**, and
`??_GProcessAnimateWindow@@UAEPAXI@Z` must not be recorded at 0x00401D20.

Corroboration that slot 0 of a table in this family is *not* the deleting destructor anywhere:
`??_7ProcessAnimateWindowSlideFromRight@@6B@` (0x00CFA254) reads
`[0x415203, 0x41b298, 0x44a886, 0x426d14, 0x4434a5, 0x430cf6]` and
`??_7ProcessAnimateWindowSlideFromBottom@@6B@` (0x00CFA2A8) reads
`[0x42a004, 0x426521, 0x41707b, 0x4256d5, 0x41f320, 0x430cf6]` — neither slot 0 is that class's
matched `??_G` row (0x00497940 / 0x00497940-family), and both tables end on the same 0x00430CF6.
Slot 0 is the first *declared* virtual, and the destructor slots sit at the destructor's declaration
position; the base table `[0x401d20, purecall x4, 0x430cf6]` is the four pure virtuals plus two
inherited/first-declared slots, which is exactly why no slot of it can reach a deleting destructor of
the class.

Consequence for the family: the DIR32 store in 0x00495690 cannot be cleared by recording
`??_GProcessAnimateWindow@@UAEPAXI@Z` at the table's slot 0. The remaining honest route is to find the
base's real deleting destructor body (a 30-byte thunk shaped like the seven derived ones: call the
matched `??1ProcessAnimateWindow@@UAE@XZ`, test the delete flag, `operator delete`) and give *that*
address the row, or to accept a `dir32_addresses.csv` record for 0x00CFA200 written by
`tools/dir32_record.py` after a full gate. `0x00401D20` is settled and must not be used.
