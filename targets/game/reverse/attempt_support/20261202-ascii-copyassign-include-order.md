# The `??4AsciiString` copy-assignment family: what the include order can and cannot fix

Census bae96e9c26 (2026-11-29) charges 27 units with a `??4AsciiString@@QAEAAV0@ABV0@@Z`
copy that is not retail's. Retail's body is 19 bytes at RVA 0x0005C500
(`mov eax,[esp+4] / push esi / push eax / mov esi,ecx / call ?set@StringBase<char> /
mov eax,esi / pop esi / ret 4`), matched in
`game/Libraries/Source/WWVegas/WWLib/AsciiStringNative.cpp`.

## The cause is the AsciiString provider, not the copy-assignment

A unit that reaches Zero Hour's standalone
`inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/AsciiString.h`
compiles a class that does **not** derive from `StringBase<char>`. Its inline
members are emitted as COMDATs under BFME names retail cannot have, and the
census verdict for each is `wrong` or `unknown`:

    ??4AsciiString@@QAEAAV0@ABV0@@Z        61 B, InterlockedDecrement/freeBytes
    ?set@AsciiString@@QAEXABV1@@Z          (family owner: strings)
    ?set@AsciiString@@QAEXPBD@Z            (family owner: strings)
    ?clear@AsciiString@@QAEXXZ             (family owner: strings)
    ??0AsciiString@@QAE@PBD@Z              (family owner: strings)
    ?releaseBuffer@AsciiString@@IAEXXZ
    ??8@YA_NABVAsciiString@@0@Z, ??M@YA_NABVAsciiString@@0@Z

`inputs/reference/shims/asciistring_outofline/Common/AsciiString.h` is the
existing lever: it is Zero Hour's header with `operator=(const AsciiString &)`,
the C-string ctor and `releaseBuffer` left **declared only**, so the unit calls
the out-of-line retail bodies instead of emitting the inline expansions.

    // cl: ... /Iinputs/reference/shims/asciistring_outofline /Iinputs/reference/shims/sweep ...

That one `-I` insert fixed 13 units with no source change and no row movement
(commit 389488fd1d): CommandLine, INIMapCache, AudioEventRTS, MapUtil,
LadderDefs, AIStates, Locomotor, ObjectTypes, ObjectCreationList, ScoreScreen,
WOLQuickMatchMenu, ScriptConditions, W3DDisplay. In every one
`??4AsciiString@@QAEAAV0@ABV0@@Z` becomes an undefined reference and
`?set@AsciiString@@`, `?releaseBuffer@AsciiString@@` (and usually
`??0AsciiString@@PBD@@`) leave the object. Re-run the sweep with a script that
patches the `// cl:` line, runs `./build.sh <file>`, keeps what still matches and
`git checkout`s the rest; the recorded verdicts are in
`build/zh_route_results.tsv` (untracked).

## What is left, and why the same lever does not reach it (measured)

1. **Ten units keep Zero Hour's inline `releaseBuffer` inside their own matched
   rows.** They were reverted because one row moved:

   | unit | failing row | build.sh |
   | --- | --- | --- |
   | `Player.cpp` | `uw_00c30026` | FAIL 1/352 |
   | `BridgeBehavior.cpp` | `uw_00c0aa00` | FAIL 3/25 |
   | `GameState.cpp` | `uw_00bfdb70` | FAIL 1/24 |
   | `ReplayMenu.cpp` | `uw_00c3318d` | FAIL 1/12 |
   | `WOLLobbyMenu.cpp` | `uw_00c2cf08` | FAIL 2/21 |
   | `WOLLoginMenu.cpp` | `uw_00bf49a..` | FAIL 3/47 |
   | `W3DTreeBuffer.cpp` | `uw_00c38a32` | FAIL 1/7 |
   | `ScriptActions.cpp` | `uw_00c15fe6` | FAIL 1/170 |
   | `AIUpdate.cpp` | `?Rva00C102B0Cleanup@@YAXXZ` | FAIL 1/63 |
   | `GameAudio.cpp` | `?clear@?$vector@VAsciiString..` | FAIL 2/3030 |

   Every one is a by-value `AsciiString` destruction site (an unwind funclet, or
   an STL `clear`) whose retail bytes carry the reference-count work **in line**.
   `shims/asciistringsetoutofline` (releaseBuffer inline) and
   `shims/asciistring_thin` (releaseBuffer and `set` out of line) were both
   tried on `Player.cpp` and `BridgeBehavior.cpp`: same failing rows. There is
   no existing shim that unsets **only** copy-assignment.
   `ScriptActions.cpp` additionally uses `AsciiString::copyConstructStringBaseArg`,
   which only `shims/asciistring8outofline` still declares, and that variant
   leaves copy-assignment inline (it fails `uw_00c15fe6` too).

2. **`ModuleFactory.cpp` (239 rows) and `W3DModelDraw.cpp` (158 rows) take
   AsciiString from `shims/asciistring8`**, the 8-byte-header variant (their
   inlined `str()` emits `add eax,8`). `shims/asciistring8outofline` keeps
   copy-assignment inline, so the wrong COMDAT survives, and putting
   `shims/zhcanonascii` ahead of `asciistring8` (canonical 4-byte-header class)
   moves their rows: FAIL 3/239 and FAIL 2/158.

3. `game/gen_small/zhstl_000.cpp` and `zhstl_004.cpp` are the remaining two
   emitters of the 27 and are generated claims: never edited by hand.

## The next lever

Add a shim that unsets copy-assignment and nothing else — one 4-byte-header
variant for the ten units above, one 8-byte-header variant for the two
`asciistring8` units. Copy `inputs/reference/shims/asciistring_outofline` (or
`asciistring8outofline`) and delete only
`inline AsciiString& AsciiString::operator=(const AsciiString& stringSrc) {...}`,
leaving the declaration at the top of the class. Then:

    python3 tools/header_dependents.py --staged   # a NEW Common/AsciiString.h

