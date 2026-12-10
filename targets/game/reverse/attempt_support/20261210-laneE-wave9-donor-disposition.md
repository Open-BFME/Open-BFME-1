# Lane E, wave 9: donor disposition, the worker-worktree tooling gap, today's measurements

Lane E (donor reconstruction from `Open-BFME/BFME2-Rebuild`), 2026-12-10 19:00-21:00
UTC, base `origin/master` 1cc03e375b. Model deepseek-v4-1-flash-1017.

Read this before re-running the lane. It records (1) that the lane's three named
leads are now consumed, (2) a tooling gap that removes the lane's *sweep* half in
a worker worktree, and (3) four fresh measurements that close levers the earlier
notes left open, so they are not measured again.

## 1. The three "unread donor bodies" are read; none of them can land from source alone

| RVA | state on 2026-12-10 | where |
| --- | --- | --- |
| 0x00741360 `?moveCameraOrLocatorAlongSplinePath@W3DView@@AAEXH_N@Z` (545 B) | body **EXACT** (545/545, add_match verified `--replace-rva`); landing refused by `symbols.csv` pin `?moveAlongWaypointPath@W3DView@@AAEXH_N@Z` at the same address, which `ilt_oracle` CONTRADICTS. `ilt_repair.py apply --kind pin` refuses it because the words `moveAlongWaypointPath`/`W3DView` appear in sources (the one-argument overload at 0x0073CB10). No sanctioned writer can rename the pin, and `pin_consistency.py --delta` refuses the row on another identity. **Maintainer decision, not a body problem.** | `20261210-00741360-spline-step-landing.md` (+ its `.patch`) |
| 0x0068BAC0 `?handleRequestGameLeave@LANAPI@@IAEXPAULANMessage@@ABUIPAddr@@_N@Z` (999 B) | bank 999/999 B, 623 non-reloc diffs, shape 0.974. Donor fixed the `OnGameList` path (wave 53). Two residues left: entry zero register (`xor ebp,ebp` + `cmp reg,ebp` where retail uses `test`) and the rotated lobby loop. | `20261210-0068bac0-donor-ongamelist.md` |
| 0x00680980 `?getCommandList@NetPacket@@QAEPAVNetCommandList@@XZ` (1380 B) | measured quality 0.0935 (971 diffs on a 1520 B span). Real wall, not a source-shape near miss. | log rows at 23942..54750 |

Do not re-derive these. The only one that can move today is 0x00741360, and it
needs a pin rename that no tool is allowed to make.

## 2. The 20-row printed-body pool, restated with today's numbers

`20261210-rebuild-donor-printed-pool.md` tables the 16 printed bodies that route
through `ea_evidence` names. The ILT-name pass in
`20261210-ilt-confirmed-donor-names.md` reaches four more printed bodies that the
16-row table does not carry: **0x0017E480**, **0x00278830**, **0x0021FDC0**,
**0x001EBA30** (0x002AE950 landed as a lift in that pass). All 13 that are still
open (`eligibility.open_dumps`) and their banked shape as re-measured today:

| RVA | B | shape | first residue | attempt rows already spent |
| --- | --- | --- | --- | --- |
| 0x0037C310 | 465 | 0.994 | one inserted `mov ecx,esi`, retail +0x1b2 | 10 |
| 0x0021FDC0 | 732 | 0.996 | inlined `vector<Coord3D>` dtor start pointer (retail ECX) | 7 |
| 0x001EBA30 | 214 | (214/214) | `this`/owner ESI-EDI mirror | 43 |
| 0x00278830 | 99 | 0.95 | `this`/`ai` ESI-EDI mirror | 14 |
| 0x001043B0 | 572 | 0.929 | 2-instruction schedule + EAX/ECX in inlined `allocateID` counter | >20 |
| 0x00357FC0 | 748 | 6 diffs | `lea/push` temp register (ECX vs EAX) | >25 |
| 0x0067EE40 | 940 | 19 diffs | bank detaches on NULL, must not land | >120 variants |
| 0x00667320 | 526 | no bank | unrolled-loop CSE | — |
| 0x008BC3E0 | 767 | no bank | regalloc | — |
| 0x0019D2E0 | 239 | 0.82 | donor body is a different body | 28 |
| 0x003FDCF0 | 153 | 0.509 | x87 residency of the third float | 12 |
| 0x008A15F0 | 718 | 0.429 | 418 B | 8 |
| 0x00204B50 | 628 | 0.412 | frame-slot packing | 8 |

