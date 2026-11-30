# `?releaseBuffer@BFMERetailAsciiString@@(AAE|QAE)XXZ` — the stand-in spelling, and the per-TU alias that retires it

Lane: squad6, AsciiString dtor/concat family, 2026-12-01. Symbol claim
`0xF2631219`. Status: the TU-local part is landed for the TUs that carry the
spelling; the class-wide sweep is banked with the plan below.

## What the name is

`symbols.csv` line 87399/87400:

    ?releaseBuffer@BFMERetailAsciiString@@AAEXXZ,0x00887940
    ?releaseBuffer@BFMERetailAsciiString@@QAEXXZ,0x00887940,Open-BFME7 retail REL32 target (ILT thunk) the body at 0x0051D4A0 calls; autopin

Both spellings pin to **0x00887940**, which `functions.csv` already matches as
`?releaseBuffer@?$StringBase@D@@AAEXXZ` (134 bytes, `game/Libraries/Source/string/StringBase.cpp`).
So `BFMERetailAsciiString` is *our* stand-in name for BFME's
`AsciiString : private StringBase<char>` — retail has one releaseBuffer body and
it is owned by the `StringBase<char>` spelling. `??1BFMERetailAsciiString@@QAE@XZ`
is likewise pinned at 0xD828 (see `link14-bfmesharedstring-dtor-20261101.md`).

A pinned alias does **not** satisfy a COMDAT reference: `tools/link_check.py`
still reports

    unresolved  ?releaseBuffer@BFMERetailAsciiString@@AAEXXZ

for a TU that calls it (measured on
`game/GameEngine/Source/GameLogic/ScriptEngine/ScriptActionParseAction.cpp`,
before this commit).

## The spelling has to stay in the source

The dtor/ctor call `((BFMERetailAsciiString *)this)->releaseBuffer();` is a
*relocation inside an already matched row*. Measured refusal (do not repeat):
deleting that call from six TUs and letting the base dtor run instead
(`Gen_006CBA30_UpdateTexture.cpp`, `WorldHeightMap.cpp`, `LANAPIRequestHasMap.cpp`,
`ScriptActionParseAction.cpp`, `ScriptEngine_appendMessage.cpp`,
`Rva0046A870CreateMainWindow.cpp`) fails the scoped gate on the owning row every
time -- FAIL 1/1, FAIL 1/126, ... The fix therefore has to supply the *symbol*,
not reword the call.

## The lever that works: one per-TU `alternatename`

    #pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@AAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")

placed directly under the `// cl:` line (both access spellings listed, an unused
`alternatename` is inert). It adds no code, so every matched row stays
byte-identical, and it is a per-TU source line, not a shared header or build
config edit.

Measured before/after on `ScriptActionParseAction.cpp`:

    before: unresolved  ?releaseBuffer@BFMERetailAsciiString@@AAEXXZ
    after : (line gone)          Functions: OK 1/1 matched

Three TUs already used `alternatename` with this name as a *target*
(`Common/RTS/ProductionPrerequisiteAddUnitPrereq.cpp`,
`Common/Thing/ThingTemplateResolveNames.cpp`,
`GameClient/GUI/Rva0046A870CreateMainWindow.cpp`); this commit makes the target
real. Nine TUs now carry the alias, all with `Functions: OK`:

    GameEngineDevice/Source/Win32Device/Common/Win32CDManager.cpp                 8/8
    GameEngineDevice/Source/W3DDevice/GameClient/Gen_006CBA30_UpdateTexture.cpp   1/1
    GameEngineDevice/Source/W3DDevice/GameClient/WorldHeightMap.cpp             126/126
    GameEngine/Source/GameNetwork/LANAPIRequestHasMap.cpp                        1/1
    GameEngine/Source/GameLogic/ScriptEngine/ScriptActionParseAction.cpp         1/1
    GameEngine/Source/GameLogic/ScriptEngine/ScriptEngine_appendMessage.cpp      5/5
    GameEngine/Source/GameClient/GUI/ControlBar/CommandButtonConstructor.cpp     1/1
    GameEngine/Source/GameClient/GUI/Rva0046A870CreateMainWindow.cpp             1/1
    GameEngine/Source/Common/RTS/ProductionPrerequisiteResolveNames.cpp          1/1

## Banked: the class-wide sweep (needs a quiet board)

Population measured by source grep, not by link_check (241 of the 246 TUs that
mention the name have no object in this worktree):

- 212 TUs declare a TU-local `class BFMERetailAsciiString`; 15 reference it
  through a cast, 9 of them through `releaseBuffer`.
- The lane brief's 116 (`AAE`) + 35 (`QAE`) unresolved units are therefore
  mostly TUs whose *derived* string class forwards to the stand-in, and the
  line only disappears when the name gets a definition.

Two schedules; neither is a single-TU edit, so neither was taken while seven
workers were mid-batch:

