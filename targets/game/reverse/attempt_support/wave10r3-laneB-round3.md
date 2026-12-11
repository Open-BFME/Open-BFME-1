# Wave 10 round 3, lane B: what closes the queue, and the two things this round added

2026-12-11, model=deepseek-v4-1-flash-1017. Lane `build/dispatch100/wave10/laneB-lifts.md`,
queue `python3 tools/lift_lane.py` (74 servable, 51,756 B). Read this as the delta on
`wave10-laneB-lift-queue-status.md` (round 1), `wave10r2-laneB-integer-residue.md`
(round 2) and `wave10r3-laneB-codegen-flag-axis.md` (this round's flag sweep).

## The honest headline: nothing in my half of the queue is two edits from landing

I worked the bottom of the queue as instructed (smallest first, under ~1 KB) and measured
every row before touching it. Round 1 and round 2 of this same lane had already closed the
small end, so this round's value is that it *closes axes* rather than bodies. Eight of the
nine rows I probed are at walls that the earlier notes name correctly; the two facts that
are new are below and both are refutations.

## New this round

1. **The per-TU codegen-flag axis is dead for the whole queue.**
   `wave10r3-laneB-codegen-flag-axis.md` has the ten-row table. `/Ot`, `/Oy`, `/Gd` are
   byte-identical to the unmodified bank everywhere; `/Ob1` collapses four banks (so the
   inline-versus-call decisions already match retail); `/GS-` *grows* `0x00293990` and
   `0x006AC1A0`, which proves those two banks already carry a cookie. With round 2's `/Os`
   this closes the standard flag family: no flag is worth a lift round again.

2. **`0x00666300`'s ninth history clear has no memset form at any of its three sites.**
   The 2026-11-14 handoff left two leads open (memset for the ninth only; memset with the
   compare flipped). Both are dead: the flipped compare is impossible (retail's
   `mov eax,[ebp+0x12028]` is already `m_localSlot`), and making the *first two* clears
   memset instead measures 564 B / 395 diffs from +0x19 -- the largest regression of the
   set. The residue is the schedule of two independent instructions (`mov ecx,0x800` before
   `lea edi,[ebp+0x10024]`), and no loop spelling, named reference, or pointer-walk bound
   moves it.

## Row states as measured this round (probe, this checkout)

| rva | size ours/retail | diffs | shape | what the residue is |
| --- | --- | --- | --- | --- |
| `0x00396D40` `?Rva00396D40DoSetRallyPoint` | 880/880 | 22 | -- | ESI/EDI role mirror; retail loads arg1 *after* the three register saves. Probe it under the name the TU defines -- under the ledger name it returns NOT IN OBJECT. |
| `0x00667320` `?beginPlayerLeave@BFMEConnectionManager` (QAEHE) | 522/526 | 154 | 0.977 | bank recovered from attempt_history this round; its recipient loop tests a dereferenced pointer where retail tests a slot index against +0x12028, and 11 reloc sites misalign. Must be rewritten. |
| `0x001FB5D0` `??0MobMemberSlavedUpdate` | 229/652 | 133 | 0.159 | the ctor body already sits in its real TU; the 423 missing bytes are the inlined base chain. Layout work. |
| `0x0077B090` `??1W3DModelDraw` | -- | -- | -- | no bank; the TU emits `??_G` but no `??1`. Needs the W3DModelDraw layout before a body can exist. |
| `0x0049FC90` `setControlBarSchemeByPlayerTemplate` | 818/818 | 6 | 1.000 | one scratch pair: retail holds the saved pointer in ECX and the global in EAX, we swap them. |
| `0x00357FC0` `ReadParameter` | 748/748 | 6 | 0.991 | two scratch picks of the same kind (a pushed temporary's address; an index/result pair). |
| `0x001458A0` `parseModuleName` | 782/772 | 29 | 0.967 | two bytes per ternary site where the destination register equals the source (`je/add/jmp` instead of `lea/jne`). Not a merged parent+catch. |
| `0x001043B0` `writeDict` | 572/572 | 13 | 0.929 | round 2's plan holds: the +0xC8 window is one register/order pick inside the inlined counter bump, and 20+ spellings of it are the same IR. |
| `0x006AC1A0` `isMusicAlreadyLoaded` | 465/456 | 316 | 0.810 | zero-register tie (retail ESI, ours EBX) that cascades; bank header records 17 perturbations. |

## What I did *not* find

- No row in the bottom half whose bank is close enough to land by recolouring. The three
  sub-10-byte rows (`0x0049FC90` 6, `0x00357FC0` 6, `0x001458A0` 10) are all pure
  register-choice residues, and the four flag/`/Os` sweeps say no TU option reaches them.
- `shape_family_levers.py` offers no applicable alternative for `0x00396D40` (register,
  sib, copy, store all empty), and `0x006AC1A0`'s header already records that the generator
  yields one choice there.

## The one lever that would still move this queue

Every remaining integer row is the same statement: **MSVC 7.1 picked a different
callee-saved or scratch register from the one retail picked**, for a value whose live range
is identical. What is missing is a lever that changes the *weight* the allocator assigns to
a value without changing the instruction count -- `docs/shape_levers.md` has entries for
frame slots, EH state stores, block scoping and statement-shape restoration, but none for
this. Candidates worth trying by whoever takes it next: a value that is read once more after
the join (for `0x0049FC90`), and a construct whose fill expands count-first for a
constant destination (for `0x00666300`). Both are guesses; neither was tested.

Recorded refutations worth keeping: intrinsics for the 35 MMX/SSE rows (wave 9), `/Os`
(round 2), the whole flag family and all three memset sites of `0x00666300` (this round).
