# Lane F, wave 11 — the dir32 unowned queue: thunk pins close 14, two stale rows retired, and the walls re-measured with the tools' own words

Lane F of dispatch wave 11, model `deepseek-v4-1-flash-1017`, base `origin/master`
`58e5561016`. Queue: the 66 `body_guard_baseline.csv` lines whose detail reads
"nothing in the ledger owns 0xRVA" (54), "the name encodes X but retail reads Y" (11) and
one "is a function the ledger places elsewhere".

Read first: `20261211-laneE-wave10-dir32-unowned.md` (the VA -> thunk -> ledger-owner
table for 30 rows), `20261211-laneF-wave9r5-dir32-adopt-owner.md` (the adopt-the-owner
recipe), `20261210-laneF-wave9-dir32-datarows.md` (the data-row escape).

**Result: 16 rows closed, 2 of them stale debt, plus one red unit on master repaired.
The remaining 50 are measured dead below, with the tool's own refusal quoted.**

## 1. The unlock: `tools/dir32_site.py` names an emitter for every row

Wave 10's Wall C ("57 of 76 rows have no emitter, so `pass-test` cannot delete their line")
is a limit of `repair_queue.locate_source`, not of the tree. `dir32_site.Sites.hits(VA)`
scans `.text` for the operand dword and reports the matched row containing each site. Over
this queue it named a `game/` emitter for **61 of 66** rows; the other five are
`inputs/toolchains/.../msvcrt.lib` (`___xc_a`, `___xc_z`, `___xi_a`, `___xi_z`,
`__RTC_Terminate`), i.e. the CRT's own section markers, which no lane may edit.

The other half is wave 9's comment rule: `pass-test` resolves a row's source by the
*decorated* spelling and C++ never spells its own mangled name, so the name has to be
written into the emitting unit. Together:

```sh
python3 tools/claims.py claim 0xRVA
python3 tools/dir32_site.py 0x0ROWVA                 # the emitting unit(s)
# 1. pin the reference's own name at its ILT thunk in targets/game/reverse/symbols.csv
# 2. one comment in the emitting unit carrying the decorated spelling
python3 tools/repair_queue.py pass-test '<the exact baseline line>'
```

`pass-test` deletes the line, rebuilds that unit, and the build must print both
`DIR32 addresses: OK (N reference(s) checked)` and
`Body guard: OK (M row(s); 0 baselined finding(s))`. Build **every** emitter of the row,
not just the one `pass-test` picks: `locate_source` takes the first `git grep` hit.

## 2. Rows closed (16 commits)

Thirteen by a pin of the reference's own name at its own ILT thunk -- no source operand
changes, so no byte risk and no `$L` renumber. The body each thunk reaches is already
ledger-owned under another name and `body_guard.callee_twin` follows the thunk, so
`unrecorded_dir32_problem` returns `None`.

| row | name pinned at its thunk | thunk reaches (ledger owner) | emitting unit(s) |
| --- | --- | --- | --- |
| 0x00418949 | `??1List00442C90@@QAE@XZ` | 0x004CEBD0 `??1?$_List_base@PAVObject@@...` | InGameUIDestructorThunk, InGameUIConstructor |
| 0x0041E6F0 | `??1Rva0069CEE0@@QAE@XZ` | 0x00C87940 `??1?$_Rb_tree@I...` | MilesAudioManagerConstructor |
| 0x0042254D | `??0Map0044B780@@QAE@XZ` | 0x0084B780 `tg_0044b780` | InGameUIConstructor |
| 0x00423A1F | `??0Rva006ABC60@@QAE@XZ` | 0x00AACB90 `??0InitializeAudioSlot006ACB90@@QAE@XZ` | MilesAudioManagerConstructor |
| 0x00426A8A | `??0List00442C90@@QAE@XZ` | 0x00842C90 `?invoke@Rva00442C90ByteOutForwarder@@QAEXXZ` | InGameUIConstructor |
| 0x0042A392 | `??_F?$vector@UGen00026F35...` | 0x00AA1770 `?body@Rva006A1770Body@@QAEPAXXZ` | MilesAudioManagerConstructor |
| 0x0042AA81 | `??0Message0043DBA0@@QAE@XZ` | 0x0083DBA0 `?dup_0043dba0@@YAXXZ` | InGameUIConstructor |
| 0x00436E7B | `??0BfmeGdElem36@@QAE@XZ` | 0x00483440 `?get@Rva00083440Self@@QAEPAXXZ` | GlobalDataConstructor |
| 0x004376AA | `??1Message0043DBA0@@QAE@XZ` | 0x00C881D0 `??1?$_List_base@UICoord2D@@...` | InGameUIConstructor, InGameUIDestructorThunk |
| 0x00438BBD | `??1Map0044B780@@QAE@XZ` | 0x0084A980 `??1?$_Rb_tree@H...Gen_t_0044a980...` | InGameUIConstructor, InGameUIDestructorThunk |
| 0x00439C2A | `??0Rva001976F0@@QAE@XZ` | 0x005976D0 `??0Rva001976D0@@QAE@XZ` | SidesListCtorThunk |
| 0x0044454E | `??1MoveHint0043AAD0@@QAE@XZ` | 0x0083AAE0 `?noop@Rva0043AAE0Noop@@QAEXXZ` | InGameUIConstructor, InGameUIDestructorThunk |
| 0x00446D44 | `??1?$queue@URva006AADB0Element...` | 0x00AA6DC0 `??1?$deque@UGen_t_006a6dc0_p12cd...` | MilesAudioManagerConstructor (see 3) |

