# Lane F, wave 10 round 3 — dir32: the residue needs ONE name per element type, and no tool can supply it

Lane F of dispatch wave 10 (round 3), model `deepseek-v4-1-flash-1017`, base
`origin/master` `5b8b3ed8e0`. Queue: the `dir32,` lines of
`targets/game/reverse/body_guard_baseline.csv` (134 at the start of this round).

Read first: `20261211-laneF-wave10-dir32-thunkmap-pins.md` (round 2: the thunk
pin that closed nine rows, the `dir32_site.py` locator, the walls),
`20261211-laneE-wave10-dir32-unowned.md` (the VA -> thunk -> owner table) and
`20261210-laneF-wave9-dir32-datarows.md` (the data-row escape).

**Result: 0 rows closed. Three new walls measured, one screening trap named, and
the pin route re-confirmed dead with 14 fresh oracle verdicts.** Everything below
is a tool's own words, not a hypothesis.

## 1. What I did to re-derive the working set (so it is not redone)

`repair_queue.locate_source` names an emitting file for 12 of the 134 rows.
`dir32_site.py` names one for nearly all of them, as round 2 said. I then
computed, for all 134 rows, every name that would satisfy
`build.unrecorded_dir32_problem` at that row's base — the candidates being the
matched `functions.csv` names whose body the base thunk reaches, plus whatever
`dir32_addresses.csv` and `data_rows.csv` already place at that base. 37 rows
have such a candidate (`build/laneF/sweep.json`). That set is the entire
mechanical horizon of this queue: **97 rows have no name that any source could
spell, and the 37 that do are blocked as below.**

## 2. Wall F (new, and it is the whole family): the ctor/dtor pair split

A DIR32 row whose symbol is `??0X` or `??1X` is emitted by a *member type
declaration* in the emitting unit, so "respelling the reference" means renaming
that local class to the ledger's owner name. That works for one special member
and breaks the other, because the array-construction and array-unwind EH
machinery of the same TU references **both** constructors and destructors of the
same element type, and the ledger's two names for that type are two *different*
classes. Measured three times, each with `./build.sh <unit>`:

```
GameLogicConstructor.cpp, 0x0042A8E2 ??1Rva00386070 -> ??1Rva00386080AsciiStringElement
  (class renamed, member array retyped)
  DIR32 addresses: FAIL 2 reference(s) ...
    ??0GameLogic@@QAE@XZ +0x29b: ??0Rva00386080AsciiStringElement@@QAE@XZ:
      nothing in the ledger owns 0x0042E02D
  HEAD emits the pairing name ??0Rva00386070 (matched row 0x00386070), and the
  0x1c element's destructor is ledgered as a DIFFERENT class. One member type
  cannot spell both; HEAD fails too, on an unrelated vtable finding (see §3).

SidesListCtorThunk.cpp, 0x00439C2A ??0Rva001976F0 -> ??0Rva001976D0
  (class renamed, the 0x1c record at +0x66c retyped)
  DIR32 addresses: FAIL 2 reference(s) ...
    ??0SidesList@@QAE@XZ +0x118: ??1Rva001976D0@@QAE@XZ: retail 0x00423939 is
      already recorded as ??1Rva001976F0@@QAE@XZ; reference that name, not a new one
    ?dup_00C07BBE@@YAXXZ +0x1: same
  The constructor row closes and the destructor row (0x00423939) opens in the
  same edit. HEAD's own finding for this row is the mirror image.

GlobalDataConstructor.cpp, 0x004128FA ??1BfmeGdElem36 -> ??1GdElemSlot
  pass-test (line deleted first) reports the SIX references:
    ??0GlobalData@@QAE@XZ +0x80/+0xa2/+0xc4, ?Rva00BF4F11Cleanup@@YAXXZ +0x1,
    ?Rva00BF4F2CCleanup@@YAXXZ +0x1, ?dup_00BF4F47@@YAXXZ +0x1
  and its paired ctor row 0x00436E7B (??0BfmeGdElem36) is the same TU, whose
  ledger owner is ?get@Rva00083440Self -- a method name that no constructor
  mangling can equal.
```

The repair this family actually needs is a **name-lane** action: give each 0x1c
element type ONE name, in `functions.csv`, for both special members. Until then
every one of these rows is closed by neither the pin, the data row, nor the
respell. Do not re-try the class rename in these units.