Three rows share one residue family — `this`/receiver in ESI (retail) versus EDI
or a caller-saved copy (ours): 0x001EBA30, 0x00278830, 0x0037C310. If one of them
falls, expect the other two to fall with the same lever. Nothing else in the pool
is a near miss.

## 3. Tooling gap: half of lane E cannot run in a worker worktree

`COMMON.md` says `build/` is empty in a worker worktree and forbids submodule
updates. `inputs/reference/open-bfme-2` and `inputs/reference/bfme2-rebuild` are
also empty there (they are submodules), and `bfme2_sweep.py` hardcodes
`DONOR = ROOT / 'inputs/reference/open-bfme-2'`. So in a worker worktree:

- runs: `probe.py`, `dis_retail.py`, `rotation_sweep.py`, `build.sh`,
  `add_match.py`, `re_log.py`, `eligibility`, `claims`, `globals`, `land`,
  `naming` (local ledgers only), and any direct `rg`/`read_file` on the parent
  checkout's donor tree;
- fails: `sources`, `compile`, `match`, `ranked`, `near`, `show`, `packets`,
  `scan` — the whole priorities 2-3 half of this lane.

Copying the parent's `build/bfme2_sweep/binary.json` (617 MB) does not help:
`ranked` rejects it as stale (`functions.csv` moved since 2026-11-16) and `scan`
cannot rebuild it without the donor image path.

Two ways out for the next dispatch, both cheap and neither taken here because
both are outside a lane's authority:
1. pre-initialize the two donor submodules in worker worktrees, or
2. let `bfme2_sweep.py` accept a `--donor-root` that may point at the parent
   checkout's read-only copy.

Until then, lane E on the game target is a **hand-port lane**: read the donor
with `rg`/`read_file` from the parent and measure with `probe.py`.

## 4. Measurements this session (all inert; do not repeat)

**0x0037C310** — retail 465 B, bank 467 B, 34 non-reloc diffs, shape 0.994, one
structural difference. Retail loads the AI pointer straight into the call
register:

```
retail  +01a8 mov ecx,[esi+0x204] / test ecx,ecx / je / call getAIStateType
ours    +01a8 mov esi,[esi+0x204] / test esi,esi / je / mov ecx,esi / call
```

Twelve spellings of that one line all compile to the identical 467 B / 34 diffs:
named local assigned from the accessor; direct `object->m_ai` twice; nested
`if (a) if (b)`; a scoped block around it; a function-scope declaration with the
assignment in place; `!= NULL` and `!= 0` tests; a `bool` result local; a
`bool s45 = ai && ...` local; `State45 == ...` swapped; `0 && != 0` on the same
member. The residue is therefore not reachable from that expression's spelling —
the allocator's choice depends on state the earlier statements left behind, and
12 B of address shift downstream (all 34 diffs) is a consequence of the one
insert.

**0x00278830** — the 2026-12-01 handoff listed "per-function pragma `optimize t`
with TU-wide `/Os`" as its remaining lever. Measured the mirror form on the
shipped 101 B bank: default flags plus `#pragma optimize("s", on)` around the
body (that is `/Os` for this function only) yields **98 B** and moves the first
divergence *earlier*, to retail +0x26 — the `ai = next` copy site — with 5
structural differences and shape 0.846. Under the pragma the loop rotation
changes, so pragma-scoped `/Os` does not buy retail's ESI/EDI pair on its own.
Four boolean-tail spellings under the pragma (`!= 0`, `? true : false`,
`if/return true/return false`, explicit cast) are inert at 97-98 B / 47-48 diffs.
The lever is closed unless the *loop* is rewritten to survive `/Os`.

