# Lane D, wave 9 — dir32 identity gate debt: mechanism, verdicts, leads

Lane D of dispatch wave 9, 2026-12-10 19:30-21:40 UTC, base `origin/master`
1cc03e375b, model `deepseek-v4-1-flash-1017`. Queue: the 250 `dir32,` lines of
`targets/game/reverse/body_guard_baseline.csv`.

Read this before rescanning that queue. It records what the dir32 rule actually
asks, the naming rule that decides most rows, the recipe that works when
`repair_queue.py pass-test` cannot locate the emitter, and every row this wave
left standing with the reason it stands.

## 1. What a dir32 row asks for

`tools/build.py verify_dir32_addresses` walks the DIR32 relocations of the rows
being verified and calls `unrecorded_dir32_problem(sym, base, identities,
symbol_map)`. A reference passes on exactly one of:

1. a matched `data_rows.csv` row for the decorated name at that VA
   (`add_data_match.py` is the only writer);
2. no other name recorded at that VA **and** the name spells its own address
   (see the regex below);
3. a function placement the `symbol_map` agrees with, following retail's ILT
   `jmp rel32` thunks;
4. `??_7C@@6B@` whose retail slots reach a matched `??_G`/`??_E` of class `C`.

`base` is `retail dword - compiled addend`, so an unpinned extern's address
comes from the retail operand itself: the check is "the name you gave this
address must be a name the ledger can defend for that address".

## 2. The naming rule that decides most rows

    ENCODED_ADDRESS_RE = (?i)(?:rva|va|obj|data?|addr)_?([0-9a-f]{6,8})(?![0-9a-f])

Three traps, each of which this wave hit:

- **A trailing hex letter kills the match.** `g_rva012B7828EvilRanks` fails
  because the `E` of `EvilRanks` is a hex digit; `g_Va012DBD60DistanceProcs`
  fails on `D`. A name must END its token right after the hex:
  `?g_Va012DBD60@@3...`.
- **Single-`?` names are searched only up to the first `@`**; `??`-names are
  searched whole. So `?g_scriptFrame012F0760@@3HA` is judged on
  `?g_scriptFrame012F0760`, which carries no keyword and fails.
- A name that already spells its address with a *different* prefix
  (`g_01110500`, `Names00377AF0`, `g_roadShader012BAD1C`) is not read as an
  address name at all. Respelling it `g_Va<VA>` is the sanctioned repair and
  changes no byte, because the extern is only a declaration.

## 3. The recipe that works when pass-test cannot locate the row

`repair_queue.pass-test` resolves the row's source with `locate_source`, which
greps for the *retired* spelling. Once the rename lands, that spelling is gone
and pass-test answers "no source spells <name>; nothing left to verify" -- and
the pre-commit `verify_removed` then skips the row as well. That is exactly the
false-green shape the lane file warns about, so verify the emitter by hand:

1. edit the emitting unit;
2. `./build.sh <source>` and read `DIR32 addresses: OK (N reference(s) ...)` and
   `Body guard: ... 0 baselined finding(s)`;
3. delete the baseline line;
4. rebuild the same source and confirm the same two lines still pass -- that is
   pass-test with the source named explicitly, and it is stronger, because the
   row's emitter is named rather than guessed;
5. `python3 tools/check_csv.py`; 6. commit; 7. `git pull --rebase`, push, pull.

Keep the retired spelling in a leading comment when the file's own style does
(sibling commits do, e.g. 5e1bf009b2); do not leave it there alone and call it
verified.

## 4. What this wave closed (24 rows, 11 close commits)

| rows | commit subject |
| --- | --- |
| 5 | Name the five released AsciiString operands of 0x00C6FCF0..0x00C6FD40 by address |
| 1 | Give CRC32_Table the data row its three realcrc bodies read (real 1024 B data row) |
| 6 | Name the six waypoint name keys 0x012A77B8..0x012A77E0 by address |
| 3 | Retire three dead dir32 lines the data ledger now owns |
| 1 | Spell the category table GetKey/GetName index g_Va01110500 |
| 2 | Name the two road shaders 0x012BAD1C and 0x012BAD20 by address |
| 2 | Uncross and address-name the two script-frame counters 0x012F0760/0x012F0764 |
| 1 | Name the named-index name list at 0x012B4180 by its address |
| 1 | Name the evil-rank name table at 0x012B7828 by its address |
| 1 | Name the distance-proc table at 0x012DBD60 by the BFME 1 address it holds |
| 1 | Give the Region2D static box at 0x012F7078 its data row |

Two reusable findings from those:

- **Dead lines are real.** Re-evaluating the predicate on all 250 rows found
  exactly three whose datum had since acquired a ledger row. Re-run
  `build.unrecorded_dir32_problem` over the queue before reasoning about any
  single row; it is cheap and it is the cheapest close there is.
