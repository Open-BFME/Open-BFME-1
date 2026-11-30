# The link lane in a cold worktree: what is actionable, and the two-names wall

Measured 2026-11-30 in a worker worktree with 189 built objects.

## `next` is not the actionable queue here; `near` is

`link_check.py next` serves census rows (`?grabMultiPlayerInfo@@YAXXZ` "wrong_selected",
`??_7?$DynamicVectorClass@PAVVertexMaterialClass@@@@6B@` "losers") whose user files
now report `LINKED PREVIEW UNKNOWN — selection census stale` for *every*
symbol they touch, and `--refresh` cannot be used: it refuses with "22,821 ledger
object(s) are stale or missing (limit 50); build them first or pass
--refresh-compile" (hours, under the host-wide lock). Re-judging a census row is
therefore out of reach for a single worker; the pass signal a worker *can* see is
an explicit `unresolved <name>` line, and none of these rows produces one.

`python3 tools/link_check.py near [--max K] [--all]` is the surface that speaks
the same language a worker can act on: "files every blocker of which a call
respell fixes" — 257 files / 41,816 bytes, of which **3 serve**, 148 escalate
("a real name would be lost or doubled: run tools/one_identity.py first") and 217
are skipped.

## The three serve cases

1. `game/GameEngine/Source/GameLogic/Object/WeaponSet_updateWeaponSet.cpp`
   (379 B, row `?updateWeaponSet@WeaponSet@@QAEXPBVObject@@@Z` 0x001EBBC0,
   claimed by another worker at the time of writing). Both blockers are
   method-level on one class name, so both are pure local respells:
   `BfmeWeaponStore::allocateNewWeapon` -> `WeaponStore::allocateNewWeapon`
   (public, body 0x001BDD90) and `BfmeWeaponStore::findWeaponTemplatePrivate` ->
   `WeaponStore::findWeaponTemplatePrivate` (protected `IBE`, so it needs a
   friend/bridge in the TU). The view class `BfmeWeaponStore` is local to the
   file and `class WeaponStore;` is already forward-declared there.
2. `game/GameEngine/Source/Common/Rva008B4630Ctor.cpp` (153 B, 0x008B4630).
3. `game/GameEngine/Source/Common/BfmeConv1993.cpp` (133 B, 0x008931A0).

## The wall in cases 2 and 3: retail names one object two ways

Case 2 is the clean statement of it. The base subobject is **constructed** by
retail 0x00899F00, rowed as `??0Rva00899F00Base@@QAE@IH@Z`, and **destroyed** by
the ctor's FuncInfo 0x00E47F28 state-0 cleanup through 0x00899380, rowed as
`??1Gen_uwm_00899380@@QAE@XZ` (94 B). Two different class names for one object,
so no single C++ class can emit both: whichever name the class carries, the other
member mangles wrong and lands as `unresolved`. Case 3 is the same shape
(`BfmeResultEVB` is inside `?bfmeMakeEVB@@YA?AUBfmeResultEVB@@PBD@Z`, the dtor is
`??1RefHandle008958D0@@QAE@XZ`).

Three repairs measured this session, none of which lands:

* `/alternatename` (`#pragma comment(linker, "/n:??1Rva00899F00Base@@UAE@XZ=
  ??1Gen_uwm_00899380@@QAE@XZ")`): the body stays byte-identical
  (`./build.sh` OK, 1/1 matched) but `link_check.py` still prints
  `unresolved  ??1Rva00899F00Base@@UAE@XZ`, *including after*
  `./build.sh game/GameEngine/Source/Common/GenUwm00899380Dtor.cpp` built the
  alias target. Whatever `/n:` does at link.exe time, it does not satisfy this
  gate, so it cannot be used to claim the bytes.
* Storage type plus placement construction (`class Gen_uwm_00899380` as the real
  base, `new (static_cast<void*>(this)) Rva00899F00Base(0x1a, 8)` in the body):
  regresses the body. Retail emits `push esi / push 8 / mov esi,ecx / push 0x1a
  / mov [esp+0xc],esi / call`; placement `new` emits a null test
  (`85 f6 74 09`) and reorders the `this` spill, so the constructor no longer
  matches at +0x2e.
* Doing nothing keeps the name unresolved.

What would actually close it: a ledger alias row for the destructor name
(the `export_rva` + `object-symbol=...;C++ alias` shape), which needs an image
location to hang the alias on — and retail has none here, it calls 0x00899380
directly — or a link-layer alias the gate reads. Both are fleet-level decisions,
not per-TU edits, so these two files are banked at the measurement rather than
half-landed.

## The serve list lags the ledger: check the file's own history first

Case 1 of the three serve cases is already fixed on master —
`672e80999b` "Bind WeaponSet::updateWeaponSet's calls to the ledger's WeaponStore
rows" landed exactly the respell `near` still lists (`class WeaponStore` with the
public `allocateNewWeapon`, the protected `findWeaponTemplatePrivate` and a
`BfmeWeaponStoreBridge` friend for the access digit, which is the right shape
because a `protected`->`public` macro would re-mangle the name `QBE` and leave
the row unmatched). So every one of the three serve rows is either already
landed or blocked by the two-names wall, and `near`'s ranking is a census
snapshot rather than a live work list: run
`git log --oneline -3 -- <file>` before claiming a row from it. That leaves the
link lane, for a single worker, with the 148 `one_identity.py` escalations as its
only real remaining surface.