## 3. Wall G (new): the `??_7` block cannot take the data-row escape either

Wave 9's §2 escape ("a matched `data_rows.csv` row for the row's own decorated
name at that VA short-circuits the duplicate-claim AND the encoded-address
check") looked like the way through Wall B's 40+ `??_7…@@6B<base>@@@` rows, and
`build.unrecorded_dir32_problem` does contain `if data.get(sym) == base: return
None`. It is unreachable for a vtable:

```
$ python3 tools/add_data_match.py '??_7InGameUI@@6BSnapshot@@@' 0x010F5B24 \
    game/GameEngine/Source/GameClient/InGameUIConstructor.cpp --va --size 16 ...
add_data_match: no size is proven for ??_7InGameUI@@6BSnapshot@@@:
    ??_7InGameUI@@6BSnapshot@@@ cannot be named from its TU
```

Same refusal for `??_7Drawable@@6BSnapshot@@@`, `??_7LivingWorldLogic@@6BSnapshot@@@`,
`??_7ScriptEngine@@6BSnapshot@@@` (their ctor/dtor units from `dir32_site.py`),
and `??_7Object@@6BSnapshot@@@` in `ObjectConstructorThunk.cpp` answers
"is not defined once in …ObjectConstructorThunk.obj" — the definition lives in
another unit (no `??_7Object@@` row exists in `functions.csv` at all).
`data_rows.symbol_size` has no stub for a `??_7` name, and `--size` does not
override it, exactly as wave 9 measured for function-local statics.

## 4. Wall H (new, and it invalidates a screen): a TU's own build is not evidence

`./build.sh <unit>` reports `DIR32 addresses: OK` for a unit whose only findings
are baseline lines — `verify_dir32_addresses` suppresses them via
`unowned_dir32_baseline()`. `pass-test` deletes the row's line **first**, so the
very same unit can then report six findings:

```
$ ./build.sh game/GameEngine/Source/Common/GlobalDataConstructor.cpp
Functions: OK 10/10 matched ... | DIR32 addresses: OK (26 reference(s) checked)
$ python3 tools/repair_queue.py pass-test '<0x004128FA line>'
DIR32 addresses: FAIL 6 reference(s) ...   (all six are ??1BfmeGdElem36)
```

So the "find a clean unit, then respell in it" screen this round started with is
worthless: the unit is clean *because* the finding is in the queue. The only
judge is `pass-test`.

## 5. The pin route is dead for every remaining row, for two independent reasons

I re-ran `ilt_oracle.py check` for the 14 most plausible (emitted name, base)
pairs — including the record's OWN owner names — and every one is
CONTRADICTED:

```
??1?$vector@PAVUpdateModule…   0x392AC  CONTRADICTED p_false=6.52e-05
??1Rva00386070@@QAE@XZ         0x2A8E2  CONTRADICTED p_false=1.30e-04
??1Rva00386080AsciiStringElement@@QAE@XZ 0x2A8E2  CONTRADICTED p_false=1.30e-04
??0Rva001976F0@@QAE@XZ         0x39C2A  CONTRADICTED p_false=4.57e-04
??0Message0043DBA0@@QAE@XZ     0x2AA81  CONTRADICTED p_false=4.57e-04
??1Map0044B780@@QAE@XZ         0x38BBD  CONTRADICTED p_false=2.61e-04
   (+ the other eight; see re_attempts.log entries of this round)
```

And structurally: a `symbols.csv` pin can **never** close an "already recorded
as X; reference that name" row. That branch of
`build.unrecorded_dir32_problem` returns before `symbol_map` is consulted, so
the only writers that can move those rows are the source spellings and
`dir32_record.py` — and `record` refuses a line whose name is refused by the
predicate, while `retire` needs NEW ledger-owned at the VA (a `?j_` functions.csv
row, a matched non-generated row, a data row, or a proven vtable), which none of
these aliases has. Measured, not assumed: `dir32_fold_pick.py`'s criteria are
the same list and 0x01337A30 (29 aliases) fails them.

## 6. Two rows are stale rather than open

- `0x00951DB0 ?d_00551db0@@YAXXZ`: `pass-test` answers `no functions match:
  game/gen_asm/d_004844f0.asm` and restores the line. `rg g_pool…`-style
  searching finds no source spelling this name; the live spelling is
  `Rva00551DB0` (matched row 0x00551DB0), already referenced by
  `OnlineLoginRva00552C40.cpp:107`.
