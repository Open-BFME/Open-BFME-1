# `??0Path@@QAE@XZ` is a five-byte ILT, and BFME 1's Path is 0x24 bytes

link_queue rank 9 (`wrong_selected`, 1,653 B across 4 files: PathfinderBuildGroundPath,
PathfinderSetDebugPath, AIUpdateBuildPath00271010, PathfindBuildActualPathE10f0).

## What the census says

`link_check.py` on those four files names one selected blocker,
`??0Path@@QAE@XZ`: "the definition the link keeps is not retail's". Compiling the
definer (`AIPathfind.cpp`) in the worktree turns the name from census-stale into
that hard verdict, so the wrong emitter is `AIPathfind.cpp`'s `Path::Path()`.

## What retail says

1. The pin is at 0x000335B4: `e9 d7 a1 3c 00` — a 5-byte incremental-link thunk
   whose target is 0x003FD790. `pin_consistency.py --symbol
   '??0Path@@QAE@XZ'` reports it `consistent` and routes to the matched 34-byte
   row `??0Rva003FD790@@QAE@XZ` (R3ScalarFieldConstructors3.cpp,
   `shape=scalar-field-ctor`).
2. The retail body at 0x003FD790 zeroes exactly 9 fields of a 0x24-byte object
   and installs no vptr:
   `[0]=[4]=[8]=0, byte[0xc]=byte[0xd]=0, [0x10]=[0x14]=[0x18]=[0x1c]=[0x20]=0`.
3. Its single caller confirms the size: `Pathfinder::buildActualPath`
   (0x003E10F0, matched) does `push 0x24 / call ??2@YAPAXI@Z`, then calls the
   ILT at 0x000335B4 as the constructor.

## Why our emitter cannot be fixed from here

Our `Path` comes from the zero-hour-derived view in
`inputs/reference/shims/sweep/GameLogic/AIPathfind.h`. The compiled
`AIPathfind.cpp` constructor is ~60 bytes and writes `[0x14]=0x14`
(m_cpopCountdown = MAX_CPOP), the Coord3D at 0x18, the cpop-out block at
0x24..0x34 and `LAYER_GROUND=1` at 0x34 — the m_cpop* cache that BFME 1's 0x24
Path does not have. `sizeof(Path)` therefore disagrees with retail's allocation,
and the constructor cannot be made byte-equal without changing the class
declaration.

That declaration lives in a shim header, and the wave brief forbids header edits
(the full gate, 40-60 min, serializes the host). The other available lever, a
TU-local rename of the class so the wrong copy stops carrying the retail name
(the `#define getAI getAI_ZHLayout` idiom already used in this file), cannot be
applied: renaming `Path` would move every other `Path` member mangling this unit
needs (`getFirstNode`, `optimizeGroundPath`, `prependNode`, ... `AIPathfind.cpp`
emits 39 matched rows).

So the row is banked, not repaired. Nothing was left in the tree.

## Shape of the fix

1. Establish BFME 1's `Path` layout from retail alone: 0x24 bytes, no vptr,
   `m_path`/`m_pathTail` at 0/4, byte fields at 8/0xc/0xd, five dwords at
   0x10..0x20. `tools/class_contract.py` is the sanctioned route; wrap the
   zero-hour header behind a BFME 1 view rather than editing the shim in place.
2. Rebuild `Path::Path()` against that layout until it reproduces the 34 bytes.
3. Repoint the row: `add_match.py '??0Path@@QAE@XZ' 0x003FD790 34 <source>
   --replace-rva 0x003FD790 --correct-identity '??0Rva003FD790@@QAE@XZ'
   --identity-evidence <note>` — the ILT pin at 0x000335B4 then resolves to a
   real body instead of a stand-in.
4. Then re-run `link_check.py` on the four files; the 1,653 bytes are in their
   hands, not the constructor's.

Note: the `Path` view also decides `?optimize@Path@@`, `?prependNode@Path@@`
and `?setDebugPath@Pathfinder@@` blockers on the same four files, so the layout
work is the shared fix for the whole family.
