# Duplicate-definition repairs: what is safe, what cascades (squad12, epoch 2026-12)

Census (`build/dup_candidates.txt`, `build/dup_one_wrong.txt`, 1091 families) names
`files=N def=N dig=M ... {'retail':r,'wrong':w}` for every symbol several objects
define. `WRONG=<obj>` is the object whose definition is *not* the retail-chosen
body. Two repair shapes exist. Only one of them is cheap.

## Safe: rename an inline stand-in member (codegen-neutral)

A TU-local `class Foo` that spells a member *inline* emits a COMDAT under the real
mangled name with a body of its own; if that body differs from the retail body the
census lists the TU as WRONG. Renaming the member (and its in-TU call sites) to a
TU-unique spelling keeps every instruction identical -- the inline body is still
inlined -- and removes the duplicate name. Done for
`?getSlot@GameInfo@@QAEPAVGameSlot@@H@Z` (WRONG =
`GameInfoParseOptions.obj`): the bounded view is now
`GameInfo::bfmeGetSlotBounded`, the retail body stays GameInfo.cpp's (0x0061E8B0,
32 B, reached through ILT thunk 0x0001EC18), and the TU still verifies 4/4 bytes.

## Cascades: deleting an out-of-line duplicate definition

Deleting the non-retail out-of-line definition -- the obvious reading of "keep the
retail-proven copy, drop the wrong one" -- is *not* safe when the body is a
template- or STL-instantiation source. Measured this session on two INI pairs
(reverted, nothing landed):

* `?scanPercentToReal@INI@@SAMPBD@Z` -- `INI_stl.cpp` keeps a ZH `sscanf`+throw
  body; ini.cpp owns the retail one (0x00852740, 20 B, `scanReal * 0.01f`).
* `?parseScienceVector@INI@@SAXPAV1@PAX1PBX@Z` -- three definitions (ini.cpp,
  INI_stl.cpp, and the rowed owner INI_parseScienceVector.cpp, 0x000BCD80, 199 B).

Removing the two extra bodies made `INI_stl.cpp` lose 8 rows
(`?begin@?$vector@W4ScienceType@@...`, seven `?dup_*` funclets anchored on that
compile) and `ini.cpp` lose 2 (`??$__uninitialized_copy@PAW4ScienceType@@...`,
`??$__uninitialized_fill_n@...`): the STL template COMDATs and the unwind
funclets exist *because* that TU compiled that body with `/EHsc`. A correct repair
has to re-home those rows first (or prove them instantiated elsewhere), so it is
a per-family reconstruction, not a bulk sweep. Same risk applies to
`?setLocalPlayer@PlayerList@@`, `?cacheButtonImage@UpgradeTemplate@@`,
`?privateGuardPosition@AIUpdateInterface@@` -- all have an out-of-line duplicate
and rowed funclets in the files that own the wrong copy.

## Next agent

Order the families by `dig` (distinct bodies) ascending and prefer members that a
TU spells inline: rename those. Leave out-of-line duplicates until the funclet /
template rows they anchor have an owner in the retail TU.

## Batch 2: virtual stand-in overrides renamed per TU (12 duplicates, 7 TUs)

Shape: a mini-TU spells a *dummy* override of a retail class inline
(`virtual void init() {}`) so its own row (a ctor or a dtor) compiles. That dummy
body is a COMDAT copy of the real, rowed body elsewhere, so the census counts it
as a duplicate. Renaming the dummy is codegen-neutral -- the class layout and the
vtable slot *order* do not change, only the mangled name of a local body -- and it
retires the duplicate. This is the same shape as the landed AIGroupScatter
`normalize` repair, generalised to virtual overrides.

Landed (one commit): `AIConstructor.cpp` (`AI::init/reset/update`),
`AIDestructors.cpp` (same three), `ParticleSystemManagerCtor.cpp`,
`ParticleSystemManagerDestructor.cpp`, `GameStateUpdate.cpp`,
`RTS2DScene_Ctor_Thunk.cpp` (`SubsystemInterface::postProcessLoad`),
`ModuleFactoryConstructor.cpp` (`SubsystemInterface::postProcessLoad` +
`ModuleFactory::loadPostProcess`). Every renamed member got the `StandIn`
suffix, and where the file also spells the *pure* base declaration
(`virtual void init() = 0;`) that was renamed with it, so the class stays
concrete and the vtable is still emitted.