- `0x01337A30 ?g_pool01337A30@@3PAUStringPool008B3AA0@@A`: nothing under `game/`
  spells this bare identifier (`rg g_pool01337A30` is empty) while the tree
  spells `g_rva01337A30AllocPair` in six units and the record holds six other
  aliases at the VA. Nothing in this lane can delete either line.

## 7. Leads the next round should take instead

1. **Name lane, not dir32.** §2's pairing is broken at the ledger, not at the
   source: one `functions.csv` name per 0x1c element type unlocks
   `0x0042A8E2`, `0x00439C2A`, `0x004128FA`, `0x00436E7B`, `0x0041E6F0`,
   `0x00423A1F`, `0x00439C2A` and the InGameUI array family at once.
2. **The `??_7` block needs a verifier stub**, not a lane: a
   `data_rows.symbol_size` route for `??_7` (or a `??_7` row writer) is the
   prerequisite for 40+ rows; the escape in `unrecorded_dir32_problem` already
   exists and is unreachable.
3. **Screen with `pass-test`, never with `build.sh`** (§4).
4. `tools/dir32_site.py` answered for every row this round; it is the locator to
   start from, and `build/laneF/sweep.py`-shaped enumeration of the
   predicate-satisfying names is how the 37/134 horizon was counted.

## 8. Appendix: the pass-test verdict on the five rows that look unowned

`pass-test` is the only judge (§4). On the `nothing in the ledger owns` rows whose
name no file spells, it answers and restores the line — a stale row, which Wall C
of `20261211-laneE-wave10-dir32-unowned.md` says no sanctioned tool may delete:

```
0x012B5AB0  no source spells ?gameWindowFieldList@@3PAUGameWindowParse@@A; nothing left to verify
0x01337A30  no source spells ?g_pool01337A30@@3PAUStringPool008B3AA0@@A; nothing left to verify
0x01083CFC  no source spells ??_7Rva000CBA50@@6B@; nothing left to verify
0x012A5000  no source spells ___xc_a; nothing left to verify
```

`0x01095704 ??_7PartitionFilterRepulsor@@6B@` is the one live row of the five, and
it is live in the wrong way: `?findClosestRepulsor@AI@@QAEPAVObject@@PBV2@M@Z +0x5a`
stores it, i.e. the *stack filter object this unit constructs* must name
`??_7ParticleEmitterPrototypeClass@@6B@` to go green. That is a particle-emitter
prototype vtable, so the only mechanical repair is to rename a partition filter to
a particle-emitter class and take the gate green on a false identity. Refused
(AGENTS.md "Names and identity": a wrong name compiles to the same bytes and no
gate can see it). The row needs whoever owns `AI::findClosestRepulsor`'s filter
type to decide which of the two the retail dword really is.

## 9. Census of the 134 rows, so the next round starts from numbers

Counting, per row, every name reachable from `dir32_addresses.csv`,
`data_rows.csv` and the matched `functions.csv` rows that satisfies
`build.unrecorded_dir32_problem` at the row's base:

| rows | shape | closeable by |
| --- | --- | --- |
| 97 | no reachable name at all | nothing this lane can name; needs the ledger to own the body first |
| 15 | mixed / `?j_`-only or foreign-owner | a `?j_` name is a matched thunk row, and no member declaration mangles to one |
| 10 | a datum or vtable name is reachable | see §3 and the four DX8Wrapper access twins (header) |
| 6 | class ctor/dtor with a reachable rename | **§2's pair split**: the rename closes one and opens the other |
| 6 | STL instantiation (a `??_1?$…@_STL@` name) | no source can rename an STL instantiation to a placeholder |

The 10 `datum/vtable` rows are exactly the walls already on record:
`?TheNullChr`/`?g_pool` (no source spells them), `??_7Rva000CBA50` (a vtable
whose recorded owner is `?R2Data01083CFC@@3HA`, an int datum no vtable mangling
can equal), `?g_rva012F0770`/`?g00251530Va012F0898`/`?TheDX8MeshRenderer`
(two-owner contradictions for a maintainer), and the four DX8Wrapper access twins
(`@@0`/`@@2` vs the recorded `@@1`, a `dx8wrapper.h` contract -> full gate).

## 10. The one row this round fully characterised: 0x012B5AB0