**0x001043B0** — bank 572/572 B, 13 non-reloc diffs, single window. Retail
`+0c8 mov ecx,[ebx+0x10] / inc ecx / lea edx,[esp+0x14] / mov [ebx+0x10],ecx /
push edx` against ours `mov eax,[ebx+0x10] / lea edx,[esp+0x14] / inc eax /
push edx / mov [ebx+0x10],eax`: the same five instructions, a 2-instruction
schedule difference plus EAX-vs-ECX for the counter. This body is the whole
`DataChunk.cpp` TU (not a standalone shim), so the counter lives in the inlined
`allocateID`; changing it touches four other matched bodies in the same file.
Note also that the recorded `stc` at retail +0x228 is a data byte of the switch
tables inside the row extent, not code.

**0x003FDCF0** — unchanged: 148/153 B, shape 0.509, x87 residency of the third
float. No lever was tried; the bank's own note already lists the ruled-out set.

## 5. What the next agent should take, in order

1. 0x00741360 — get the pin renamed (maintainer) and apply the two-file patch.
   545 exact bytes for no source work. Everything else here is a codegen wall.
2. 0x0037C310 / 0x0021FDC0 / 0x001EBA30 / 0x00278830 — one lever, four bodies.
   All four are receiver-register residues in small bodies; attack the smallest
   (0x00278830, 99 B) first and carry the answer across.
3. Nothing else. The 16-row printed pool and its four extra rows are otherwise
   spent, and the ledger markers that remain are stubs with no donor body.

## 6. The receiver-mirror family is not a source-shape or a flag problem (measured)

The instruction was to grind the family (0x00278830 99 B, 0x001EBA30 214 B,
0x0037C310 465 B). Result: the mirror is **invariant**. Every measurement below
was taken with `tools/probe.py` against the retail body.

Retail's callee-saved pair is not a fixed preference, it is per body:

- 0x00278830: retail `mov esi,ecx` (walk pointer → ESI) and `mov edi,[ecx+0x204]`
  (successor → EDI); ours is the exact mirror.
- 0x001EBA30: retail `mov edi,ecx` (`this` → EDI) and `mov esi,eax` (owner →
  ESI); ours is the exact mirror again. Two bodies, opposite retail choices, and
  our build inverts both.

Shapes tried on 0x00278830 (all 99/99 B unless noted, all 26 diffs / shape 0.974,
2 structural): the shipped do/while; `for (; linked; )`; `while (linked)` with the
`ai = next` copy last (101 B / 74 diffs); `for (;;)` with a bottom test (114 B);
a combined `if (!next || isKindOf)` guard; a reload through an explicit
`Object *mobj` local; nested `if`/`else break`; a scoped `const cur` copy; and
`while (linked != 0)`. Four earlier shapes and four boolean tails from the
previous wave behave the same. `/Os` is the only thing that moved the pair, and
it does so by changing the loop rotation: `#pragma optimize("s", on)` around the
body gives 98 B with the first divergence moving *earlier* to retail +0x26.

Shapes tried on 0x0037C310 (all 467/465 B, 34 diffs, shape 0.994, one structural
difference): the shipped double accessor call; accessor into a named local;
`object->m_ai` twice and once with a cast; nested `if`; scoped block;
function-scope declaration; `!= NULL`, `!= 0`; a `bool` result local; a `bool s45`
local; swapped comparison; assignment inside the condition (`if ((ai = ...))`,
both the `&&` and the nested form); and a dead `object = object;` after it. The
inserted `mov ecx,esi` is byte-invariant, so it is the same allocator tie-break.

0x001EBA30 under `/Os` (whole TU) and under `#pragma optimize("s", on)`: 202/214 B,
164 diffs, shape 0.767 — the flag is not a lever for this family, it only moves
the loop/switch layout.

Conclusion to carry forward: do not spend another session on source spellings for
these three. Either the retail build's allocator ordered callee-saved registers
differently (the Rich header says the same cl 13.10.3077, so it is not a service
pack, and no flag we can set reproduces the pair without breaking the layout), or
the pair follows from a whole-program decision our per-TU build cannot see. A
landing needs one of those explanations, not another body.
