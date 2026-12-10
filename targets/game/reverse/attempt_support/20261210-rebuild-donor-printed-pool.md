# Open dumps with a printed BFME2-Rebuild body (2026-12-10)

Wave 53, rebuild-corps lane. Donor `inputs/reference/bfme2-rebuild` @
2d1a75fbbfef. Updates `lane3-donor-twin-inventory-20261207.md` (910e3752,
9 printed bodies).

## Count

- 883 open dump rows (`eligibility.open_dumps`), 402 of them with an
  `ea_evidence.csv` file that the donor also has, 103 of those with an
  `ea_evidence` name.
- 16 of the 103 have a printed donor body (a non-comment line after the
  `// FUNCTION:` marker); the other markers are stubs. One more pairing
  comes from a `symbols.csv` pin rather than a name (same three NetPacket /
  LANAPI rows). String-literal matching of all 883 dumps against the donor
  added no new pair.
- Landed this wave: 0x0057EDB0 (BfmeAptScreenSkirmish slot 5, donor
  `AptSkirmish::OnUpdateData`), commit 6f91b804d. Exact but blocked by a
  stale pin: 0x00741360 (commit e937473eb).

| RVA | B | identity lead | donor body | state on 2026-12-10 |
| --- | --- | --- | --- | --- |
| 0x00204B50 | 628 | ReplenishUnitsBehavior::update | ReplenishUnitsBehavior.cpp:96 | frame-slot packing wall |
| 0x00357FC0 | 748 | Parameter::ReadParameter | Scripts.cpp:1641 | 6 B, round-robin step |
| 0x00667320 | 526 | ConnectionManager::processPlayerLeave | ConnectionManager.cpp:1299 | unrolled-loop CSE |
| 0x008BC3E0 | 767 | AptAnimationPoolData::HandleFocusButton | AptInput.cpp:609 | regalloc |
| 0x00666300 | 578 | ConnectionManager::disconnectPlayer | ConnectionManager.cpp:1152 | 9 B: `mov ecx,0x800` / `lea edi` order in the third history reset |
| 0x0019D2E0 | 239 | TeamsInfoRec ctor | SidesList.cpp:561 (61 B) | different body |
| 0x0037C310 | 465 | EmotionNugget::CanBeActivatedFor | EmotionNugget.cpp:135 | 34 B, ESI vs ECX |
| 0x003FDCF0 | 153 | Path::PeekPastClimbPortal | pathfinder_path.cpp:123 | different body |
| 0x0057EDB0 | 514 | AptSkirmish::OnUpdateData | AptSkirmish.cpp:387 | landed |
| 0x0067EE40 | 940 | NetPacket::ConstructNetCommandMsgFromRawData | NetPacket.cpp:3411 | 19 B |
| 0x00680980 | 1380 | NetPacket::getCommandList | NetPacket.cpp:4244 | BFME 2 adds an `S` tag and an `offset` local; retail BFME 1 passes `&i` |
| 0x0068BAC0 | 999 | LANAPI::handleRequestGameLeave | LANAPIhandlers.cpp:366 | donor fixed the OnGameList path; zero-register residue, see 20261210-0068bac0-donor-ongamelist.md |
| 0x008A15F0 | 718 | AptAnimationPoolData::tickIntervalTimers | AptAnimation.cpp:465 | 418 B |
| 0x00741360 | 545 | W3DView::moveCameraOrLocatorAlongSplinePath (ILT-confirmed) | W3DView.cpp:1911 | EXACT, banked; landing blocked by the stale pin `moveAlongWaypointPath` (20261210-00741360-spline-step-landing.md) |
| 0x0017E480 | 800 | AIHuntState::update | AIStates.cpp:2638 | ESI/EDI mirror |
| 0x001043B0 | 572 | DataChunkOutput::writeDict | DataChunk.cpp:534 | 13 B scheduling |

## What landed 0x0057EDB0, and where to look next

The 2026-10-29 bank had the donor's structure and 39 wrong bytes, all
scratch registers one rotation step off. `tools/rotation_sweep.py` found
the step at once (copy of a call argument upstream of the first mismatch);
the landed spelling is an inline accessor. Measured scores hide such banks:
that one measured 0.76. Two sweeps over every banked body (single toggles
for scores >= 0.6, pairs for seven small residues) are recorded in the wave
relay notes.

Linking: a pin that names an ILT address satisfies the byte gate but not
`link_check.py`; call the body's functions.csv name or the unit stops
linking.