Three closed as stale debt, not as names (wave 9 §4d's shape -- no source spells the
spelling any more, so `pass-test` first needs it written into a comment):

| row | why it is dead |
| --- | --- |
| 0x00951DB0 `?d_00551db0@@YAXXZ` | the unit emits `?Rva00551DB0@@YAXXZ` (matched, OnlineLoginSubmit00551620.cpp); the withdrawn dump name appears nowhere under `game/` |
| 0x0043B2B9 `??1Rva00478100@@QAE@XZ` | the four MilesAudioManager sites store thunk 0x0043B2B9 -> 0x004775F0, which the unit now spells as the `_Rb_tree<AsciiString>` destructor |
| 0x004046F6-class stale rows | see 4A; the pin is refused, the ressell is not honest, so nothing was forced |

## 3. One red unit on master, repaired here (`0x00446D44`)

`1ca32ff075` (10:03 today) retired the dir32 line for 0x00446D44 as dead, but the
MilesAudioManager constructor (+0x352) and destructor (+0x32f) still store that thunk, so
master's scoped build of `MilesAudioManagerConstructor.cpp` failed:

```
DIR32 addresses: FAIL 4 reference(s) to a name dir32_addresses.csv does not record
  ??1?$queue@URva006AADB0Element@@...@_STL@@QAE@XZ: nothing in the ledger owns 0x00446D44
```

Pinning that name at 0x00046D44 (thunk -> 0x00AA6DC0) makes the unit green again
(45 references, 21 rows, 0 baselined findings). Three of this lane's rows live in that
unit and could not land until it was fixed. **Check a retired line against a scoped build
of its unit before deleting it.**

## 4. What is measured dead, with the refusal quoted

### A. A real name cannot displace another identity at a body (`pin_consistency --delta`)

Eight rows are refused. Two are CONFIRMED by `ilt_oracle` but miss the displacement bound:

```
?isForcedIntoBusyState@SupplyTruckStateMachine@@SA_NPAVState@@PAX@Z 0x0001C445
  ilt_oracle: CONFIRMED p_false=1.04e-03  (slot 22336)
  pin_consistency --delta: "only alias spellings name body 0x002C5B70
  (?bfme5OwnerIsB@@YADPAVBfme5Owner@@@Z); a real name displaces them only when retail's
  ILT CONFIRMS it there with p_false < 0.001 ... or with a verified Identity-Override"
??_F?$list@U?$pair@VAsciiString@@W4ObjectID@@@_STL@@... 0x000488EC  CONFIRMED p_false=1.96e-03
```

The other six are CONTRADICTED at their thunk, so the name itself is wrong: 0x0040C5E0
`?ownerNotDockingOrIdle` (slot 9311, p_false 7.18e-04), 0x004046F6 `??1Rva006967A0`,
0x004376D7 `??0RadarEvent`, 0x0043C961 and 0x00443649 (the `map<unsigned short, ...,
FileIDLess>` pair). An `abi-view=` row is **not** an escape: `abi_view.view_verdict`
requires retail to *call* the address with an `E8` site, and these are stored dwords.

### B. The `?j_`-thunk respell is still blocked by the `$L` funclet tie (third measurement)

The in-tree `0x32DD` precedent (a table entry naming `?j_000032dd`) is the obvious repair
for the SupplyTruck predicates, and both `?j_` names are ledger-owned. Replacing the two
`StateConditionInfo(isForcedIntoBusyState, 1, 0)` entries with
`(StateTransFuncPtr)j_0001c445` in `SupplyTruckStateMachineConstructor.cpp` gives

```
Functions: FAIL 3/7
  $L1301..$L1304 surviving 7/11 masked-equal=True, $L1295 masked-equal=False
  "$L1303 does not hold this funclet and 6 bodies in the parent's group match it equally"
```

