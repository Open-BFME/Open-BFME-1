# Wave 10 lane C: how to judge a linking repair from a cold worktree

Written after nine repairs in this lane. Read this before spending time on a
`link_queue.csv` row; three of the walls below cost more than a task each.

## 1. The census index has to match the queue's census

A worker worktree has no `build/link_census/link_index.pkl`. Do **not** copy a
local one: every parent/leftover copy is older than the queue's census
(`2026-12-10 22:26` at `e07d34e4ab`), and `link_check.py` then answers
`LINKED PREVIEW UNKNOWN` for every name. Use

    python3 tools/link_check.py fetch-index

It fetches the daily workflow's index for the census the queue was built from.

## 2. A cold worktree cannot judge a definer it has not built

`link_check.py <file>` reads each referenced name's *definers* from the census's
objects. Those objects do not exist here, so every name comes back census-stale.
Compiling the definer (`./build.sh <its .cpp>`) turns the stale name into a real
verdict - this is what exposes a `selected`/`losers` fault at all.

The corollary is the hard wall: **a repair that changes a name can never show
`LINKED`**. The moment an object starts defining a name the census never saw,
`wrong_selected` puts it in `unknown` (`selection["changed"]`), and the verdict
stays `LINKED PREVIEW UNKNOWN` even though the fault is gone. Acceptable
evidence for a rename repair is therefore, in order:

1. `link_check.py <file>` no longer prints an `unresolved` line for the name
   (before: it did - cite the queue rank as the before-state);
2. `python3 tools/find_emitter.py '<mangled>'` names exactly one source;
3. `./build.sh` on both the definer and the caller: rows match, body guard clean;
4. `pin_consistency.py --check`.

Say plainly in the commit that this is not a LINKS claim.

## 3. `ilt_oracle` false-rejects some descriptive names

The pre-commit hook refuses a *new* name that `ilt_oracle` contradicts. It
contradicts at addresses where it has no business judging:

- `0x00682CF0` (`SeedNextCommandIDFromPlayerCount`): CONTRADICTED for
  `@@YAXG@Z`, `@@YAXI@Z`, `@@YAXF@Z`, `@@YAXE@Z`, `@@YAXJ@Z` **and** `@@YAXXZ`,
  all with the identical slot window `40083:24251-24261` - the window does not
  move with the decoration, so it is not judging the name.
- `0x00396B00` (`GameLogic::clearGameData`): CONTRADICTED for the ZH-documented
  name, whose call route (ILT `0x0001C46D` -> `0x00396B00`) is proven.

Practical rule: run `python3 tools/ilt_oracle.py check '<name>' <rva>` **before**
writing the body. `UNTESTABLE` means it cannot block (that is how the
`0x007D2340`, `0x007D2350`, `0x000E49E0` and `0x009ED2F0` corrections landed).
`CONTRADICTED` on several decorations at once = false reject; bank it with
`blocked "false-reject ilt_oracle"` and move on.

## 4. What the `unresolved` rows actually are

Two shapes, and only one is cheap:

- **A stand-in name for a body the ledger already matched.** The citing unit
  declares an address-derived class/method (or a `void`/`Int`-mismatched
  signature) and carries an `/alternatename` to bind it, or nothing binds it.
  Fix: name the call after the matched row (or correct the return type). No new
  name is created, so no gate hook cares, and the bytes do not move. Done here
  for ranks 39, 60, 116; rank 34 is the same shape but needs a new spelling.
- **A body that really does not exist in the ledger.** Then either write it
  (`add_match` after a byte match) or correct the row's identity to the pinned
  name, which needs `--correct-identity` plus an evidence note and must survive
  `ilt_oracle`. Done here for ranks 346, 371, 464, 465.

`?invoke@RvaXXXXXXXX` rows in `MemberOffsetTailThunks.cpp` are destructors far
more often than the address-derived name admits: an 8-byte
`add ecx,8 / jmp releaseBuffer` body is a class destructor whose string member
sits at +8. Converting the macro entry into a real destructor is byte-neutral
(the family TU has 212 rows; 211 stay matched while one is repointed).

## 5. Not fixed, and why

- `??1Rva00800780Addr@@QAE@XZ` (rank 108). `symbols.csv` pins it at `0x007E86C0`,
  but that is `??1Rva007E8810Message@@QAE@XZ` (`mov [ecx],0x1129358; ret`, the
  matched row's note names the Rva007E87C0 deleting vtable), and the pin's own
  note calls itself an "alias". `Rva00800780Addr` in
  `Rva007F4BB0AriesUdp.cpp` has virtuals of its own, so its destructor is a
  different body at an address nobody has found yet. The alias hides a missing
  body; retire the pin when its real address is proven.
- `??1Rva00899F00Base@@UAE@XZ` (rank 192) and `??1Rva00821C10Base`-style rows.
  Pin says virtual (`UAE`), the matched row says non-virtual (`QAE`): the two
  spellings differ in whether the body stores a vptr, so this is a body question,
  not a naming one.
- The six `??0Rva...Proxy/Subobject` rows in `GameAudio.cpp` (ranks 431, 433, 437,
  438, 439, 440) and `??0Rva00124F60AllocatorProxy` (rank 430). Their addresses
  hold 11-byte gen-alias rows whose `object-symbol` is an STLport
  `_STLP_alloc_proxy` constructor - **stlport family**, another contributor's.
- `?bfmeDoPF/?bfmeDoOX/?bfmeDoPG/?bfmeDoPB/?bfmeDoPH/?bfmeDoPC`
  (ranks 414-420). Pinned to `?bfmeFindV20/?bfmeRFindV41/?bfmeFindV39` - a
  `__thiscall void(void*,void*,int)` stand-in pointing at a `__stdcall
  int(const char*,unsigned,unsigned)` body. The pin itself is the over-claim;
  do not rename anything to fit it.
- `??0Path@@QAE@XZ` (rank 9, 1,653 B): see
  `20261211-003fd790-path-ctor-ilt-wrong-emitter.md`. Needs a `Path` layout change
  in the sweep shim, i.e. a header edit this wave forbids.

## 6. Rows this lane closed

`0x007D2340` (rank 464), `0x007D2350` (rank 465), `0x000E49E0` (rank 346),
`0x009ED2F0` (rank 371) by identity correction; ranks 39, 60, 116 by binding the
call to the matched body. Ranks 34 and 9 are banked blocked with the exact repair
written down.

The queue is stale: `??1Rva007D2360@@QAE@XZ` and `??1Rva007D3580@@QAE@XZ` were
still listed as `unresolved` when this lane started and are fixed in it, and
`??1Rva007E8810Message`-style rows list files whose objects no longer emit the
charged name.
