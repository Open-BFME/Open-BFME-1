# squad5 lane note: reference sweeps + the pick-any COMDAT link repair

Model: deepseek-v4-1-flash. Worktree `squad-5`, branch `squad/5-donor`, based on
origin/master f67d9e1c16. Lane: reference-source sweeps and donor transfers,
coverage first. Everything below was measured in this worktree; the donor
submodule is pinned at `e2e99959950e6eebfe1ced5663aa05de320afc52` (the pointer
`dc28772696` committed for `inputs/reference/open-bfme-2`). The brief named
`aa505f34c898e6fb7c9a1f1632e75ce232f4829a`, which is NOT in the pinned shallow
clone and must not be fetched mid-run; treat the pointer in `.gitmodules`-tracked
state as authoritative until someone refreshes it deliberately.

## 1. Reference lanes are currently dry (do not repeat these scans)

### Zero Hour sweep (`tools/zh_sweep.py`)

The object cache was missing, so `compile` was run (`build/spike_zh`, 239 objects).
`match` then reported, census-independent:

    match: 5362 function(s) from 209 object(s)
      exact-multi                952 funcs    59,106 bytes
      exact-unique-claimed       979 funcs   175,387 bytes
      near                       672 funcs    95,984 bytes
      no-needle                  682 funcs    23,977 bytes
      no-placement              2077 funcs   585,855 bytes

`packets` then wrote **0** packets: "198 address(es) the ledger has claimed since
the match ran"; no candidate measured under the 85% compared-byte threshold at an
unclaimed address. So the ZH near lane has nothing to offer right now. Re-run
`match` + `packets` only after the ledger moves substantially or the cache is
rebuilt with changed inputs.

### BFME 2 donor compile/match

Two trials, both recorded under `build/bfme2_sweep/trials/`:

- `Code/Libraries/Source/WWVegas/WWLib/stlport_list_int_insert.cpp` compiles and
  matches, but places nothing usable: its `??F?$_List_iterator@H...` body is
  `object-exact-multi` at three addresses (0x289CE0, 0x47E240, 0x894A50), and every
  `?insert@?$list@...` copy is a `near` at 0.921 (35/38 bytes) at RVA 0x000CF211 —
  which is *inside* the matched row `?d_000cf200@@YAXXZ`
  (`game/GameEngine/Source/Common/UnsignedShortListInsert.cpp`, 55 B). Offset 0x11
  into another function is a false placement, not a lead. So BFME 1's
  `list<int>::insert` is not this donor body's shape.
- `Code/GameEngine/Source/GameLogic/Object/SpecialPower/ElvenWoodSpecialPower.cpp`
  does not compile: `fatal error C1506: unrecoverable block scoping error` at donor
  line 20, from the `reference/shims/bfme2_ascii/ascii_string.h` shim against BFME
  1's header set. Per AGENTS this is a path/setup failure, not evidence about the
  donor body; fixing it needs an explicit `--map` for the donor's ascii include
  prefix. Not attempted further this run.

Do not re-run `bfme2_sweep.py scan` with no limit: it exceeds a 5-minute budget in
this worktree. `scan --source <one donor file> --limit N` is fast; `ranked`/`near`
need `build/bfme2_sweep/binary.json`, which only a full scan writes.

## 2. The reusable repair: make every copy of an owned body a pick-any COMDAT

`link_check.py` ranks names whose definition the link keeps is not the ledger
owner's. The shape to look for, from the census index
(`build/link_census/link_index.pkl`, fetch with `link_check.py fetch-index`):

- `index["comdat"][name]` has 2+ copies whose reloc-masked digests are all equal,
- `index["strong"][name]` is the ledger owner (`selection["owners"][name]` holds
  object *names*, not indices), and
- the first copy in link order (lowest index) is NOT the owner.

Judged by `link_census.judge_selected`: a `wrong` result needs either a copy with
verdict `wrong` or "two or more definers, one exclusive, kept not the owner". When
the owner spells the body as an ordinary definition and every other unit spells it
`inline` from a TU-local class view, the strong-vs-pick-any mix is the whole
blocker, and only *one* copy is strong.