1. **Per-TU sweep (recommended, cheap).** Add the same two `alternatename`
   lines to each affected TU. Cost: one 8-12 s scoped gate per TU plus one
   `link_check` (≈80 s) to confirm the `unresolved` line vanished; ≈1.5-2 h for
   the whole population, no shared file, no full gate. It also needs the
   population enumerated from objects (build the 212 TUs once, ~40 min at
   BUILD_POOL=2, or read the next census index).
2. **One shared definition (expensive).** Define the member once — a shim TU
   under `inputs/reference/shims/` with `void BFMERetailAsciiString::releaseBuffer() { ... }`
   is wrong (it must be a `jmp`/alias, not a copy), so the sound version is an
   alias definition in the string library plus a `// cl:`-visible declaration;
   that touches shared build config and pays the **40-60 min full gate** on a
   busy host, and it changes the link for every worker's TU at once. Schedule
   it alone.

Either route must keep `?releaseBuffer@?$StringBase@D@@AAEXXZ` (0x00887940, the
matched 134-byte body) as the single owner; do not invent a second body.

## Done: route 1, the class-wide per-TU sweep (squad17, 2026-11-30)

Ten batches, one commit each, all pushed to `origin/master`:

    batch  1  12 units  0b30f46630
    batch  2  14 units  0b0c558e7b
    batch  3  14 units  7bf9387130
    batch  4  14 units  3b91572236
    batch  5  14 units  ea984bc3fa
    batch  6  14 units  a08cc1d6d1
    batch  7  14 units  602d19097b
    batch  8  15 units  42f7fd872f
    batch  9  15 units  42c4254d8a
    batch 10  17 units  8ad412b795   (143 units total)

Population accounting: the census above lists **151** units (116 `AAE` + 35
`QAE`), but 8 of them already carried the pragma from the nine-unit pilot, so
the sweep edited the remaining **143** (141 with the class spelled in-source,
2 already respelled to the canonical `AsciiString`). Those SHAs are as they sit
on `origin/master`; every batch was rebased before it landed, so a SHA from a
chat log may have moved (all ten still match
`git log --grep='Alias ?releaseBuffer@BFMERetailAsciiString'`).

Per batch: the two `#pragma comment(linker, "/alternatename:...")` lines under
the TU's `// cl:` line (top of file when it has none), one scoped `./build.sh`
over the whole batch (`Functions: OK`, byte-identical everywhere), then
`link_check.py` over the same files. In every batch the
`unresolved ?releaseBuffer@BFMERetailAsciiString@@(AAE|QAE)XXZ` line is
reported 0 times afterwards; batch 1 also has a real before-run on the same
files (12 -> 0). Nothing was reworded and no shared file changed.

Traps worth keeping:

- `Path.read_text()`/`write_text()` normalise line endings, and `InGameUI.cpp`
  has mixed CRLF/LF (3347 CRLF of 8893 lines). The first attempt tripped
  `eol_guard` ("6696 changed lines, only 2 once CR-at-EOL is ignored"). Insert
  on **bytes** (`read_bytes`, split/join on `b"\n"`) so a TU keeps its own
  terminators.
- A handful of these TUs print `stale ledger pin` notes for cleanup-funclet
  `$L` labels (`Upgrade.cpp`, `ControlBar.cpp`, `DownloadMenu.cpp`,
  `ScriptActions.cpp`, several `*ModuleDataDestructorThunk.cpp`). They are
  pre-existing: building the pristine file at the same HEAD prints the same
  renumbering notes, and `eh_state_pins.py --source` calls them
  `stale unique`, never `wrong`. No fix was needed here.
- Two of the 143 (`Common/GlobalDataConstructor.cpp`,
  `Common/RTS/TeamPrototypeDestructor.cpp`) had already been respelled to the
  canonical `AsciiString` by 9c852c8a99 / e13be4c682 after the census, so their
  alias is inert.

### What is left, and what it needs

Measured over all 143 post-sweep link_check runs (build/b{1..10}_after.txt):
none of the 143 links yet, and the blocker count per unit is now
0:2, 1:32, 2:40, 3:26, 4:14, 5:6, 6:7, 7:2, 8:2, 9:1, 10:2, 11:1, 12:1,
13:2, then long tails (21, 36, 56, 82, 127). **28 units have exactly one
blocker left and it is the same one**: `duplicate
??1BFMERetailAsciiString@@QAE@XZ` (the list is in that script's output; it
starts with BfmeVecElem_000FAFF0Destructor, Gen20VectorDestructor,
Gen_00471390Destructor, the eight Rva005C*Parse units and
UnclaimedMemberTailForwarders). One more repeatable fix would therefore
move 28 units from "unresolved" to linked, which is the largest single
follow-up this lane has produced.

