# Lane C: the anonymous-body pool measured against the BFME 2 donor (2026-12-07)

Wave 2, lane C (anonymous and carved bodies, donor-assisted). This note records
what the BFME 2 donor can and cannot do for the anonymous pool, so the next
session starts from the measurement instead of re-deriving it. It follows
`lane3-carved-queue-exhaustion-20261206.md`, whose findings still hold.

Donor: `inputs/reference/bfme2-rebuild`, revision `910e3752`. Read-only, read
from the parent checkout; `src/Code/<path>` is our `game/<path>`.

## 1. The pool, counted

`targets/game/reverse/functions.csv` currently carries **908 dump rows**
(`source` ending `.asm`/`.s`, 723,444 B) — this is the anonymous-body pool, and
`eligibility.is_dump_row` treats every one as open work. It is exhausted as
pickable work:

- **0 of 908 have no prior attempt record.** Every one is named by at least one
  `re_attempts.log` line (that is why `next_work.py` reports
  `39 candidate(s) hidden as already investigated`).
- `list_naked_candidates.py game --ranked` serves 40 and all are attempted;
  `carve_unclaimed.py --summary` serves 7 (10,776 B) and all four size-banded
  families are the known walls listed in the wave-1 note.
- The small end is not a shortcut: **104 rows of 20-140 B have at most six
  attempt mentions, and 101 of those sit at RVA >= 0x00C0000**, the
  EH-cleanup-funclet region. They decode as 7-8 instruction `mov eax,[ebp-X] /
  push eax / call ??3 / pop ecx / ret` and `lea ecx,[ebp-X] / jmp <dtor ILT>`
  pairs (e.g. 0x00C5FDFE, 0x00C5FE11 in `part_buf.cpp`: 8-byte rows). They are
  compiler-generated unwind payload, not standalone bodies, and cannot be
  written as C++.

## 2. Donor-twin coverage: 405 rows, 73 with a same-name donor body

Mapping each dump row to its TU through `ea_evidence.csv` (`kind=file`, best
route `retail-run`, then `wb1-run`, `zh`, `wb1`) and then to the donor tree:

- **405 dump rows map to an EA source path that the donor also has.**
- **93 of those carry an `ea_evidence` `kind=name` identity** (`Class::method`,
  routes chain/direct/wb1/wb2 — a lead, not a BFME 1 name).
- **73 of the 93 have a donor body declared under the same `method@Class`**
  (donor `// FUNCTION: BFME2 0x... size=N name=?method@Class@@...` marker).
  That is the complete donor-portable named subset of the anonymous pool.

**No candidate is a donor copy.** Retail-size minus donor-size, minimum over the
73:

| RVA | retail | donor | delta | identity |
| --- | --- | --- | --- | --- |
| 0x00741360 | 545 | 529 | -16 | W3DView::moveCameraOrLocatorAlongSplinePath |
| 0x0067EE40 | 940 | 917 | -23 | NetPacket::ConstructNetCommandMsgFromRawData |
| 0x00246490 | 551 | 525 | -26 | HordeContain::backAwaySomeMembersFrom |
| 0x00182F70 | 1107 | 1135 | +28 | AIAttackMeleeHordeApproachTargetState::computePath |
| 0x00680980 | 1380 | 1351 | -29 | NetPacket::getCommandList |
| 0x0037C310 | 465 | 494 | +29 | EmotionNugget::CanBeActivatedFor |
| 0x0094A320 | 1370 | 1400 | +30 | DX8SkinFVFCategoryContainer::Render |

Nothing at delta 0, so the donor never hands over a body byte-for-byte: every
port is an adaptation, and the ones already tried say so in the log —
0x00182F70 ("BFME2 donor AIStatesBfmeOnExit.cpp shapes on the 0.449 bank,
609 diffs"), 0x0037C310 ("BFME2 donor `re-read-field` shape fixed the EAX/CL
rotation, 262->34"), 0x008C5A60 ("Open BFME 2's GotoLabel has an out-of-line
~EAStringC and gives no lever"), 0x0035DF10 cluster (donor `less<>` dllimport
inert). The donor has been consulted on the named subset; its remaining value
is in the unnamed rows, where the twin cannot be identified by name at all.