Repair that worked in four rows: spell the owner's body
`inline __declspec(noinline)` too, then add an **external-linkage keeper** — an
unreferenced inline body is emitted nowhere, and the row needs the body in that
object. Measured good:

- `?aiMoveToPosition@AICommandInterface@@...` (0x000D86C0, 219 B) — 2,067 B
  unlocked across six command TUs. Keeper: pointer call.
- `?Init@CComCriticalSection@ATL@@QAEJXZ` (0x007E5860, 122 B) — the keeper must sit
  *inside* `namespace ATL` or the type is not visible.
- `??0BuddyMessage@@QAE@ABV0@@Z` (0x004EA520, 120 B) — keeper uses
  `return new BuddyMessage(*that);`; a plain local is dead-code eliminated.
- `??1Video@@QAE@XZ` (0x000C3410, 89 B) — keeper calls `video->~Video();`.

Two rows of the same shape do **not** yield to it (measured):

- `??1CullLinkClass@@UAE@XZ` (#399): once the dtor is inline the compiler no longer
  synthesizes the `??_GCullLinkClass@@UAEPAXI@Z` stub this unit also rows, so both
  rows report "symbol not found in object".
- `??1?$CategoryModuleTemplate@$07@FXParticleSystem@@UAE@XZ` (#429): the dtor is
  called virtually from its consumers, so no keeper call site binds the body
  directly (`module->~T()` through a `volatile` pointer included) and the COMDAT is
  never emitted.

### The trap that shapes this repair: don't delete the consumers' copies

`?aiMoveToPosition` was first attacked from the other side (delete the six
consumer copies, keep the owner's strong definition). That breaks
`ScriptActions::doNamedMoveToWaypoint`, which keeps its size but reorders the
three-dword `Coord3D` copy at the call site:

    retail:   8b 48 0c | 8b 50 10 | 8b b7 04 02 00 00 | 85 f6 | 8b 40 14 |
              89 4c 24 08 | 89 54 24 0c | 89 44 24 10
    no body:  8b 48 0c | 8b b7 04 02 00 00 | 85 f6 | 89 4c 24 08 | 8b 50 10 |
              89 54 24 0c | 8b 40 14 | 89 44 24 10

i.e. the visible inline body is what makes MSVC 7.1 load all three words before
storing them. Variants measured and rejected for that row: `Coord3D destination =
*way->getLocation();`, a `const UnsignedInt *src` copy, per-field pointer casts,
`*(Coord3D *)destination = *location;` (changes the base offset), moving the fills
after the `if (!aiUpdate)` guard, and marking the AI.h declaration `inline`
without a body (no eager argument evaluation). Same conclusion independently
recorded in 6a925c199e for `Team::getEstimateTeamPosition_000EDCD0`. **Repair the
owner, never the consumer.**

## 3. Other queue rows read but not attempted

`?addBridge@W3DBridgeBuffer@@...` (#14) was repaired the other way round — the two
strong definitions carried the same digest, so the duplicate was dropped and the
row repointed to the surviving unit; see commit 1b66922763. Repointing it the
*other* way (keep the in-file body, delete the thunk unit) is refused by the
pre-commit hook as a descriptive-to-placeholder name regression
(`BridgeInfo`/`pad050` -> `BfmeC998`/`m_paddingA34`).

Rows whose "wrong" copy lives in a `game/gen_small/` dump (#2, #5, #6, #18, #32,
#36) cannot be repaired by removing the emitter — those files are generated. They
need either a dedicated provider unit that sorts ahead of the dump in link order
(the BFME 2 donor's `stlport_*_insert.cpp` files are exactly that pattern, but see
section 1: the donor bodies do not place in BFME 1) or the dump row itself to be
converted.

`?getTemplateName@BuildListInfo@@...` (#26) is the one remaining cheap-shaped row:
`AIPlayer.cpp` emits a 32-byte non-retail copy from ZH's `GameLogic/SidesList.h`
inline, the same way it used to emit a wrong `?getNext@BuildListInfo` before
`bfmeBuildListNext()` worked around it. The next step is the file's existing
declaration-hiding macro idiom (`#define getTemplateName() getTemplateName();
AsciiString zhInlineBuildListGetTemplateName()` before the SidesList.h include),
which needs care because the accessor is const and the header may declare it more
than once.
