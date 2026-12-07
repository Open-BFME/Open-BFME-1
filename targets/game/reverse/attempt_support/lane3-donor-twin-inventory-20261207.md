# Lane C: the anonymous-body pool measured against the BFME 2 donor (2026-12-07)

Wave 2, lane C (anonymous and carved bodies, donor-assisted). This note records
what the BFME 2 donor can and cannot do for the anonymous pool, so the next
session starts from the measurement instead of re-deriving it. It follows
`lane3-carved-queue-exhaustion-20261206.md`, whose findings still hold.

Donor: `inputs/reference/bfme2-rebuild`, revision `910e3752`. Read-only, read
from the parent checkout; `src/Code/<path>` is our `game/<path>`.

## 1. The pool, counted

`targets/game/reverse/functions.csv` carries **908 dump rows** (`source` ending
`.asm`/`.s`, 723,444 B) — the anonymous-body pool, every one of them open work
under `eligibility.is_dump_row`, and every one of them already investigated:

- **0 of 908 have no attempt record.** Each is named by at least one
  `re_attempts.log` line, which is why `next_work.py` reports
  `39 candidate(s) hidden as already investigated`.
- `list_naked_candidates.py game --ranked` serves 40 and all are attempted;
  `carve_unclaimed.py --summary` serves 7 (10,776 B) and every size band is one
  of the walls in the wave-1 note.
- The small end is not a shortcut. **104 rows of 20-140 B carry at most six
  attempt mentions, and 101 of them sit at RVA >= 0x00C0000**, the
  EH-cleanup-funclet region: they decode as the 7-8 instruction
  `mov eax,[ebp-X] / push eax / call ??3 / pop ecx / ret` and
  `lea ecx,[ebp-X] / jmp <dtor ILT>` pairs (0x00C5FDFE, 0x00C5FE11 in
  `part_buf.cpp`, 8-byte rows). Compiler-generated unwind payload, not bodies.

## 2. Donor coverage: 405 rows reach a file, 9 have a printed body

Mapping each dump row to its TU through `ea_evidence.csv` (`kind=file`, routes
`retail-run`, `wb1-run`, `zh`, `wb1`) and then into the donor tree:

- **405 dump rows map to an EA source path that the donor also has.**
- **93 of those carry an `ea_evidence` `kind=name` identity** (`Class::method`;
  a lead, never a BFME 1 name).
- **73 of the 93 also have a donor ledger marker** for the same `method@Class`
  (`// FUNCTION: BFME2 0x... size=N name=?method@Class@@...`). The marker
  carries BFME 2's address and size for the function.
- **Only 9 of the 73 have a printed donor body.** The other 64 markers are
  stubs: the donor ledger knows the function and its size but its own source for
  it is not reconstructed, so there is nothing to read. This is the single most
  important number here — the rebuild donor is a *ledger plus partial sources*,
  and for BFME 1's remaining anonymous bodies the sources are largely not there.

The nine, with retail size, donor size and how many attempt records name the row:

| RVA | retail | donor | hits | identity | donor body | donor read? |
| --- | --- | --- | --- | --- | --- | --- |
| 0x0057EDB0 | 514 | 327 | 7 | AptSkirmish::OnUpdateData | AptSkirmish.cpp:387 | yes |
| 0x008A15F0 | 718 | 562 | 8 | AptAnimationPoolData::tickIntervalTimers | AptAnimation.cpp:465 | yes |
| 0x0037C310 | 465 | 494 | 10 | EmotionNugget::CanBeActivatedFor | EmotionNugget.cpp:135 | yes |
| 0x003FDCF0 | 153 | 199 | 12 | Path::PeekPastClimbPortal | pathfinder_path.cpp:123 | yes |
| 0x0068BAC0 | 999 | 740 | 14 | LANAPI::handleRequestGameLeave | LANAPIhandlers.cpp:366 | **no** |
| 0x008BC3E0 | 767 | 688 | 17 | AptAnimationPoolData::HandleFocusButton | AptInput.cpp:609 | yes |
| 0x00741360 | 545 | 529 | 18 | W3DView::moveCameraOrLocatorAlongSplinePath | W3DView.cpp:1911 | **no** |
| 0x00680980 | 1380 | 1351 | 25 | NetPacket::getCommandList | NetPacket.cpp:4244 | **no** |
| 0x0067EE40 | 940 | 917 | 69 | NetPacket::ConstructNetCommandMsgFromRawData | NetPacket.cpp:3411 | yes |

