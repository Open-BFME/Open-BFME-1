# Lane F, wave 9 round 4 — dir32 residual: 7 more rows, and every remaining wall measured

Lane F of dispatch wave 9 (closing round), model `deepseek-v4-1-flash-1017`, base
`origin/master` `d4ac84c466`. Queue: the `dir32,` lines of
`targets/game/reverse/body_guard_baseline.csv` (189 at the start of this round,
182 after it).

Read in this order: `20261210-laneD-wave9-dir32-identities.md` (what the rule
asks, the rename recipe), then `20261210-laneF-wave9-dir32-datarows.md` (the
data-row escape and its three walls), then this note. This round adds one escape
the previous two did not exercise, one more spelling repair, and the measured
reason each of the remaining families cannot close from this lane.

## 1. Re-scan before reasoning about any row

`build.unrecorded_dir32_problem` over all 189 rows found **0 dead lines** again
(two rounds of retirements and additions have not orphaned one), **22 rows whose
message text changed** since the baseline was written, and **28 rows sitting on a
VA a `data_rows.csv` row already owns** (wall 1, unchanged from round 3).

## 2. What this round closed (7 rows, 7 commits)

| row | how |
| --- | --- |
| 0x012A72A4 `?g_012A72A4@@3MA` | respelled `g_Va012A72A4` — declaration only, no byte |
| 0x01145854 `_GUID_ATLVer70` | defined the ATL 7 version GUID + data row |
| 0x013071E4 `?g_rva013071E4Object@@3VRva007D3580@@A` | data row (existing definition) |
| 0x0110B5F0 field-parse table | data row (existing definition, 2 literals by content) |
| 0x012ED5CC `?m_theOriginal@GlobalData@@2PAV1@A` | `public:` → `private:` keyword |
| 0x0111C2A0 `"false"` | data row (existing definition) |
| 0x01081238 `"0"` | data row (existing definition) |

### 2a. The data row beats the duplicate-claim refusal, not just the encoded-address one

Round 3's note says a data row "short-circuits both the duplicate-claim refusal
and the encoded-address check". Both of the round-3 examples had no competing
dir32 record, so it was not measured. It is true: for five of this round's seven
rows the address **was already recorded under a different name**
(`?g_bfmeTarget986B@@3PADA`, `?m_shellMenuSchemeFieldParseTable@BfmeShellMenuSchemeManager@@2QBUFieldParse@@B`,
`?g_bfmeMsgUVB@@3PADA`, six placeholders at 0x01081238) and the row still closes,
because `unrecorded_dir32_problem` tests `others and data.get(sym) != base` and
the second conjunct is now false. So the escape applies to **(a)** rows whose
address is unowned, and **(b)** rows whose address is owned by a *dir32 record*
entry under another name. It does **not** apply to rows whose address is owned by
another **data row** (one owner per address) — that is the wall-1 set.

The limit is the definition, not the address. `add_data_match.py` needs the
symbol emitted once, EXTERNAL, in the object it builds.

### 2b. Access level is part of the mangling, so a private TU-local view can be wrong

`?m_theOriginal@GlobalData@@2PAV1@A` and `?m_theOriginal@GlobalData@@0PAV1@A` are
two COFF symbols for retail's one datum at 0x012ED5CC. The record already held
the private one, and `GlobalDataDestructor.cpp` (which defines it,
`GlobalData *GlobalData::m_theOriginal = 0;`) and `GlobalData_reset_Thunk.cpp`
both declare the member outside `public:`. `GlobalDataConstructor.cpp`'s view was
the only one in `public:`. Moving the declaration into a `private:` section makes
the unit emit the recorded name and changes no code — the TU keeps its 26 DIR32
references and all 10 rows still byte-match.

**The pass-test trap fires here too, in a new place.** `locate_source` greps the
*retired* decorated name and then falls back to the mangling's identifiers; once
the spelling is gone, `m_theOriginal` matches three matched TUs and
`locate_by_identifier` refuses to guess. Keep the retired spelling in a comment
in the unit that used to emit it and pass-test finds exactly that file (this is
the 5e1bf009b2 pattern round 3 records; it is not specific to renames, an access
change needs it too).

