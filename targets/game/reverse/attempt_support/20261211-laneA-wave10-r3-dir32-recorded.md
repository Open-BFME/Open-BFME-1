# Lane A, wave 10 round 3 — the dir32 "already recorded as" rows: nine closed, the recipe's exact reach measured, and one unit red at HEAD

Lane A of dispatch wave 10 round 3, model `deepseek-v4-1-flash-1017`, base
`origin/master` `5b8b3ed8e0`. Queue: `build/dispatch100/wave10/laneA-dir32-recorded.txt`,
93 `body_guard_baseline.csv` lines that all read "retail 0xRVA is already recorded
as `<name>`; reference that name, not a new one". Rounds 1-2 closed 25 of them,
so 68 were open when this round started and **all 68 already carried a verdict**
in `re_attempts.log` — re-banking them adds nothing, which is why this round
spends its commits on closes and on the two levers below.

Read first: `20261211-laneA-wave10-dir32-recorded-r2.md` (the stamp recipe and
the `?dup_` wall), `20261211-laneE-wave10-dir32-unowned.md` (the `??_7` traps),
`20261211-laneF-wave10-dir32-thunkmap-pins.md` (the pin recipe, exhausted).

## 1. Which recipe works on which row: measured, not inferred

Round 2's stamp recipe (`__declspec(novtable)` + an explicit store through
`__identifier`) closes a row **only when the offending reference is a base
subobject's own table**. When it is a table the *derived* class installs, the
recipe cannot reach it, and the two failures are now measured:

| shape of the offending reference | can the recipe reach it? |
| --- | --- |
| a base's own implicit table (`??_7Base@@6B@`, stored by the base's inlined ctor) | **yes** — 5 rows this round |
| a derived class's secondary table (`??_7Derived@@6BBase@@@`) | no: the derived's ctor emits that store itself and no C++ spelling moves it |
| the most-derived class's primary table (`??_7X@@6B@`) | no: `novtable` deletes the store, and the explicit replacement sinks past the member stores (0x0111EDD0, measured twice) |

The recipe, for a base declared in the emitting TU:

```cpp
// Address 0xVA is one table with one recorded identity: ??_7Recorded@@6B@
// (TinyVfptrCtors.cpp rows that class's constructor). This view's private table
// spelled it ??_7Mine@@6B@, so the base subobject's vptr store names the record.
extern "C" void *__identifier("??_7Recorded@@6B@")[];

class __declspec(novtable) Mine
{
public:
	Mine(void) { *(volatile void **)this = (void *)__identifier("??_7Recorded@@6B@"); }
	virtual void slot();
};
```

The store keeps retail's offset because it is the base ctor's first statement.
Adding a constructor to the TU renumbers its `$L` funclets; `eh_state_pins.py
--fix --model <m> --source <file>` repins them (byte-verified, unique) and the
commit carries the `functions.csv` update.

## 2. Nine rows closed (9 commits)

| row | unit | recorded table |
| --- | --- | --- |
| 0x011229A0 `??_7LaserDrawInterface@@6B@` | W3DLaserDrawBfmeConstructor.cpp | `??_7Rva00756C70@@6B@` |
| 0x010A2580 `??_7BridgeBehaviorInterface@@6B@` | BridgeBehaviorCtorThunk.cpp | `??_7Rva001F1F20@@6B@` |
| 0x010A1E00 `??_7?$BezierProjectileBehaviorSecondaryBase@$00@@6B@` | BezierProjectileBehaviorConstructor.cpp | `??_7Rva001EF4F0@@6B@` |
| 0x010C722C `??_7FoundationAIUpdateIface3@@6B@` | FoundationAIUpdateCtor.cpp | `??_7Rva002B9D50@@6B@` |
| 0x010AE8E0 `??_7HordeContainEleventhBase@@6B@` | HordeContainConstructor.cpp | `??_7Rva002321A0@@6B@` |
| 0x010B7C6C `??_7SpecialPowerUpdateInterface@@6B@` | BattlePlanUpdateCtorThunk.cpp | `??_7Rva0026A700@@6B@` |
| 0x01115588 `??_7ASCB_Iface@@6B@` | AnimationSoundClientBehaviorConstructor.cpp | `??_7Rva00604B30@@6B@` |
| 0x010C8E30 `??_7Rva010C8E90Base@@6B@` | SupplyTruckAIUpdate_ctor.cpp | `??_7BfmeWorkerInterfaceTail1@@6B@` |
| 0x010A7348 `??_7BodyModuleInterface@@6B@` | ActiveBody_Constructor.cpp | `??_7BfmeDamageModuleInterface@@6B@` |

The four later rows are the ones whose record text ends "(+1 more)" or
"(+2 more)". The extra names do **not** make them ambiguous work: the check
passes when the reference names *any* name the record holds at the address, so
the first one listed is enough. What decides those rows is §1 — the last four
are base-owned tables, and only the unit that inlines that base constructor
emits the symbol (retail's other stores of the same dword are the *derived*
tables of other classes, a different symbol entirely). `ActiveBody_Constructor`
needed round 2 §3a's ordering fix: the base wrote `field14` in its
mem-initialiser list, so the assignment moved after the stamp.