- **Crossed names happen.** `0x012F0760/0x012F0764` were not one fault but two:
  the two externs were swapped relative to the stores retail emits first, *and*
  neither spelling was readable as an address. Fixing only the crossing still
  fails the check. When a row says "the name encodes X but retail reads Y",
  check whether the mirror row says the same about Y before editing.

## 5. Families that need more than a rename

| family | rows | why it does not close cheaply |
| --- | --- | --- |
| `PlayerListConstructorClean.cpp`, `??_7<Class>@@6BSnapshot@@@` | 9 | The unit names its primary subobject table after the `Snapshot` base; retail records a `BfmeBaseVUQ`-style level instead. `name_regression` refuses descriptive-to-placeholder downgrades and the lane file forbids fighting it. Needs a maintainer ruling on the spelling, not a body. |
| `stlport_classic_locale_impl.cpp`, `?g_classic0130Bxxx` | 24 | The facet storages are *declarations only* here, so `add_data_match` has no definition to gate. The sanctioned close is the `g_classic0130B550` precedent: define POD storage in a `LocaleClassic*` sibling and `add_data_match` it. Address-naming is the fallback and would throw away the facet identity. |
| `W3DShaderManager.cpp`, `?MasterFilterList` 0x012BAE60 | 1 | Retail holds **nine** filter-list pointers + NULL (40 B) where the source initialises four + NULL (20 B); `add_data_match` stops at "initializer differs from retail at +0x10". Identify the five missing lists first (retail 012BADCC, 012BADD8, 012BADB4, 012BADE0, 012BADE8). |
| `StringBase.cpp`, `?obj@?1??getRva00887xxxSingleton...` | 6 | Function-local statics of singleton accessors named after a class placeholder (`Rva008876E0Type`); renaming drags the accessor, its statics and their pins at once. |
| `Q4NewInlineCtorAdjusted.cpp`, `??_7GenY005E5D90@@6B*` | 3 | The decorations duplicate recorded `??_7T1Derived_005E9540@@6BT1P2_005E9570@@@` / `??_7MidY005E5D90@@6B@`; getting there means restructuring the intermediate levels, as 948b88936e did for one vtable. |
| `MilesAudioManagerConstructor.cpp`, `??1Rva006967A0@@QAE@XZ` @0x004046F6, `??1Rva0069CEE0@@QAE@XZ` @0x0041E6F0 | 2 | The class placeholder is named after its *handle constructor* (0x006967A0, resolved in 612ae51e82) while the destructor body sits at 0x004046F6. A class rename that drags the pin; no tool may rename that pin. |
| `GlobalDataConstructor.cpp`, `??1BfmeGdElem36@@QAE@XZ` @0x004128FA, `??0BfmeGdElem36@@QAE@XZ` @0x00436E7B | 2 | Recorded as `??1GdElemSlot@@QAE@XZ`, so the class rename `BfmeGdElem36`→`GdElemSlot` fixes the destructor row but the *constructor* address has nothing recorded, so it stays refused; and `BfmeConv1134.cpp` (a converter stand-in) also emits the old spelling. |
| `game/.../WWLib/string_base.h` | 1 | The emitter is a header. Headers are out of bounds for this lane (full gate). |
| `BfmeConv1134.cpp`, `UnclaimedGlobalGetters.cpp` | 2 | Converter stand-ins: a green pass-test on one is the false green the lane file names, and `UnclaimedGlobalGetters.cpp`'s `?IsInitted@DX8Wrapper@@1_NA` can only be respelled through a header that really declares it. |
| `game/gen_asm/d_009148c0.asm`, `?_QuadVertexLocationOrientationTable@PointGroupClass@@0PAY03VVector3@@A` | 1 | `gen_asm` is not editable; the C++ unit that should emit the reference does not exist yet, so the row waits on that unit (the recorded `@@2` static-member spelling is the target). |
| `fx_particle_system_bulk.cpp`, `?g_vtbl_01073758@@3PAPAXA` | 1 | 28 bodies stamp this table, and the record holds FIVE names at 0x01073758 (`??_7?$DLListClass@VSortingNodeStruct@@@@6B@` +4). Replacing the extern with `__identifier(...)` is the 5e1bf009b2 pattern, but picking which of the five is the one those 28 constructors stamp needs evidence per body, so it was left rather than guessed. |

## 6. The 126 rows with no emitter at all

`repair_queue.locate_source` returns None for 126 of the 226 remaining rows: no
unit in `game/` declares or spells the datum, and mangling-token search finds no
unique owner. `pass-test` refuses them with "no source spells <name>; nothing
left to verify", and deleting the line by hand would be unverifiable, so they
were left in place and logged `blocked`. They close when the C++ unit that reads
the datum is written: the address each names is the one its DIR32 operand
witnesses, and section 2 above decides which spelling will then pass.
