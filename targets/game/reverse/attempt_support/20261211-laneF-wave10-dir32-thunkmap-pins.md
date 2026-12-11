# Lane F, wave 10 round 2 — dir32: the thunk pin closes nine rows, and how to find the real emitter

Lane F of dispatch wave 10 (round 2), model `deepseek-v4-1-flash-1017`, base
`origin/master` `fdaaece86e`. Queue: the `dir32,` lines of
`targets/game/reverse/body_guard_baseline.csv` (151 at the start of this round,
134 after it).

Read first: `20261211-laneE-wave10-dir32-unowned.md` (the VA -> thunk -> owner
table for 30 rows), `20261211-laneF-wave9r5-dir32-adopt-owner.md` (the
adopt-the-owner recipe) and `20261211-laneA-wave10-dir32-recorded.md` (the
"already recorded as" half and its walls).

**Result: 9 rows closed and 1 dead line retired in 6 commits, 2 rows banked.**

## 1. The recipe that closed 8 of the 9: pin the name at the thunk, not the body

`verify_dir32_addresses` resolves a DIR32 through `symbol_map`, and
`body_guard.callee_twin` follows retail's ILT `jmp rel32` chain. So the row's
`base` (retail's operand) can be a thunk that reaches the body, and a
`symbols.csv` pin of the canonical mangling **at the thunk address** satisfies
the predicate with no source change and no `$L` renumber:

```
thunk_rva = base - 0x400000                 # base is column 2 of the baseline line
slot      = (thunk_rva - 0x1005) / 5        # 0x401005 + 5*slot
```

Pin the **thunk**, never the body: the ILT oracle tests a name against the slot's
window when the RVA is a slot address (`Oracle.slots_of` documents it), so the
thunk is both the honest claim ("retail encodes this address for this symbol")
and the narrower `p_false`:

| base | name | verdict at the thunk | p_false |
| --- | --- | --- | --- |
| 0x00423B41 | `??1RadiusDecalTemplate@@QAE@XZ` | CONFIRMED | 5.9e-4 |
| 0x0041AF00 | `??1?$map@VAsciiString@@H…@_STL@@QAE@XZ` | CONFIRMED | 2.6e-4 |
| 0x0042BC01 | `??0?$map@VAsciiString@@H…@_STL@@QAE@XZ` | CONFIRMED | 2.6e-4 |
| 0x0043ECF7 | `??0ConditionTemplate@@QAE@XZ` | CONFIRMED | 3.3e-4 |
| 0x0043EE50 | `??_F?$vector@W4ScienceType…@_STL@@QAEXXZ` | CONFIRMED | 5.9e-4 |
| 0x00448DD3 | `??1?$list@PAVDrawable@@…@_STL@@QAE@XZ` | CONFIRMED | 5.9e-4 |
| 0x00425C7A / 0x00431C87 / 0x0043D42E | SupplyTruck predicates | CONFIRMED | 2.6e-4 … 5.9e-4 |
| 0x0041C445 | `?isForcedIntoBusyState@SupplyTruckStateMachine…` | CONFIRMED | **1.04e-3 — refused** |
| 0x004488EC | `??_F?$list@U?$pair@VAsciiString@@W4ObjectID…` | CONFIRMED | **1.96e-3 — refused** |
| 0x0040C5E0 | `?ownerNotDockingOrIdle@SupplyTruckStateMachine…` | **CONTRADICTED** | — |

Rules that decide whether the pin lands (`pin_consistency.py --delta HEAD`, run
with the pin staged):

- `_judge_pin` refuses an ILT-**CONTRADICTED** real name outright. That is not a
  formality: it says the table entry's name is wrong, not that the pin is wrong.
- `displaced` lets a real name displace **alias** spellings (`?bfme*`, `Rva*`,
  `Gen_*`, `tg_*`) only when `p_false < 1e-3`. Bodies held by `dup_`/`tg_` rows
  carry no identity, so they never block at all.
- Alias *pins* never block — they warn and are written to
  `build/linkfleet/ds/pin_alias_cleanup.tsv` for the drain.
- `route=` is **not** usable here. Admissibility is machine-checked and needs an
  `FF 25` import thunk or an `E9` stub whose target body carries a *matched row
  named this very symbol*; our targets carry `?bfme*` rows instead. A thunk pin
  without `route=` is what passes, and the row in `symbols.csv` should say which
  slot and which body in its note.
- `Identity-Override:` needs a `caller=` REL32 site. A function-pointer table is a
  DIR32 store, so the override is unavailable by construction for this whole
  family.

## 2. The missing half: find the emitter by its DIR32 site, not by its name

`repair_queue.locate_source` cannot name most of these units: C++ never spells
`??1?$map@…`, and `locate_by_identifier` refuses when several matched units
declare the class (that is why `SupplyTruckStateMachine` resolved to nothing —
four units declare it). The reliable locator is the retail image itself: the
row's `base` is a dword retail's code holds, so scan `.text` for it and take the
matched `functions.csv` row that contains the hit. That is how the emitters were
found:

| name | site | emitting unit |
| --- | --- | --- |
| `??1RadiusDecalTemplate` 0x00423B41 | 0x0084B972 | `GameClient/InGameUIConstructor.cpp` |
| `??0/??1?$map@VAsciiString@@H…` 0x0042BC01/0x0041AF00 | 0x00748079/0x0074807E | `ScriptEngine/ScriptEngineRva00347E60.cpp` |
| `??0ConditionTemplate` 0x0043ECF7 | 0x00747ECE | `ScriptEngine/ScriptEngineRva00347E60.cpp` |
| `??_F?$vector@W4ScienceType…` 0x0043EE50 | 0x00748202 | `ScriptEngine/ScriptEngineRva00347E60.cpp` |
| `??1?$list@PAVDrawable@@…` 0x00448DD3 | 0x0083164D | `GameClient/GameClientDestructor00431380.cpp` |

The scan (recreate under `build/`, untracked):

```python
import sys, struct, bisect; sys.path.insert(0, 'tools')
import build
data = build.EXE.read_bytes(); secs = build.pe_sections(data)
text = next(s for s in secs if s["name"] == ".text")
low, size, raw = text["rva"], text["size"], text["raw_pointer"]
blob = data[raw:raw + size]
rows = sorted((int(r["target_rva"], 16), int(r["target_rva"], 16) + int(r["target_size"]),
               r["name"], r["source"]) for r in build.load_all_function_rows()
              if r["status"] == "matched")
starts = [r[0] for r in rows]
def owner(rva):                      # the matched row containing RVA, if any
    i = bisect.bisect_right(starts, rva) - 1
    for j in range(max(0, i - 3), min(len(rows), i + 4)):
        s, e, n, src = rows[j]
        if s <= rva < e:
            return n, src
for va in sys.argv[1:]:
    pos = blob.find(struct.pack("<I", int(va, 16)))
    while pos != -1:
        print(f"{va}: site {0x400000 + low + pos:#010x} {owner(low + pos)}")
        pos = blob.find(struct.pack("<I", int(va, 16)), pos + 1)
```

**Then pass-test still needs a file.** `pass-test` resolves the row's source by
the decorated spelling, so the commit adds that spelling to a comment in the
emitting unit (the `??0ActionTemplate@@QAE@XZ` precedent in
`ScriptEngineRva00347E60.cpp` does exactly this). A comment renumbers that unit's
`$L` funclets; the build reports them as "renumbered by an edit to this TU; the
body is $L<n> in the object built now (stale ledger pin, not a byte mismatch)" and
still passes 17/17, but `eh_state_pins.py --fix` is the writer that clears it.

## 3. What closed, and what each close cost

| rows | commit subject | how |
| --- | --- | --- |
| 0x00425C7A, 0x00431C87, 0x0043D42E | Pin three SupplyTruckStateMachine predicates at their ILT thunks | 3 pins + decorated names in the unit's comment |
| 0x0041AF00, 0x0042BC01, 0x0043ECF7, 0x0043EE50 | Pin the ScriptEngine constructor's four EH element ctors/dtors at their thunks | 4 pins, found with the site scan |
| 0x00446D44 | Retire the dead dir32 line for the Rva006AADB0Element queue destructor | `pass-test` green with `0 reference(s) checked`: the unit now instantiates `_STL::queue<PeerResponse,…>` |
| 0x00423B41 | Pin RadiusDecalTemplate's destructor at the thunk InGameUI's ctor stores | 1 pin |
| 0x00448DD3 | Pin the Drawable list destructor at the thunk GameClient's destructor stores | 1 pin |

`symbols.csv` in this checkout is **LF**-terminated (test `b"\r\n" in
data[-4096:]` before appending; `docs/matching.md` still says CRLF). Appending a
pin twice after an aborted experiment trips `check_csv` with "exact duplicate
row"; drop the second copy, never `dedup_csv`.

## 4. Walls measured this round (do not re-trial)

- **p_false over the bound, 2 rows.** 0x0041C445 (1.04e-3) and 0x004488EC
  (1.96e-3) CONFIRM but cannot displace their alias rows. Nothing narrower
  exists: the window is bounded by distant anchors. Banked.
- **The name is wrong, 9 rows.** `ilt_oracle` CONTRADICTS every invented class
  in `InGameUIConstructor.cpp`'s array family at the body its thunk reaches:
  `??0/??1Map0044B780` (0x0042254D/0x00438BBD), `??0/??1List00442C90`
  (0x00426A8A/0x00418949), `??0/??1Message0043DBA0` (0x0042AA81/0x004376AA),
  `??1MoveHint0043AAD0` (0x0044454E), `??0BfmeGdElem36` (0x00436E7B) and
  `??0RadarEvent` (0x004376D7). Those names are placeholders that happen to be
  class-shaped; a pin of one is a pin of a false identity. They close when the
  naming lane gives the class its real name, not before. `0x00436E7B` has a
  second, independent problem lane A measured: its base is the last byte of
  retail's `jmp rel32` at 0x00436E77.
- **Phase 3's grid rows are not rowable as grid rows.** `tg_0044b780`
  (0x0042254D) and `tg_00668000` (0x00443649) name bodies whose real container
  instantiation is neither our `map<AsciiString,int>` (0x00744050) nor our
  `map<unsigned short,…>` (0x00A68000 region); retyping the member to a
  container we already instantiate gives `callee_twin` a different body, so the
  row stays red. `tg_00344050` and `tg_000fd1d0` are closed — by the pins above,
  not by the member.
- **The remaining 24 located rows all fail their own check** (`pass-test` sweep,
  `build/laneF/ptscan2.json`): the `??_7` families, the twelve DX8Wrapper access
  twins, the `0x0134B0E8` two-owner contradiction, `0x012F0898`'s pointer-to-
  member view and the stale `0x012D5298` triplet. Every one is lane A's or lane
  E's recorded wall; nothing there moved this round.
- **"No emitter" was never true — run `python3 tools/dir32_site.py
  --from-baseline`.** All 134 remaining rows have a `.text` site holding their
  base as a dword; what failed is `repair_queue.locate_source`'s ability to *name*
  the unit (an STL operand, a class four units declare, or a unit that spells only
  the type). Both earlier notes count those as emitterless: lane A's 54 "needs the
  C++ unit" rows and lane E's 57. They are not unwritable work; they are rows
  whose emitter this round could now name. What they still need is a name (see
  wall 2) or an accepted respell, not a new unit.
- **Do not trust these locators**: `PlayerListConstructorClean.cpp` for the seven
  `??_7…@@6BSnapshot@@@` rows (spells the names literally, emits none of them —
  a false green) and `game/gen_asm/d_004844f0.asm` for `?d_00551db0` ("no
  functions match").

## 5. Leads for the next round

1. **The pin recipe is exhausted for this queue** — every remaining unowned row
   is either ILT-contradicted (the name is wrong) or over the p_false bound. The
   next move is not another pin: it is a name. `?ownerNotDockingOrIdle` at body
   0x006C5CA0 (67 B) and the InGameUI array family are the nine rows that a
   *correct* name would immediately open.
2. **A `whosit`-style locator belongs in `tools/`.** It answered in one second
   what `repair_queue.locate_source` cannot answer at all, and 47 of 151 rows
   became addressable with it. Adding it needs the tools-script checks and a
   `Verifier-Change:` trailer; the snippet above is a working starting point.
3. **The `??_7` block is a prerequisite chain, not a spelling problem**: each row
   needs a matched `??_7X@@6BY@@@` `functions.csv` row at that RVA, and the row's
   retail table must reach a matched, non-generated `??_G`/`??_E` of the same
   class. That is 40+ of the 134.
4. Re-run the predicate before quoting any of this; three lanes delete lines from
   the same baseline, and the `union` merge driver can re-add one on a rebase
   (`git show origin/master:targets/game/reverse/body_guard_baseline.csv | grep
   -c 0xRVA` after every push).