## 3. Two negative measurements (do not repeat)

**Pointer/mmediate start evidence produces no new carved rows.** Re-ran the
wave-1 recipe with the run length relaxed from >= 3 consecutive 4-aligned
dwords to **>= 1** (single function-pointer slots in `.rdata`/`.data`/`.idata`
are the one class the carver's rel32/ghidra starts miss): 2,062 dword targets
land inside uncovered gaps, and after `BoundaryValidator.check_start`,
`carve_unclaimed._end_for`, `_conditional_escapes` and `check_end` **one**
survives — `0x0007AA03`, 560 B. It is not a function: 0x0007AA03 falls inside
the body at 0x0007A9F4 (its first bytes decode as `cmp [ebp-0x80],0xdead0007`,
a continuation), and its single reference is one dword in `.rdata` at
0x00DE0FB8. With runs >= 3 (wave 1's setting) the class yields the three rows it
already recorded. The carver is not missing a population.

**A newly-carved row would not be pickable anyway** while its `carved.csv` row
is absent: the carver is the only writer of that file, so a one-off scan cannot
turn into servable work. This class is closed until the carver itself learns a
start-evidence kind that finds something the rel32/ghidra classes do not.

## 4. Where the remaining open work actually is

Not in this lane's body pool: every candidate is either a documented wall
(register mirror, x87 residency, frame-slot packing, SecuROM/GCC-frame body) or
a boundary repair. The repairs a later session can still take:

- `0x008B0B00` + `0x008B0B32` and `0x008B0CF0` + `0x008B0D21` are one ~483-byte
  function split across two rows each (guard half + continuation).
- `0x0083D930` (122 B) is the hot prefix of a 2772-byte `money_get<wchar_t>`.
- `0x003EC141` is 0x21 bytes into `?patchPath@Pathfinder` at 0x003EC120
  (1553 B); the frame-slot handoff `0x003ec120-patchpath-frame-slots.md` lists
  1,400 compiled variants and never reached 0x78.
- `0x0035A2A0`/`0x0035A060` (350 B each) are blocked-on chains: their callers
  0x0035DF10 and 0x0035DD40 measure EXACT, so one helper landing unlocks two
  more bodies. See the note in `re_attempts.log` for the size() mechanism
  discovery (the whole body rotates `this` from EBX to ESI).

## 6. The 60 rows whose attempt records never mention the donor

Of the 73 named rows with a donor body, only **13** have an attempt record that
mentions the donor at all (`donor`/`BFME 2`/`BFME2`/`rebuild`). The other 60 were
attempted against Zero Hour, a guessed layout or the assembly alone, so the donor
body at the listed path and line has never been read for them. Ordered by retail
size; `hits` is how many `re_attempts.log` lines name the row.

| RVA | retail | donor | hits | identity | donor body |
| --- | --- | --- | --- | --- | --- |
| 0x003FDCF0 | 153 | 199 | 12 | Path::PeekPastClimbPortal | pathfinder_path.cpp:123 |
| 0x00538530 | 279 | 244 | 64 | AptOnlineCustomMatch::UpdatePings | AptOnlineCustomMatch.cpp:141 |
| 0x001F9180 | 342 | 290 | 10 | DynamicPortalBehaviour::IsEndPortalAboveWall | DynamicPortalBehaviour.cpp:156 |
| 0x00139B40 | 350 | 211 | 40 | ThingFactory::newTemplate | ThingFactory.cpp:249 |
| 0x008CF030 | 380 | 1905 | 12 | AptActionInterpreter::_FunctionAptActionCallMethod | AptActionInterpreter.cpp:3437 |
| 0x003FC380 | 430 | 371 | 17 | PathfindLayer::ClassifyWallCells | pathfinder_path.cpp:411 |
| 0x0057EDB0 | 514 | 327 | 7 | AptSkirmish::OnUpdateData | AptSkirmish.cpp:387 |
| 0x00719CD0 | 534 | 394 | 12 | W3DShaderManager::createGaussianVector | W3DShaderManager.cpp:163 |
| 0x00741360 | 545 | 529 | 18 | W3DView::moveCameraOrLocatorAlongSplinePath | W3DView.cpp:1911 |
| 0x003EDF90 | 631 | 835 | 18 | Pathfinder::QuickDoesPathExist | pathfinder.cpp:1217 |
| 0x003EDC50 | 657 | 506 | 72 | Pathfinder::GetAircraftPath | pathfinder.cpp:1183 |
| 0x000F2A00 | 674 | 487 | 23 | Team::tryToRecruit | Team.cpp:1493 |
| 0x0041BAC0 | 695 | 513 | 8 | Drawable::createEmbeddedPortals | Drawable.cpp:2004 |
| 0x006B1690 | 695 | 323 | 16 | MilesAudioManager::processPushMusicRequest | MilesAudioManager.cpp:956 |
| 0x008BC3E0 | 767 | 688 | 17 | AptAnimationPoolData::HandleFocusButton | AptInput.cpp:609 |
| 0x0039F0A0 | 781 | 601 | 28 | ObjectFilter::testTemplate | ObjectFilter.cpp:151 |
| 0x003D2490 | 800 | 442 | 19 | LargeGroupAudio::parseLargeGroupAudioMapDefinition | LargeGroupAudio.cpp:68 |
| 0x00426C60 | 813 | 635 | 5 | Eva::iniParseNewEvaEvent | Eva.cpp:343 |
| 0x007BF3C0 | 824 | 736 | 6 | W3DVolumetricShadow::updateVolumes | W3DVolumetricShadow.cpp:179 |
| 0x00273F90 | 917 | 850 | 7 | AIUpdateInterface::update | AIUpdate.cpp:3539 |
| 0x000FFE30 | 974 | 1319 | 20 | BuildAssistant::isLocationLegalToBuild | BuildAssistant.cpp:564 |
| 0x002632F0 | 988 | 1051 | 8 | OCLSpecialPower::doSpecialPowerAtLocation | OCLSpecialPower.cpp:96 |
| 0x0068BAC0 | 999 | 740 | 14 | LANAPI::handleRequestGameLeave | LANAPIhandlers.cpp:366 |
| 0x0043E700 | 1002 | 846 | 29 | InGameUI::updateMilitarySubtitle | InGameUI.cpp:945 |
| 0x0024ED40 | 1066 | 1292 | 8 | SlaughterHordeContain::AddHordeMember | SlaughterHordeContain.cpp:242 |
| 0x006B9500 | 1071 | 903 | 24 | MilesAudioManager::addOrResumeAudioEvent | MilesAudioManager.cpp:946 |
| 0x00182F70 | 1107 | 1135 | 19 | AIAttackMeleeHordeApproachTargetState::computePath | AIStates.cpp:3132 |
| 0x002440E0 | 1147 | 939 | 20 | HordeMeleeSwarm::updateMeleeAttack | HordeMeleeSwarm.cpp:147 |
| 0x00574500 | 1152 | 890 | 12 | AptScoreScreen::OnSystemMsg | AptScoreScreen.cpp:154 |

These are the only rows in the anonymous pool where a donor body is both
identifiable and unread, so they are where a donor pass can still change an
outcome. Two cautions before using the line numbers: a donor body's size is BFME
2's, and the 0x003EDF90 entry is the opposite case - the exact body there is
Zero Hour's `clientSafeQuickDoesPathExist` and the donor's `QuickDoesPathExist`
(835 B) is a different function.

## 5. Recipe, if the ledger changes

`build/` scratch (untracked) reproduced both counts:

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

For the donor body of a mapped row, take its `ea_evidence` name `C::m` and grep
the donor for `name=?m@C@@`; the size in that marker is the BFME 2 body's size.
