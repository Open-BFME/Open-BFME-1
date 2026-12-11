# Wave 10 lane B: the 14 suspect-extent lifts, measured for the first time

2026-12-11, model=deepseek-v4-1-flash-1017. Lane `build/dispatch100/wave10/laneB-lifts.md`,
queue `python3 tools/lift_lane.py` (74 servable, 14 suspect extent = 11,675 B).

Waves 8 and 9 worked the *servable* list and left the suspect group untouched:
`lift_lane.py --suspect` had never been triaged. This page is that triage.
Every row below was disassembled out of retail with capstone this round and its
neighbouring bytes checked; nothing here is copied from an earlier note.

## What the group actually is

The 14 rows are not one problem. Measured, they fall into three kinds:

| kind | rows | measured evidence |
| --- | --- | --- |
| **interior fragment** - the row starts mid-function | 3, maybe 4 | starts on the tail of a previous instruction stream: imported registers (`esi`/`edi`/`eax`) are used before anything sets them, or `[ebp-N]` slots are written with no frame |
| **extent too short** - the row ends inside code | 1 | the byte before the row's end is a `call`, not a `ret`/`jmp` |
| **name wrong, extent fine** | 9 | the start is a full SEH or `push ebp` prologue sitting on `cc` padding, and the last instruction is a `ret`; only the popped-argument count disagrees with the mangled name |

## Kind 1, interior fragments

| rva | size | first instruction of the row | measured neighbour bytes |
| --- | --- | --- | --- |
| `0x001109CF` `?loadGame@GameState@@` | 521 | `mov ecx,[0x12ed5bc]` | the bytes before it are a catch funclet's `ret` followed by four *uncovered* bytes `mov esi,[ebp-0x20] / mov edi,[ebp-0x1c]`; the row then writes the EH state `[ebp-4]` with no frame set up. |
| `0x0076E90A` `?tryToRecruit@Team@@` | 568 | `mov edx,[esi+8]` | starts immediately after a `call rel32` (`e8 df 2f 8d ff`), at a non-aligned address, and reads `esi`/`eax` before anything loads them. The row also straddles the interior int3 run the picker reports at +0x15C. |
| `0x00634EF2` `?joinBestGroupRoom@GameSpyInfo@@` | 433 | `test eax,eax` | starts inside a `jnz +5 / mov eax,[edi+0x60] / jmp +3 / mov eax,[edi+0x64]` select, so it begins in the middle of a basic block. |
| `0x0007AC33` `??1GameEngine@@` | 63 | `push 1 / call 0x8896a0` | starts on the byte after another function's `ret` and ends on a bare `ret` with more code after it; it is either a small function the ledger short-sizes or a suffix, and only its caller decides which. |

The first three cannot be landed as a body: the source would be the whole
function, not this row.

`0x001109CF` is the useful case, because the whole function is measurable:
`?d_001107b0` (`0x001107B0`, 463 B) is its body, three catch funclets follow
(`0x0011097F` 10 B, `0x00110992` 45 B, `0x001109BF` 10 B), and this row is the
resume tail — it ends on the function's real epilogue, `mov esp,ebp / pop ebp /
ret 0x3c` at `0x00110BD5`. The function is `0x001107B0..0x00110BD8` = 1064 B
split across five ledger rows, so landing it is carving work
(`docs/carving.md`, `tools/carve_unclaimed.py`), not a lift.

## Kind 2, extent too short

`0x0088BB60` `?CrashDone@Debug@@QAE_N_N@Z`, 1216 B: the start is a real SEH
prologue (`push ebp / mov ebp,esp / push -1 / push 0x11334c0 / push 0xdf6c50`),
but the extent ends in the middle of the body — the instruction before the end
is a `call`. There is no int3 run there, so no tool will prove the longer
extent; the body simply continues.

## Kind 3, name wrong and extent fine (9)

Each of these starts on a genuine prologue over `cc` padding and ends on a
`ret`; only the popped-argument count of the mangled name disagrees:

| rva | size | name pops | body pops | reading |
| --- | --- | --- | --- | --- |
| `0x0091C230` `?Compute_Caps@DX8Caps@@` | 2220 | 12 | 8 | `push ebx/ebp/esi/edi` over int3; also flagged: a jump table follows |
| `0x003EBA30` `?moveAllies@Pathfinder@@` | 1268 | 8 | 12 | full SEH prologue over int3; 3 stack args, not 2 |
| `0x004AEE00` `?updateSlotExitImage@ControlBar@@` | 1188 | 4 | 8 | full SEH prologue; 2 stack args |
| `0x00762F40` `?updateBonesForClientParticleSystems@W3DModelDraw@@` | 590 | 0 | 4 | full SEH prologue; 1 stack arg |
| `0x001C4310` `?getBattlePlansActiveSpecific@Player@@` | 575 | 4 | 0 | SEH prologue; and `this`/ecx is overwritten before use |
| `0x001CEFC0` `??1InactiveBody@@` | 1493 | 0 | 4 | a destructor that `ret 4` cannot be a destructor |
| `0x00205AC0` `??1ShareExperienceBehavior@@` | 630 | 0 | 4 | same |
| `0x002693E0` `??1DarknessSpecialPowerModuleData@@` | 426 | 0 | 8 | same, two arguments |
| `0x00662E80` `?queueLocalCommand@BFMEConnectionManager@@` | 484 | 4 | 8 | full SEH prologue; 2 stack args |

The three `??1X` rows are the cleanest evidence in the group: a destructor pops
nothing by definition, so a body that `ret 4`/`ret 8` contradicts its own name.
Fixing those is a name-lane decision (`name_lane.py` / `ilt_repair.py` own the
name), not an extent or a body.

## What this means for the pickers

`lift_lane.py --suspect` presents these 14 as "extent unproven" and therefore as
future work. Measured, they are:

- 3 interior fragments (plus `0x0007AC33`, which only its caller resolves) that
  need carving — and in `0x001109CF`'s case a five-row split reconciled first;
- 1 row whose extent is simply short;
- 9 rows whose extent is fine and whose **name** is the defect.

None of the three kinds is a `__emit` lift conversion, so serving this group to
a lift lane again will produce another blocked verdict rather than a body.