Measured with `tools/link_check.py`: AIConstructor 5 -> 2 duplicate lines,
AIDestructors 4 -> 1, ParticleSystemManagerCtor 2 -> 1,
ParticleSystemManagerDestructor 1 -> 0, ModuleFactoryConstructor 5 -> 3,
GameStateUpdate 2 -> 1, RTS2DScene_Ctor_Thunk 3 -> 2. All 7 TUs keep every row
(1/1, 3/3, 1/1, 3/3, 1/1, 1/1, 1/1).

Finding recipe (reusable, no compiler):
`python3 -` over `build/link_census/link_index.pkl` -> collect `duplicates`,
keep names matching `^\?(\w+)@(\w+)@@(UAE|QAE|QBE|SA)XXZ$` (no-arg members),
then grep `game/**.cpp` for `virtual <type> NAME() {` in a file that also
declares `class CLASS`. 93 no-arg member duplicate names, 6 of them still with
an inline stand-in after this batch's rename.

## Two measured walls found the same session (do not repeat)

1. `~BFMERetailAsciiString() {}` stand-ins (11 TUs) must stay **empty**.
   Declaring the dtor (`~BFMERetailAsciiString();`) makes the call resolve to the
   carved 5-byte ILT thunk at 0x0000D828, while retail emits *no* call at those
   sites: 7 of the 11 TUs then fail at their first dtor site
   (`retail inlines nothing; emitted 0x0000D828`). The other 4 are codegen
   neutral (the dtor is never ODR-used there) so the edit is a no-op -- the
   census `??1BFMERetailAsciiString@@QAE@XZ` duplicate count (153) comes from the
   114 TUs that spell `~BFMERetailAsciiString() { releaseBuffer(); }`, not from
   these 11.
2. Renaming those `releaseBuffer` stand-ins is blocked by the 0x00887940
   over-claim. Measured on `BuddyMessageDestructorThunk.cpp`: renaming the class
   leaves `unresolved call(s): ?releaseBuffer@BfmeRetailAsciiCharBuffer@@AAEXXZ`
   and the row fails, because the call site is patched through the aliased name.
   The 114-TU family needs the 0x00887940 multi-name pin retired to one canonical
   name first (`??1AsciiString@@QAE@XZ` / `?releaseBuffer@?$StringBase@D@@AAEXXZ`),
   then the stand-in classes can be renamed. 341 `symbols.csv` lines mention that
   RVA, so it is its own task.

## ModuleFactory's last 9 duplicates

The `friend_newModuleData` bodies cannot be wrapped declare-only (measured
earlier: 8 rowed `<cls>ModuleData` ctor/deleting-dtor rows live in
ModuleFactory.cpp *because* the friend body ODR-uses them). Repair order is:
re-home `??0<cls>ModuleData@@QAE@XZ` / `??_G<cls>ModuleData@@UAEPAXI@Z` to the TU
that must emit them (the `<cls>FriendNewModuleDataThunk.cpp` emits the ctor; the
`<cls>ModuleDataDestructorThunk.cpp` is MASM and would have to become a C++ TU
that also emits the deleting dtor), then wrap. Per class, not bulk.

## Batch 3: `inline` -> `static` and stand-in renames, measured (squad18, 2026-12-03)

Both safe shapes scale further than the earlier batches suggested, and both were
measured on real units this wave.

1. **`inline` -> `static` on a TU-local free function.** 81 TUs spell their own
   `inline bool operator==(const AsciiString &, const AsciiString &)` next to a
   private AsciiString view; the call sites inline it and cl.exe also emits a
   COMDAT under `??8@YA_NABVAsciiString@@0@Z`, which the census charges as a
   duplicate (100 objects, 11 bodies). `static` gives the byproduct internal
   linkage: no COMDAT, identical call-site code, every row still verified.
   Pass signal: `link_check.py <tu>` loses its `duplicate ??8@...` line
   (CameraMarkerListFind 1 -> 0; RvaHashFindAsciiString 1 -> 0 with 24/24 rows).
   Refused by: a TU-local `inline` *declaration* above the definition (C2375),
   and UpgradePairTreeWideInsertUnique.cpp, whose emitted
   `_Rb_tree::insert_unique` row reorders when the operator loses external
   linkage (reverted, byte mismatch).