## 3. Walls measured this round

Each of these is measured, not inferred: the exact tool message is quoted.

### 3a. A VA with two or three recorded spellings cannot be fixed by access level

Twelve of the 182 rows are access twins (`@@0`/`@@1`/`@@2` of one name at one VA),
and six VAs carry **two or three** spellings in `dir32_addresses.csv` at once:

| VA | members |
| --- | --- |
| 0x0133F49C | `?render_state_changed@DX8Wrapper@@0IA`, `@@1IA`, `@@2IA` |
| 0x01340100 | `?RenderStates@DX8Wrapper@@0PAIA`, `@@1PAIA`, `@@2PAIA` |
| 0x01340564 | `?render_state_changes@DX8Wrapper@@0IA`, `@@1IA`, `@@2IA` |
| 0x01340600 | `?Vertex_Shader_Constants@DX8Wrapper@@0PAVVector4@@A`, `@@1`, `@@2` |
| 0x01340EC0 | `?render_state@DX8Wrapper@@0URenderStateStruct@@A`, `@@1`, `@@2` |
| 0x01341150 | `?Pixel_Shader_Constants@DX8Wrapper@@0PAVVector4@@A`, `@@1`, `@@2` |

The §2b repair cannot help: whichever spelling the unit emits, `others` is still
non-empty and the row still fails. The whole family is one class contract in
`game/Libraries/Source/WWVegas/WW3D2/dx8wrapper.h` (`render_state_changed` 636,
`Vertex_Shader_Constants` 662, `Pixel_Shader_Constants` 663, `RenderStates[256]`
676, `render_state_changes` 691), so it is a header edit — a full-gate task — plus
a record dedupe. Not a lane fix.

### 3b. `dir32_record.py retire` refuses exactly where it would help

`retire_problem` refuses when OLD, *or its bare identifier*, appears anywhere
under `game/`. The three rows whose vtable is provable by
`dir32_record_guard.function_owner_problem` are all blocked there:

- 0x0109B828 `??_7TurretStateMachine@@6B@` — `?Rva0018C2D0TailDtor@@6B@` occurs
  in `VptrTailJumpDestructors.cpp`;
- 0x01126DA0 — `?Gen0078D1C0@@6B@` occurs in three units, `??_7User@@6B@` too;
- 0x0112EB34 `??_7_Locale_impl@_STL@@6B@` — `_bfmeVft1030B` refused only through
  the bare identifier `bfmeVft1030B` in `BfmeConv1030.cpp` and `BfmeConv1843.cpp`.

**Only 3 of the 90 `??_7` rows in the queue satisfy the primary-vtable rule at
all** (`function_owner_problem` returns None for them). The other 87 need a
matched `??_G`/`??_E` of their class first, so the vtable block is a blocker on
deleting-destructor coverage, not on naming.

### 3c. `?gameWindowFieldList` cannot be rowed: the definition is `static`

`add_data_match.py ?gameWindowFieldList@@3PAUGameWindowParse@@A 0x012B5AB0
GameWindowManagerScript.cpp` → *"is not defined once in
…game^window^manager^script.obj"*. MSVC gives a file-scope `static` array the same
decorated name but internal storage, and `data_rows.verify_row` only accepts
`storage == EXTERNAL`. The extern in
`GameWindowManagerScriptParseWindow.cpp:201` is the reader and cannot define it.

### 3d. `?MasterShaderList` / `?MasterFilterList`: relocations to unledgered symbols

`add_data_match.py ?MasterShaderList@@3PAPAPAVW3DShaderInterface@@A 0x012BAE40` →
*"+0x0: ?TerrainShaderList@@3PAPAVW3DShaderInterface@@A has no retail address in
the ledgers"*. `verify_row` checks every relocation's retail dword against the
target's ledger address, and none of the seven `*ShaderList` arrays is in
`functions.csv`, `data_rows.csv`, `dir32_addresses.csv` or `symbols.csv`.

The initializers themselves are right: retail 0x012BAE40 holds seven list
pointers + NULL, exactly the seven entries `W3DShaderManager.cpp:3049` lists.
So this row is **one ledger row group away** — give the seven lists addresses and
it lands.