**No candidate is a donor copy** — the closest is 16 bytes apart
(0x00741360) — so every port is an adaptation. Where a donor body was read the
log says what it bought: 0x0037C310 ("BFME2 donor `re-read-field` shape fixed the
EAX/CL rotation, 262 -> 34 diffs"), 0x008C5A60 ("Open BFME 2's GotoLabel has an
out-of-line ~EAStringC and gives no lever"), 0x003FDCF0 ("BFME 2 donor
Path::PeekPastClimbPortal, 199B, is a different body"), 0x0035DF10 cluster
(donor `less<>` dllimport inert), 0x00182F70 ("donor AIStatesBfmeOnExit.cpp
shapes on the 0.449 bank, 609 diffs").

The three never read — 0x0068BAC0, 0x00741360 and 0x00680980 — are the only
rows in this lane where a donor body exists, is unread and is the right function.
0x00741360 is the cheapest of them (545 B, a 529-byte donor body whose
`W3DViewMotionState` members name every field the previous 494-byte/0.72 draft
had to guess from retail).

## 3. Two negative measurements (do not repeat)

**Pointer/immediate start evidence produces no new carved rows.** Re-ran the
wave-1 recipe with the run length relaxed from >= 3 consecutive 4-aligned dwords
to **>= 1** (a single function-pointer slot is the one class the carver's
rel32/ghidra starts miss): 2,062 dword targets land inside uncovered gaps and,
after `BoundaryValidator.check_start`, `carve_unclaimed._end_for`,
`_conditional_escapes` and `check_end`, **one** survives — `0x0007AA03`, 560 B.
It is not a function: the address falls inside the body at 0x0007A9F4 (its first
bytes decode as `cmp [ebp-0x80],0xdead0007`, a continuation) and its single
reference is one `.rdata` dword at 0x00DE0FB8. With runs >= 3 (wave 1's setting)
the class yields the three rows it already recorded. The carver is not missing a
population.

**A one-off carve could not become work anyway** while the row is not in
`carved.csv`: the carver is that file's only writer. The class is closed until
the carver learns a start-evidence kind that beats rel32 + ghidra.

## 4. Where the remaining open work actually is

Not in this lane's body pool: every candidate is a documented wall (register
mirror, x87 residency, frame-slot packing, an ILT-window contradiction, a
SecuROM/GCC-frame body) or a boundary repair. The repairs a later session can
still take:

- `0x008B0B00` + `0x008B0B32` and `0x008B0CF0` + `0x008B0D21` are one ~483-byte
  function split across two rows each (guard half + continuation).
- `0x0083D930` (122 B) is the hot prefix of a 2772-byte `money_get<wchar_t>`.
- `0x003EC141` is 0x21 bytes into `?patchPath@Pathfinder` at 0x003EC120
  (1553 B); the frame-slot handoff `0x003ec120-patchpath-frame-slots.md` records
  1,400 compiled variants and never reached retail's 0x78.
- `0x0035A2A0`/`0x0035A060` (350 B each) are blocked-on chains whose callers
  0x0035DF10 and 0x0035DD40 measure EXACT, so one helper landing unlocks two
  more bodies. The new measurement (see `docs/shape_levers.md` and the log
  entry) is that the `size()` spelling of its inlined bounds check compiles the
  whole body with `this` in ESI instead of retail's EBX, so the attractor is lost
  from the prologue on, not by the vector operation.
- `0x003EDF90` (631 B) is byte-EXACT but cannot land: its pins
  `?slowDoesPathExist@Pathfinder` and `?clientSafeQuickDoesPathExist@Pathfinder`
  sit at ILT 0x0004A327 and the ILT guard contradicts both. `ilt_repair.py` only
  applies renames the oracle *confirms*, and the oracle has no name for that
  address, so no tool can retire them; this needs a decision, not a body.

## 5. Recipe, if the ledger changes

Scratch scripts in untracked `build/` reproduced every count above:

```python
import csv, pathlib
donor = pathlib.Path('<parent>/inputs/reference/bfme2-rebuild/src/Code')
files = {}
for r in csv.DictReader(open('targets/game/reverse/ea_evidence.csv', newline='', encoding='utf-8')):
    if r['kind'] == 'file':
        files[int(r['rva'], 16)] = r['value']          # first row wins
for r in csv.DictReader(open('targets/game/reverse/functions.csv', newline='', encoding='utf-8')):
    src = r['source'] or ''
    if not src.endswith(('.asm', '.s')):
        continue
    path = files.get(int(r['target_rva'], 16))
    if path and (donor / path).is_file():
        print(r['target_rva'], r['target_size'], path)
```

Marker versus printed body: take the row's `ea_evidence` name `C::m`, find the
`// FUNCTION: BFME2 ... name=?m@C@@` line in the mapped donor file and scan
forward until the next `// FUNCTION:` line. A line that mentions `m` with a `(`
and is not a comment is the definition; if the scan reaches the next marker,
the donor has the ledger row only.