Considering the cost first: `header_dependents.py` matches includes **by file
name**, so a new `Common/AsciiString.h` reaches every Zero Hour unit and the
pre-commit hook falls back to the full 40-60 minute gate. Budget it once, for
the 4-byte variant first (ten units), and never launch the gate twice.

The alternative lever, if a full gate is impossible, is per-unit: the failing
row needs a body that inlines the reference-count work while the copy-assignment
is out of line. That is a class-definition split C++ cannot express, so the
units stay blocked rather than half-fixed.

## Second lever, measured 2026-12-02: un-odr-use the copy-assignment

The ten units above cannot take any asciistring shim: every shim that unsets
`operator=(const AsciiString&)` also unsets the C-string constructor and/or
`releaseBuffer`, which moves the frame slot of a by-value `AsciiString`
temporary, so the unit's unwind funclets stop matching. Swept all three
candidate shims (`asciistring_thin`, `asciistringsetoutofline`,
`asciistring_copyctor_outofline`) over the ten: the same funclet rows fail with
every one of them, and with `asciistring_outofline` too. Retail's funclets are
`lea ecx,[ebp-X]` + `jmp 0x0040D828` (`??1BFMERetailAsciiString@@QAE@XZ`, itself
a 5-byte jmp to `releaseBuffer`); the shim build shifts X by 8-16 bytes
(ReplayMenu `uw_00c3318d` -0x2e0 -> -0x2ec, Player `uw_00c30026` swaps the temp
and eager-flag slots and merges two funclets).

Neither `?Rva00C102B0Cleanup@@YAXXZ` (AIUpdate) nor `?clear@?$vector@VAsciiString`
(GameAudio) responds to the shim either.

What does work: an inline member is emitted only because the unit odr-uses it.
Retail's copy-assignment body is `{ set(stringSrc); return *this; }`, so
`a = b;` can be spelled `a.set(b);` with identical call-site code, and then the
unit stops emitting the COMDAT at all - no shim, no frame change, every row
keeps matching. Sites are found by compiling once with
`/Iinputs/reference/shims/asciistring_outofline` and reading the relocations
that bind `??4AsciiString@@QAEAAV0@ABV0@@Z` (`build/findrefs.py`).

Landed by this lever: `ReplayMenu.cpp` (3 sites), `W3DTreeBuffer.cpp` (2),
`BridgeBehavior.cpp` (7) - in all three the symbol is absent from the object
and the scoped gate is unchanged.

Still blocked, because the odr-use sits in a header nobody here may edit, or in
an STL instantiation:

| unit | sites | where |
| --- | --- | --- |
| `Player.cpp` | 11 | `setTemplateName` in ZH `SidesList.h` is one of them |
| `GameState.cpp` | 19 | `??4SaveGameInfo`, `$L77896` and the saveGame views |
| `WOLLoginMenu.cpp` | 18 | header ctors `??0GameSpyGroupRoom`, `?addLogin` |
| `WOLLobbyMenu.cpp` | 4 | `??0PlayerInfo`, `?setLadderIP` (headers) |
| `ModuleFactory.cpp` | 4 | STL `__copy` over `vector<AsciiString>` |
| `W3DModelDraw.cpp` | 27 | STL `__copy` plus header inline assignments |
| `GameAudio.cpp` | 2 | STL `__copy` |
| `ScriptActions.cpp` | - | no shim compiles it (`copyConstructStringBaseArg`) |
| `AIUpdate.cpp` | 2 | rewrite is clean but moves `?Rva00C102B0Cleanup@@YAXXZ` |

## The same lever on the char* overload

`??4AsciiString@@QAEAAV0@PBD@Z` is judged `unknown`, not `wrong`, so it never
appeared in the 27, but it is the same defect: retail's body is 59 bytes at
0x00062040 (inline strlen, then a two-argument set) and the Zero Hour header's
inline member compiles to a 19-byte `call ?set@AsciiString@@QAEXPBD@Z` wrapper.
Every `x = <char*>`, `x = "literal"` and `x = 0` in a unit odr-uses it, so the
COMDAT is emitted even though all call sites inline.

Sites are found the same way, with a scratch header that deletes only that one
inline body (build/sshim/, untracked) and `build/probe_pbd.py`, which prints the
relocation count so each candidate rewrite can be checked in one compile.

Landed in eight units - ReplayMenu (1), CommandLine (1), INIMapCache (1),
LadderDefs (2), MapUtil (3), WOLLobbyMenu (2), GameState (3), Player (4) - each
object now has no `??4AsciiString@@QAEAAV0@PBD@Z` at all; scoped gate over the
eight: Functions OK 602/602.

Still open: WOLLoginMenu, 7 sites, of which `room.m_name = resp.groupRoomName.c_str()`
(in the `PEERRESPONSE_GROUPROOM` case of `WOLLoginMenuSystem`) and the three
`email = key.str() + 5` in `load` are identified; four relocations in
`WOLLoginMenuUpdate` / `WOLLoginMenuSystem` remain unpinned (`req.hostname` and
`req.nick` are STL strings, not AsciiStrings - the two I guessed wrong). Its
copy-assign family also holds, so the unit keeps the member either way.

Also ruled out by measurement: `?set@AsciiString@@QAEXABV1@@Z` cannot be dropped
the same way (every spelling of a copy is itself a call to it), and a shared new
`Common/AsciiString.h` shim is still off the table - `header_dependents.py`
matches includes by file name, so it selects every Zero Hour unit and the hook
falls back to the full gate.