`?gameWindowFieldList@@3PAUGameWindowParse@@A` is not stale and not
unspellable — the table is **live** at
`game/GameEngine/Source/GameClient/GUI/GameWindowManagerScript.cpp:1677` and the
row's own `pass-test` answer ("no source spells") is a `locate_source`
limitation (`GameWindowManagerScript.cpp` has 31 matched rows and spells the bare
identifier `gameWindowFieldList`, never the decorated name).

It is **one record short**. Diffing our initializer against retail
0x012B5AB0 record by record (8 B: `char *name; Bool (*parse)(...)`):

```
idx  ours                                        retail
 3   SYSTEMCALLBACK -> parseSystemCallback       SYSTEMCALLBACK -> 0x00886850
 4   INPUTCALLBACK  -> parseInputCallback        WINCLASS       -> 0x008867A0   <-- missing
 5   TOOLTIPCALLBACK -> parseTooltipCallback     INPUTCALLBACK  -> 0x00886900
 ...  everything else identical, ours shifted one slot
 46  NULL/NULL terminator                        TOOLTIP        -> 0x00885AB0
                                                 NULL/NULL terminator
```

so retail's extent is 48 records = 384 B, ours is 47 = 376 B, and
`add_data_match` refuses exactly there:
`initializer differs from retail at +0x170`, `sizeof(...) = 376`.

Two things have to happen before this row closes, in this order:

1. **A body at 0x008867A0.** `functions.csv` has no row anywhere in 0x008867xx
   and the tree has no `parseWinClass`/`WINCLASS` at all, so the array cannot
   reference the record's parser. That is a reconstruction target for the normal
   queue, not for this lane.
2. **Then the data row**, which is fully pinned already: extent 0x180 is bounded
   above by 0x012B5C30, where an unrelated parser table starts (LAYOUTINIT
   0x00416EF5, LAYOUTUPDATE 0x004466C3, LAYOUTSHUTDOWN 0x0042A987 — code targets
   outside the 0x0088xxxx GUI parser block), and below by 0x012B5AB0 itself.

Also measured: the definition must lose its `static`. A TU-local `gameWindowFieldList`
is **discarded** by the compiler (the object does not define the symbol), which is
why `add_data_match` first answered "is not defined once in …manager_script.obj";
with `static` removed the unit still builds `Functions: OK 31/31` and
`DIR32 addresses: OK (43 reference(s) checked)`. I reverted that because a
376-byte definition placed at 0x012B5AB0 would move the 0x012B5C30 table down 8 B
and break a data layout that is currently correct — the linkage change belongs in
the same commit as the missing record, not before it.

## 11. The 40-row `??_7` "already recorded as" family: both directions are refused

Forty of the 133 remaining rows read `already recorded as ??_7<Something>@@6B…`.
The record holds a placeholder and the source spells a descriptive class (or the
reverse), and neither sanctioned direction works:

- **Retire the placeholder for the descriptive name** (`dir32_record.py retire`,
  the clean direction because a placeholder may not displace a descriptive name):

  ```
  $ python3 tools/dir32_record.py retire '??_7Rva0018C2D0TailDtor@@6B@' \
        --for '??_7TurretStateMachine@@6B@'
  dir32_record: refused: ??_7Rva0018C2D0TailDtor@@6B@ (or Rva0018C2D0TailDtor)
      still appears in game/GameEngine/Source/Common/VptrTailJumpDestructors.cpp
  ```

  The placeholder is *spelled by the unit that rows its tail destructor*, so it is
  never retirable. This is the same shape in every one of the 40.
- **Stamp the store with the recorded name** (the technique commit `7a3a98a5f1`
  used for `??_7Rva00756C70@@6B@`: `__declspec(novtable)` plus an explicit
  `__identifier("<recorded>")` vptr store) is available but is a *name downgrade*
  for these rows, so it must not be applied blind.
- For `0x01095704` specifically it is worse than a downgrade: retail stores that
  one dword in **two** functions — `part_ldr.cpp`'s `??0ParticleEmitterPrototypeClass`
  (site 0x00549F9F, already passing under the record's name) and
  `AI::findClosestRepulsor`'s filter temporary (site 0x0054B0EA) — while the file's
  own evidence note says the table's `allow` slot reaches the matched body at
  0x001DDB10. One address, one recorded identity
  (`??_7ParticleEmitterPrototypeClass@@6B@`), two classes in our tree. That is a
  maintainer ruling about which of the two the retail table belongs to, not a
  respell.
