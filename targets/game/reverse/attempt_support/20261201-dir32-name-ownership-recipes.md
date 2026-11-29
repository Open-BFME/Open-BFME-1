# dir32 "reference that name" rows: which levers actually work

Context: 340 dir32 rows remain in `targets/game/reverse/body_guard_baseline.csv`.
Each is one symbol reference whose *name* the record does not hold at the address
retail gives it. Two families, two different fixes; measured 2026-12-01 by squad2.

## 1. Works: the unit spells its own stand-in name (rename to the recorded name)

`GlobalDataConstructor.cpp` (commit 9c852c8a99) and
`TeamPrototypeDestructor.cpp` (e13be4c682): a per-TU stand-in class carried a
name nothing owns, so its inline ctor/dtor pushes at 0x00417BD9 / 0x0040D828
were findings. Renaming the stand-in to a name the record holds for *all* the
members the unit emits fixes it with zero byte change.

Recipe (10 minutes, no full gate):
1. `grep ',0x<VA>$' targets/game/reverse/dir32_addresses.csv` — the recorded
   names at that address are ICF-folded inline bodies, so several names share it.
2. For each candidate name, check *every* symbol the unit emits for that class
   (ctor, dtor, `?set`, `?releaseBuffer`, ...) is recorded in
   `dir32_addresses.csv`, `symbols.csv` or `functions.csv`. One missing member
   kills the candidate — `?set@RetailLayoutString@@QAEXABV1@@Z` is not pinned,
   and `pin_consistency.py` refuses to pin it (0x00887C90 already carries other
   identities).
3. `#include` the canonical header only if the header's class is byte-equivalent.
   For AsciiString it is NOT: its inline StringBase `set`/`releaseBuffer` move
   five relocation sites of GlobalData::GlobalData (+0x6cd/+0x94a/+0xc68/
   +0xc98/+0xdb0). Keep the per-TU layout copy and add
   `// class-gate: allow AsciiString <measured reason>`; the pre-commit gate
   then passes (adopt_header records the compiler's refusal of the swap).
4. `tools/eh_state_pins.py --source FILE --fix` after the edit (class renames
   renumber `$L` funclet labels).

## 2. Blocked without ledger work: a ctor/dtOR *pair* pushed by an array-construct helper

`0x004128FA ??1BfmeGdElem36@@QAE@XZ` + `0x00436E7B ??0BfmeGdElem36@@QAE@XZ`
(`GlobalDataConstructor.cpp`, three `6x3` arrays of a 36-byte lighting slot):

* the destructor half is easy: the sibling `GlobalDataDestructor.cpp` already
  spells the class `GdElemSlot`, and `??1GdElemSlot@@QAE@XZ` is recorded at
  0x004128FA. Renaming makes 6 references disappear, bytes unchanged.
* the constructor half then reads `??0GdElemSlot@@QAE@XZ` at 0x00436E7B, an ILT
  slot whose `jmp` reaches RVA 0x00083440, and *nothing* in the ledger owns
  0x00436E7B — so the renamed unit fails DIR32 with three references.
* `dir32_record.py record` cannot be used (it adopts a full gate's proposal) and
  a hand line is refused by `dir32_record_guard`: "nothing in the ledger owns
  0x00436E7B. Give the datum a data row first".
* unblock by landing a *matched* body at RVA 0x36E7B (`e9 c0 c5 04 00`,
  `jmp 0x483440` = `?get@Rva00083440Self@@QAEPAXXZ`) — `RvaShard2TailThunks.cpp`
  is the existing home for such thunks — or by any data row owning the address.
  Then rename the class and delete both baseline rows (shrink-only, -2).

The same knot explains the rest of the "already recorded as NAME (+N more)" rows
whose unit emits a *pair* of folded addresses: one class name cannot
address-encode two different folded bodies. Only ledger ownership of the
unowned half, or a stand-in name recorded at *both* addresses, closes them.