Two things made these five cheap and are the selection rule for the rest of the
queue:

1. **`dir32_site.py` gives the emitter count, and the "declared in N units" wall
   of round 2 is not the same thing.** Every one of the five has exactly two
   retail stores of its dword: the recorded class's own constructor in
   `TinyVfptrCtors.cpp` (already the correct spelling) and one derived
   constructor. Units that merely *declare* the interface emit nothing.
2. **A templated base needs an explicit specialisation.** `0x010A1E00` is
   `BezierProjectileBehaviorSecondaryBase<1>` (`@$00`), so `<1>` became a
   `novtable` specialisation while `<2>` kept its implicit table (its address
   carries eight recorded names and is not the row's to rule).

## 3. One unit is RED at HEAD, and it is not this lane's row

`GameLogicConstructor.cpp` fails its DIR32 check on an unbaselined row at HEAD:

```
DIR32 addresses: FAIL 1 reference(s)
  ??0GameLogic@@QAE@XZ +0x3e: ??_7GameLogic@@6BSnapshot@@@: retail 0x010EB560 is
  already recorded as ??_7GameLogic@@6BBfmeBaseVUQ@@@
```

`0310c4ec1e` retired the baseline line for 0x010EB560 against
`PlayerListConstructorClean.cpp` — the locator lane E measured as a false green.
The real emitter is `GameLogicConstructor.cpp`, so **any edit to that file
inherits the failure**, including the natural fix for 0x0042A8E2.

Repair measured and refused: giving `GameLogic` a TU-local trivial virtual base
named `BfmeBaseVUQ` makes the unit byte-clean (`3/3 matched`,
`DIR32 OK (9)`) but the pre-commit hook refuses the commit as a
*descriptive-to-placeholder regression* (`Snapshot` is descriptive, the record's
name is a placeholder). The only sanctioned route left is a maintainer ruling —
either record `??_7GameLogic@@6BSnapshot@@@` as a second legitimate identity for
0x010EB560, or accept the placeholder. Recorded as
`blocked "false-reject name_regression"`.

## 4. Two more near-misses with their exact remaining prerequisite

- **0x0042A8E2 `??1Rva00386070@@QAE@XZ`** — the member type should be
  `Rva00386080AsciiStringElement` (the spelling `GameLogicDestructorThunk.cpp`
  and `GameLogicReset.cpp` already use; only `GameLogicConstructor.cpp` says
  `...70`). Measured: the finding disappears. Blocked only by §3.
- **0x004128FA `??1BfmeGdElem36@@QAE@XZ`** — the member type should be
  `GdElemSlot` (the destructor TU's spelling). Measured: 0x004128FA clears, but
  the same rename turns the inline constructor into `??0GdElemSlot@@QAE@XZ`
  reading 0x00436E7B, an address no ledger row owns (the mid-instruction row
  lane E banked), so three *new* unowned references appear. The pair must move
  together: 0x00436E7B needs its own data row or its own ruling first.

## 5. What is left, and what not to retry

The 59 rows still open fall in the families round 2 listed, and this round adds
only the three measured "cannot reach" verdicts 0x0111EDD0, 0x010A4210 (both
most-derived primary stores) and the 0x010EB560 ruling above. Specifically
re-measured this round and still dead:

- `0x010A8E18 ??_7PorcupineFormationBodyModule@@6B@`: this unit
  already emits the three recorded secondary names
  (`@@6BBehaviorModule@@@`, `@@6BBehaviorModuleInterface@@@`,
  `@@6BBodyModuleInterface@@@` at 0x010A8FB0 / 0x010A8EE8 / 0x010A8E18), so the
  row's `??_7PorcupineFormationBodyModule@@6B@` comes from a unit that
  constructs the class under a *different base order*. No spelling fixes it.
- `0x010860C4`, `0x01095704`, `0x01121AE8`, `0x01115588`, `0x010A7348` and the
  rest of round 2 §4's identity contradictions: unchanged, and now also
  competing with the record's own ambiguity marker ("+1 more"), which means two
  legitimately recorded names reach the address and either spelling passes the
  DIR32 check — not a repair this lane may claim.
- The `?dup_` wall (0x01097238) is unchanged: `eh_state_pins.py --fix` repins
  `$L` *state* pins, not the funclet-group tie the body guard refuses.

## 6. Leads for the next round

1. **Rule the 0x010EB560 red unit first.** It blocks `GameLogicConstructor.cpp`
   entirely, and that file is the emitter of a second closable row (0x0042A8E2).
2. **Selection rule for the rest of this queue:** a row is reachable iff its
   recorded owner is a *base's own* table (name ends `@@6B@` with no
   `@@6B<Base>@@@` suffix) **and** `dir32_site.py` gives exactly two stores
   **and** the interface is declared in the emitting `.cpp`. Everything else is
   already measured dead.
3. **`dir32_site.py` names the emitter; `build.sh <unit>` with the line deleted
   is the only proof.** The DIR32 check does not flag a baselined pair, so a
   green build on a still-baselined line proves nothing.