2. **Rename the stand-in member, never delete it.** Deleting an in-class
   definition that the unit's rows use changes codegen (measured twice: BfmeAltAAV
   and LANDisplayGameList). Renaming it and its in-TU call sites does not:
   GameInfoParseOptions.cpp loses five GameSlot duplicates (7 -> 1 duplicate
   lines, 4/4 rows), GenerateGameSpyGameResultsPacket.cpp loses
   `getGameSpySlot` (4/4), LanGameOptionsMenu_StartPressed.cpp loses
   `getLANSlot` (1/1), and five `setSeed` ILT routes keep their
   `j_0001f4a6` binding under `setSeedViaILT` (9/9 rows across five TUs).
   `tools/name_regression.py` treats `bfme*` as a converter placeholder, so a
   new local name must be descriptive (`<member>Local`, `setSeedViaILT`).

Still open in this family: the 85-TU `??M@YA_NABVAsciiString@@0@Z` (operator!=)
and `?removeLastChar@UnicodeString@@QAEXXZ` families emit their copies from
`inputs/reference/shims/*/Common/AsciiString.h` and from local views whose body
calls `StringBase<T>::removeLastChar()`; both need either a shim edit (full
gate) or hand-edited declaration blocks, not a bulk substitution.

### batch 4 (squad18, tenth and eleventh commits) — measured additions

Shapes that worked (all "rename the stand-in, never delete it", per-TU scoped
build, `link_check.py` before/after):

- GameInfo_closeOpenSlots.cpp models `GameSlot` in class, so its inline
  `setState` / `isOccupied` / `isAI` were emitted under retail's mangled names.
  Renamed to `setStateLocal` / `isOccupiedLocal` / `isAILocal` (the `setState`
  body calls `isAI`, so both move together): duplicate lines 5 -> 2. The two
  that remain are `??0GameSlot@@QAE@XZ` and `??1BFMERetailAsciiString@@QAE@XZ`
  — constructors and destructors cannot be renamed by this shape.
- W3DViewUpdateBfme.cpp models `GameLogic::isGamePaused` as a forwarder into
  `BfmeGameLogicPause::isGamePaused`; renamed it and its three call sites to
  `isGamePausedLocal`, duplicate line 1 -> 0, row still byte-exact (2618 bytes).

Two measured walls, both reverted:

- `??M@YA_NABVAsciiString@@0@Z` (0x00015898, 5 bytes): only two of the 85
  charged TUs define it TU-locally — ArchiveFileGetFileList.cpp:221 and
  PopupJoinGame.cpp:121. `static` compiles on both (3/3 and 5/5 rows) but the
  duplicate survives in ArchiveFileGetFileList.cpp because the copy comes from
  the donor header inputs/reference/CnC_Generals_Zero_Hour/.../Common/AsciiString.h:613
  and from the asciistring* shims, and PopupJoinGame.cpp is an uncharged no-op
  (0 duplicate lines before and after). Retiring this family is a shim edit and
  therefore a full host gate.
- `?update@DozerActionMoveToActionPosState@@UAE?AW4StateReturnType@@XZ`
  (0x002B8100, 310 bytes): renaming the override in DozerAIUpdate.cpp makes the
  class abstract (C2259) because `State::update` is pure in a shared header the
  TU cannot respell. Batch 2's "rename the pure base declaration too" trick only
  works when the base is a TU-local class; it is not available here. Any
  virtual-override family whose base lives in `#include`d headers is closed to
  this shape.
- Also closed: ThingTemplate_parseArmorTemplateSet_Thunk.cpp cannot rename
  `?parseArmorTemplateSet@ThingTemplate@@...` — the file *is* the row
  (0x00146020) and the row is keyed on the retail mangled name.
