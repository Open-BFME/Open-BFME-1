# Lane F, wave 9 round 3 — dir32 residual: the data-row escape and its three walls

Lane F of dispatch wave 9, model `deepseek-v4-1-flash-1017`, base `origin/master`
9e0681ee04. Queue: the `dir32,` lines of
`targets/game/reverse/body_guard_baseline.csv` (201 at the start of this round,
189 after it).

Read `20261210-laneD-wave9-dir32-identities.md` first: it records what the rule
asks and the rename recipe. This note adds the one escape that note did not use,
the three walls that stop it, and the re-scan result.

## 1. Re-run the predicate before reasoning about any row

`build.unrecorded_dir32_problem` on all 201 rows found **0 dead lines** (lane D's
cheap close is exhausted for this queue), but **24 rows answer a different
sentence now** than the baseline records, because other lanes retired or added
ledger owners since. Print the current text before you trust a baseline message:

```python
import sys, csv; sys.path.insert(0, 'tools')
import build
recorded = build.read_dir32_addresses()
identities, symbol_map = build.dir32_identities(recorded), build.load_symbol_map()
# problem = build.unrecorded_dir32_problem(sym, int(va, 16), identities, symbol_map)
```

Drift worth reading: 0x01070EC0/0x01070EE0/0x01336E10/0x01336E30 (StringBase
singleton statics) and 0x01096348/0x01096650/0x010AA378 moved from
"recorded as X" to "nothing in the ledger owns", and 0x012F4ABC / 0x012F8060 /
0x01306EEC now name a *different* owner than the baseline says.

## 2. The escape lane D did not use: a data row makes the row pass outright

`unrecorded_dir32_problem` checks `others and data.get(sym) != base` — so a
matched `data_rows.csv` row **for the row's own decorated name at that VA**
short-circuits the duplicate-claim refusal *and* the encoded-address check. The
row does not have to be renamed, and the other name at the address can stay.

`replace`-free recipe, used for 9 of this round's 12 closes:

```sh
python3 tools/add_data_match.py '<mangled name>' 0xVA --va game/path/File.cpp \
    --model <model> --evidence '<identity + extent evidence>'
python3 tools/repair_queue.py pass-test '<the exact baseline line>'   # deletes it, rebuilds, PASS
git add <definitions> targets/game/reverse/data_rows.csv targets/game/reverse/body_guard_baseline.csv
```

Measured report lines worth quoting: `zero-filled N B at 0xVA (sizeof(...) = N
(allocation extent N))` and `N B at 0xVA equal to retail, R relocation(s) on
target` (the latter for an initialised array — it verifies every slot's retail
dword against the ledger address of the symbol it names).

**Where the definition goes.** The datum must be *defined* in the object; a
declaration-only extern cannot be rowed. Three sub-cases worked:

- the defining TU already exists (0x013405D0 `D3D8Lib`, 0x0134050C
  `DX8Wrapper::IsInitted`, 0x0134058C `m_pCleanupHook`, 0x012EF430
  `g_rva012EF430`, 0x01306E04/0x01306E08 decal buffers);
- a new data TU owning the storage as POD raw storage, the 0x0130B550 facet
  precedent: 0x0130B560 `numpunct<wchar_t>`, 0x0130BC90 `collate<char>`,
  0x0130B2B8 `num_get<char>`;
- a 40-slot pointer array with real initialisers: 0x012C7388
  `?g_classicFacets012C7388@@3PAPAVfacet@locale@_STL@@A`. MSVC decorates an
  array datum as a pointer to its element, so `facet *x[40]` **is** the row's
  `PAPAVfacet@locale@_STL@@A`; verify that by compiling a probe and reading the
  COFF symbol rather than assuming.

Extent evidence that carries: neighbour bound (`the matched datum at 0x..0C ends
here / begins there`), and for a virtual-only `.data` tail the whole region reads
zero, so the run length is not the argument — the neighbouring named objects are.
`reloc_ledger.Image().read(va, n)` is the authoritative reader; `build.
read_target_bytes(va - 0x400000, n)` reads *past* `raw_end` and returns file
garbage for the virtual tail. Use `Image`.

## 3. Wall 1: one owner per address

`data_rows.check` refuses a second row at a VA another row already owns
("0x… already owned by line N; one owner per address"). 30 of the 189 rows sit
on an address a data row already owns, so the data-row escape is closed for them
and the source must adopt *that* name instead. Examples that need a maintainer
decision, not a rename: 0x012F0898 (`TheGameLogic`), 0x012F0FE0
(`TheGlobalWeatherSystem`), 0x012EF4CC (`TheTerrainLogic`), 0x012F7FE0
(`TheTerrainRenderObject`), 0x012F8058 (`W3DDisplay::m_3DScene`), 0x012F1270
(`TheDisplay`), 0x01336E5C (`g_Rva00F36E5C`), 0x0134FB18, 0x012F49B0
(`g_Va012F49B0`), 0x01340578 (`DX8Wrapper::CurrentCaps`) — in each case our unit
declares a *different* variable name or pointee class for the same address.