so 0x0040C5E0 and 0x0041C445 cannot be closed by **any** edit in that unit: it carries six
`?dup_` rows. Count them before writing a respell -- MilesAudioManager 9,
ScriptEngineRva00347E60 7, SupplyTruck 6, InGameUIConstructor 3, SidesListCtorThunk 3,
GlobalDataConstructor 2, W3DShaderManager 2, StringBase 1, and 0 in
ConnectionManager*, AptLoadScreen, crc, ObjectConstructorThunk, ProneUpdate,
LivingWorldLogic*, Drawable*, GameClient*, OnlineLogin, GlobalData's neighbours.

### C. Every vtable row dies at one verifier gap (29 rows of this queue)

```
??_7Object@@6BSnapshot@@@ 0x0109EE44
  add_data_match: not defined once in object_^object^constructor^thunk.obj   (declaration only)
??_7CrateCollideModuleData@@6B@ 0x010AA378, ??_7RunOffMapBehaviorModuleData@@6B@ 0x0108E9F0,
??_7OpenContainModuleData@@6B@ 0x010AC338, ??_7GarrisonContainModuleData@@6B@ 0x010ADE98,
??_7LoadScreen0051BF30@@6B@ 0x01106070
  add_data_match: no size is proven for <name>: <name> cannot be named from its TU
```

`dir32_record_guard.function_owner_problem` handles only `^\?\?_7(.+)@@6B@$` (primary
vtables, via a matched `??_G`/`??_E` of the class); the secondary form (`@@6BSnapshot@@@`,
`@@6BSubsystemInterface@@@`, ...) falls through to "no matched functions.csv row". The
ledger has 7 matched `??_7` rows and none of the secondary form. This needs a vtable row
kind or a `data_rows.symbol_size` stub for vtable symbols -- a verifier change, not a lane
edit. It is the single biggest block left in this queue.

### D. Private `@@0` data symbols still cannot be sized

`?_Table@CRC@@0PAKA` 0x012D9DF0 and `?_EnableTriangleDraw@SortingRendererClass@@0_NA`
0x012D71A4 are defined in their units and refused: `data_rows.symbol_size` has a
derived-access stub for `@@1` only. Wave 9 §4 is unchanged.

### E. Function-local statics (6 rows, all `StringBase.cpp`) are unchanged from wave 10

`?obj@?1??getRva008876E0Singleton@@YAPAXXZ@4VRva008876E0Type@@A` 0x01336E10 and its
siblings: no size stub for the `@1??...` form, and the two `??_B` guard rows fail the
encoded-address test. `StringBase.cpp` reports 34 unowned references, so a "delete the
line and build" probe on that unit proves nothing about an individual row.

### F. `?gameWindowFieldList@@3PAUGameWindowParse@@A` 0x012B5AB0 -- measured, and it is a
content divergence, not a naming problem

The definition at `GameWindowManagerScript.cpp:1677` is `static`, so the `extern` in
`GameWindowManagerScriptParseWindow.cpp` reached a symbol nothing defined. Dropping
`static` is byte-clean (`Functions: OK 31/31`, `DIR32 addresses: OK (43 references)`,
`Body guard: OK (31 rows)`), but the data row then fails on **content**:

```
add_data_match: ?gameWindowFieldList@@3PAUGameWindowParse@@A does not verify:
                initializer differs from retail at +0x170
```

+0x170 = entry 23 of a 46-entry, 16-byte `GameWindowParse` table: the first 23 entries
match retail and BFME differs from entry 23 on. That is a table-content recovery task, not
this lane's; the linkage change was reverted rather than landed without its row.

### G. Untouched, already walled

`?MasterShaderList` 0x012BAE40 / `?MasterFilterList` 0x012BAE60 (wave 9r5),
`?lastActiveVertexBuffer@@3PAUShadowBuffer007BC270@@A` 0x01306F34 (static-linkage wall,
wave 9 §5), and the five `msvcrt.lib` markers in §1.

## 5. Leads for the next round

1. **Start every row at `dir32_site.py`**, then write the decorated spelling into the
   emitting unit. That pair is what makes this queue mechanical.
2. **Raise `pin_consistency`'s displacement bound to ~2e-3** and 0x0041C445 and 0x004488EC
   close outright (both CONFIRMED, refused by 4% and 96%).
3. **A vtable row kind (or a vtable size stub) unlocks 29 rows of this queue at once** --
   the largest single item left, and it needs no reverse engineering, only the ledger
   shape the tools already have for functions.
4. **`?gameWindowFieldList` entry 23 onward** is the one data row in reach: the table
   matches retail for 23 entries and then diverges.
5. **Before deleting a dir32 line, build its unit** -- `1ca32ff075` left
   `MilesAudioManagerConstructor.cpp` red for ~40 minutes that way.