`?MasterFilterList` at 0x012BAE60 is different: retail holds **nine** list
pointers + NULL (40 B) where `W3DShaderManager.cpp:3064` initialises four + NULL
(20 B). The five missing lists are the ones at 012BADB4, 012BADCC, 012BADD8,
012BADE0, 012BADE8. Identify them before adding a data row.

### 3e. The CRT initializer boundaries have no source at all

`___xc_a` 0x012A5000, `___xc_z` 0x012A617C, `___xi_a` 0x012A6280, `___xi_z`
0x012A6384 appear in **no** `game/` unit — only in `game/gen_asm/` dumps, which
are not editable. There is no declaration to respell (`g_Va<VA>`) and no
definition to row; the name is linker-provided. They close when the TU that calls
`_initterm` on them is written.

### 3f. The rest of the probe results

Refused, with the tool's own words (all `add_data_match.py`):

- `?_Table@CRC@@0PAKA` 0x012D9DF0, `?_EnableTriangleDraw@SortingRendererClass@@0_NA`
  0x012D71A4, `?TheFieldParse@?1??getFieldParse@LocomotorTemplate…` 0x0109D860 —
  *"no size is proven … cannot be named from its TU"* (private `@@0` static, and a
  function-local static has no C++ spelling at all). Already banked in round 3 for
  the first two; the third is the same `@@0`/`?1?` wall.
- `?_QuadVertexLocationOrientationTable@PointGroupClass@@0PAY03VVector3@@A`
  0x013436B8 — *"is not defined once"*: the definition
  (`pointgr.cpp:102`) takes its access level from `pointgr.h:223`, which is a
  header, and every other spelling of it in the tree is `g_Va`-free `@@2`.
- `?g_01111824@@3QBDB` 0x01111824, `?g_rva012F4ABC@@3PAURva0055A240Global@@A`
  0x012F4ABC, `?debug01336E5C@@3PAVShadowDebug007BC270@@A` 0x01336E5C,
  `?g_rva012F19E8WindowManager@@3PAVBfmeLevelAN@@A` 0x012F19E8,
  `?Rva0134B280Browser…` 0x0134B280, `?m_theOriginal@GlobalData@@2PAV1@A` in
  `GlobalDataConstructor.cpp` — *"is not defined once"*: those units only declare
  the datum, and the defining TU is not one this lane can extend without moving
  rows between units.
- `?g_rva012F0770@@3VShellGameLoadScreen@@A` 0x012F0770 —
  *"0x012F0770 already owned by line 1673; one owner per address"* plus
  *"0x012F0770+12 overlaps ?g_rva00339a80Sink@@3PAVRva00339A80ParticleSink@@A at
  0x012F0778+4"*. Wall 1, and the overlap also proves the datum is smaller than
  the 12 bytes the definition claims.

## 4. Leads for the next agent

1. **The data-row escape is the only cheap close left, and it is nearly out.** A
   declarator-shaped scan over the 182 rows finds a file-scope definition for 15
   of them; 7 closed this round and the other 8 are `static` (3c), private `@@0`
   (3f), or a definition whose relocations reach unledgered symbols (3d).
2. **`?MasterShaderList` is the single best next row**: correct initializer,
   correct extent (32 B), blocked only by seven unledgered relocation targets.
   Land the seven `*ShaderList` data rows and this one follows with no source
   change.
3. **The 12 DX8Wrapper access twins need a maintainer decision and a full gate.**
   Do not spend a lane round on them again: §3a and §3b show neither the keyword
   repair nor `retire` can reach them.
4. **`??_7` coverage is the real blocker for 87 rows**, not spelling: they wait on
   a matched `??_G`/`??_E` of their class. Land deleting destructors and re-run
   `dir32_record_guard.function_owner_problem` over `??_7` rows before anything
   else.
5. `?gameWindowFieldList` needs its definition moved out of the `static` array in
   `GameWindowManagerScript.cpp` into a unit that gives it external linkage, and
   the retail extent (8-byte `{const char *name, ParseFunctor parse}` rows, first
   at 0x012B5AB0 with `"NAME"`/`parseName`) identified entry by entry first.