## 4. Wall 2: private statics cannot be sized

`add_data_match.py` answers `no size is proven for …: cannot be named from its TU`
for a `@@0` (private) class static: `data_rows.symbol_size` has a derived-access
stub for `@@1` (protected — that is why `DX8Wrapper::IsInitted` worked) but none
for private. Affected, and otherwise ready: `?_EnableTriangleDraw@SortingRenderer
Class@@0_NA` 0x012D71A4 (retail byte 0x01, definition exists),
`?_Table@CRC@@0PAKA` 0x012D9DF0 (the 1024-byte standard table),
`?RenderStates@DX8Wrapper@@0PAIA` 0x01340100, `?render_state_changes@DX8Wrapper@@0IA`
0x01340564, `?D3DDevice@DX8Wrapper@@0PAVShadowDecalDevice007B14A0@@A` 0x01340534,
`?m_3DInterfaceScene`-style private members. A `--private-access` stub in
`data_rows` would unlock all of them at once; that is a verifier change, not a
lane fix.

## 5. Wall 3: the definition's linkage is load-bearing

0x01306F34 `?lastActiveVertexBuffer@@3PAUShadowBuffer007BC270@@A`: the datum is
`static LPDIRECT3DVERTEXBUFFER8 lastActiveVertexBuffer` in
`W3DVolumetricShadow.cpp`, and the render-mesh unit reads the same address under
its own shadow name. Dropping `static` to give the ledger one global **breaks the
byte match of 2 matched functions in that TU** — retail really kept it TU-local,
so the render-mesh unit's operand must reach a *different* symbol. Reverted;
recorded `blocked`.

## 6. Two repairs that worked without a data row

Both are declaration-only and cost one commit each:

- 0x01306EEC `?TheW3DShadowManager@@3PAUShadowManager@@A`-vs-`@@3PAV…`: a TU-local
  view said `struct W3DShadowManager` where every other unit and the matched
  `W3DShadow.cpp` row say `class`. MSVC mangles the two differently, so the one
  `struct` keyword was the whole finding. `grep -rn 'struct <Class>'` against a
  `class`-everywhere owner is a cheap scan; a diff over the whole queue found no
  other U/V twin, so this vein is now empty.
- 0x012F8060 `?m_3DInterfaceScene@Gen006EF850@@2…`: the same unit already declared
  `class W3DDisplay` for the two statics at 0x012F8058/0x012F805C, and 0x012F8060
  is the third of that triple, so the declaration moved into W3DDisplay. Prefer
  this over a class rename: renaming `Gen006EF850` would drag `??0/??1Gen006EF850`
  and their `symbols.csv` pin.

## 7. Verification note

`repair_queue.py pass-test` resolves the row's source by the *retired* spelling.
When a repair makes the old spelling disappear, keep it in a comment in the unit
that used to emit it (the sibling commits do this, e.g. 5e1bf009b2). pass-test
then finds exactly that file, deletes the line and rebuilds the very unit that
used to produce the finding — a stronger check than deleting blind. Do not delete
a baseline line by hand: no tool allows it, and the pre-commit `verify_removed`
hook will just skip a row whose source it cannot find.

## 8. What this round closed (12 rows, 12 commits)

| row | how |
| --- | --- |
| 0x0130B560 numpunct<wchar_t> | POD storage + data row |
| 0x0130BC90 collate<char> | POD storage + data row |
| 0x0130B2B8 num_get<char> | POD storage + data row |
| 0x012C7388 classic facet array | 40-slot initialised array + data row (26 relocations verified) |
| 0x013405D0 D3D8Lib | existing definition + data row |
| 0x0134050C DX8Wrapper::IsInitted | existing definition + data row (protected access stub) |
| 0x0134058C DX8Wrapper::m_pCleanupHook | existing definition + data row |
| 0x012EF430 AsciiString[0x20] | existing definition + data row |
| 0x01306EEC TheW3DShadowManager | struct→class keyword |
| 0x012F8060 m_3DInterfaceScene | declaration moved to its real class |
| 0x01306E04 decal vertex buffer | real D3D type + data row |
| 0x01306E08 decal index buffer | real D3D type + data row |

189 `dir32,` lines remain. The biggest untouched blocks are the 125 rows with no
emitter (they wait on the unit that reads the datum — unwritable from this lane),
the 9 `PlayerListConstructorClean.cpp` Snapshot vtable levels (needs a maintainer
ruling on the spelling), the 6 StringBase singleton statics (drag pins) and the
`??_7` families where `dir32_record.py retire OLD --for NEW` is refused because no
matched `??_G`/`??_E` of the class exists yet.