Clearing this line does **not** link these units; it removes one of their 2-6
blockers. In the batch-1 sample (12 units, measured) the next blocker was
`duplicate ??1BFMERetailAsciiString@@QAE@XZ` in **12 of 12**, alongside
`?bfme*` stand-ins (`?bfmeStartCW@BfmeHostCW`, `?bfmeStopCW@ParticleSystemManager`,
`?bfmeFindCA@BfmeMapCA`, ...), `?handle@Gen*`, `?d_*`/`?dup_*` dumps and the
per-unit `unresolved ??1*Member` names. The dtor duplicate is the shared one:
`??1BFMERetailAsciiString@@QAE@XZ` is pinned at 0xD828 as an ILT thunk
(`link14-bfmesharedstring-dtor-20261101.md`), while every TU that writes
`~BFMERetailAsciiString() { releaseBuffer(); }` in-class emits a real body with
that name. Three of those 12 units had **only** the dtor duplicate left, so a
per-TU eviction of the emitted dtor would turn them LINKED -- that is a new
lever, not part of this sweep, and it must not invent a second body either.

## Follow-up, batch 2: evicting the `??1BFMERetailAsciiString` duplicate (squad17)

Commits `1679958d93` (14 units) and `5b7958756a` (12 units). Owner of
`??1BFMERetailAsciiString@@QAE@XZ` is
`GameEngine/Source/Common/CarvedBFMERetailAsciiStringDestructor.cpp` (ledger
0xD828, 5 B `jmp ??1AsciiString`); it is defined out of class, so it is a
strong symbol, and every TU with an in-class
`~BFMERetailAsciiString() { releaseBuffer(); }` emits a same-named COMDAT =>
`multiply defined`. **26 of the 28** units that were one blocker deep no
longer emit it; 24 of those now report only LINKED PREVIEW UNKNOWN.

### Rejected shapes (all measured, do not repeat)

| shape | result |
|---|---|
| declaration-only / `dllimport` dtor (the `link14` hope) | row fails: "retail calls 0x00887940 …; emitted 0x0000D828" — the call is inlined into already-matched rows and cannot be reworded |
| rename the stand-in class itself | the row's call then names an unpinned symbol; fixing that needs a 3rd pin on one address = over-claim |
| `inline` on the carve's definition | unused inline fn is not emitted, so its own row loses its body (1/1 FAIL) |

### The working shape

Leave the carve alone. The stand-in keeps `releaseBuffer()` and its data
member; the *same* inline body moves one level down into a derived helper
whose destructor name nothing else defines, and the members / function-locals
become that helper type:

```cpp
class BfmeRetStringFoo : public BFMERetailAsciiString { public:
    BfmeRetStringFoo(const char* s) : BFMERetailAsciiString(s) {}
    ~BfmeRetStringFoo() { releaseBuffer(); }   // call sites still inline to
};                                             // ?releaseBuffer (pinned 0x00887940)
```

Every row stays byte-identical (the dtor is never a matched row in these
TUs — it is emitted, then collected from another TU), and the TU emits no
`??1BFMERetailAsciiString`. Helper ctors must be computed from the base body:
a `const char*` forwarding ctor iff the base declares one, a default ctor iff
the base declares no ctor at all.

**Helper names must be unique per TU** (`BfmeRetString<TU-stem>`). With one
shared name, a *non-identical* inline ctor COMDAT collided and the census
reported `comdat ??0BfmeRetString@@QAE@PBD@Z (first: differs from the first
copy in link order (no retail address))`.

### Still refusing at scale

* `GameLogic/Object/Behavior/GateProxyBehaviorModuleDataDestructorThunk.cpp`
  and `GameClient/GlobalLanguageDestructor.cpp` — big array / EH-state
  sensitive dtors. Moving the body shifts EH state indices (target `1c`, ours
  `19`) and changes array-destruction loops. Reverted; do not retry the same
  shape there.
* `GameLogic/AI/AI_parseSideInfo.cpp` kept one *different* blocker at first:
  `comdat ??0BFMERetailAsciiString@@QAE@PBD@Z (retail: unproven and differs
  from the kept copy)`. Fixed in `c8a01977f8`: the helper subobject needs a
  base constructor, and delegating to the public inline const-char-star ctor
  odr-used it. A **protected empty base ctor** satisfies the subobject and the
  helper calls `StringBase<char>::StringBase(const char*)` directly through a
  friendship, so no `??0BFMERetailAsciiString` copy is emitted and the rows
  stay identical. 25 of the 28 units are now blocker-free.

### Next slice

The per-unit `unresolved ??1*Member` stand-ins, then `?bfme*` stand-ins
(`?bfmeStartCW`, `?bfmeStopCW`, `?bfmeFindCA`), `?handle@Gen*` and the
`?d_*`/`?dup_*` dumps. Three of the original 12 sampled units had nothing but
the string dtor left, so the newly-clean ones are worth a fresh link_check to
see which are now single-blocker.
