# Lane F, wave 9 round 5 — dir32 residual: adopt the ledger's owner, 13 rows, and the last two walls measured

Lane F of dispatch wave 9 (final round), model `deepseek-v4-1-flash-1017`, base
`origin/master` `9e0681ee04`. Queue: the `dir32,` lines of
`targets/game/reverse/body_guard_baseline.csv` (182 at the start of this round,
169 after it).

Read in this order: `20261210-laneD-wave9-dir32-identities.md` (what the rule asks,
the rename recipe), `20261210-laneF-wave9-dir32-datarows.md` (the data-row escape
and its three walls), `20261211-laneF-wave9r4-dir32-residual.md` (the duplicate-claim
escape, the access-keyword repair, the DX8Wrapper and vtable walls), then this note.

## 1. Re-scan first, and read the predicate, not the baseline text

`build.unrecorded_dir32_problem` over all 182 rows again found **0 dead lines**
(three rounds of churn have not orphaned one). The cheap close is exhausted.

What unlocked this round was reading `build.verify_dir32_addresses` (build.py:3832)
instead of the problem text:

```python
expected = recorded[sym] if sym in recorded else first.setdefault(sym, base)
if base != expected: ... wrong ...
elif sym not in recorded and not sym.startswith(("__imp_", "__real@")):
    problem = unrecorded_dir32_problem(...)
```

**A reference that names a symbol the record already holds at that exact VA never
reaches the predicate at all.** The predicate exists only for names the record does
not have. So the whole "already recorded as X; reference that name, not a new one"
family (103 of the 182 rows) is not a naming argument: it is one edit per TU, and
the message itself names the edit.

`repair_queue.locate_source` over all 182 rows (114 have no emitter) named the
emitting TU for 67 of them. That list is the working set; a row without an emitter
cannot be closed from this lane at all, whatever the repair would be.

## 2. What this round closed (13 rows, 13 commits)

| row | how |
| --- | --- |
| 0x0111BAC8 Miles room-type table | data row (208 B, 26 records, existing definition) |
| 0x012F19E8 `g_rva012F19E8WindowManager` | one TU spelled the pointee `BfmeLevelAN`; 253 others and the data row say `WindowManager` |
| 0x012EF4CC `g_012EF4CC` (Terrain006E2540) | reference the data row's `TheTerrainLogic`, cast at the use |
| 0x012F7FE0 `g_012F7FE0` (Display006E2540) | reference `TheTerrainRenderObject`, cast |
| 0x01306EEC `g_01306EEC` (State006E2540) | reference `TheW3DShadowManager`, cast |
| 0x012F0FE0 `g_012F0FE0` (Gen_0039B020) | reference `TheGlobalWeatherSystem`, cast |
| 0x012F8058 `g_012F8058` (Sink006E2540) | reference `W3DDisplay::m_3DScene`, inline helper casts 8 sites |
| 0x012F4ABC `g_rva012F4ABC` | reference `g_s4Guard0055BC20`, inline helper casts 2 sites |
| 0x012F1270 `display00487F80` | reference the recorded address name `g_Va012F1270` |
| 0x01336E5C `debug01336E5C` | reference the recorded address name `g_Va01336E5C` |
| 0x012F49B0 `g_loadScreen012F49B0` | write the slot through the data row's `g_Va012F49B0` |
| 0x0110B638 ImagePart parse table | reference the record's `@@3QBEB` byte-array spelling |
| 0x0110B6A0 LinePart parse table | same |

## 3. The escape: the ledger already owns the address, so reference *that*

`data_rows.csv` owners and `dir32_addresses.csv` entries are not advice; both are
resolvable by name directly from the source. Three shapes, cheapest first:

### 3a. A data row owns the VA under a better name — adopt it and cast

Six of this round's closes are one datum spelled two ways in two TUs. The owner is
usually the *earlier* name (`TheTerrainLogic`, `TheW3DShadowManager`,
`TheGlobalWeatherSystem`, `W3DDisplay::m_3DScene`, `g_s4Guard0055BC20`), so adopting
it is an upgrade and `name_regression` is silent. The pattern the tree already
documents (`VictoryConditionsHideEndGame.cpp`: "keep the view and cast at the use;
the global itself uses the canonical spelling") is the repair:

```cpp
// Retail 0x012EF4CC is owned by TerrainLogic *TheTerrainLogic (data_rows.csv).
// Retired spelling this TU alone emitted: ?g_012EF4CC@@3PAVTerrain006E2540@@A
class TerrainLogic;
extern TerrainLogic *TheTerrainLogic;
      ...
      ((Terrain006E2540 *)TheTerrainLogic)->slot20(&box);   // a cast emits no code
```

A static member works the same way with a class view that carries only the member:

```cpp
class W3DDisplay { public: static RTS3DScene *m_3DScene; };
static inline Sink006E2540 *sceneAt() { return (Sink006E2540 *)W3DDisplay::m_3DScene; }
```

**Do not keep the old name as a `#define`.** `duplicate_global` reads
`#define g_012F8058 (...)` as a *definition* of a global at 0x012F8058 and refuses
the commit; an inline helper (or the cast at each site) is the form that passes.

### 3b. The record holds an address name for the very VA — use it

Five of the 182 rows have a `?g_Va<their own VA>` entry in `dir32_addresses.csv`
(`0x012F1270`, `0x012F49B0`, `0x01336E5C`, `0x01340100`, `0x01340578`). For those the
message's own advice — "use an address name (g_Va<VA>)" — is already satisfied by
the record; the source just does not spell it. Three closed this round:

```cpp
class VDispatch;                     // the pointee the record spells, nothing more
extern VDispatch *g_Va012F1270;
parentSize.x = ((Display00487F80 *)g_Va012F1270)->getWidth();
```

`0x012F49B0` is the same idea on a scalar owner and shows the decoration trap: the
owner is `?g_Va012F49B0@@3HA`, a scalar `int`, so `extern int g_Va012F49B0[]`
decorates as `@@3PAHA` and is refused. Declare it `int` and write through a cast.

### 3c. Where the record's own spelling is a byte array, use it

`?g_shellMenuSchemeImageFieldParse@@3QBEB` decodes as `const unsigned char *const`
(the array decoration), not as a FieldParse table. The table is real (retail
0x0110B638 holds four 16-byte `{token, parse, userData, offset}` rows at
+0x00/+0x10/+0x20 plus a terminator, tokens Position/Size/ImageName and
StartPosition/EndPosition/Width/Color for the 0x0110B6A0 sibling) but it **cannot**
be defined: its relocations reach 0x00C53420 (twice) and 0x0040FC3B, which are in
no ledger. Referencing the datum as the record spells it costs no byte.

## 4. Walls measured this round (all with the tool's or the build's own words)

### 4a. A reference-spelling change can re-resolve a funclet tie

`0x01340578` `?g_bfmeCaps1340578@@3PAUBfmeVertexMaterialCaps@@A`: the address is
owned by `?g_Va01340578@@3HA`, and rewriting `vertmaterial.cpp:1000` to read the
owner — as `*(BfmeVertexMaterialCaps **)&g_Va01340578` *or* through a
`static inline` helper — makes the 105-row scoped build fail 1:

```
FAIL ?dup_00C5C31B@@YAXXZ: $L23646 does not hold this funclet and 38 bodies in the
parent's group match it equally ... the row needs a body it can name on its own
```

HEAD passes 105/105, and the failure is deterministic across reruns, so the tie is
sensitive to the reference spelling itself, not to the gate. Nothing in
`docs/shape_levers.md` covers this shape. **Banked, not forced.**

### 4b. A pointer-to-member view cannot be cast like a pointer

`0x012F0898` is `GameLogic *TheGameLogic`, and `WeaponEvacuate00251530.cpp` reaches
it only as the object of `typedef Object *(Route00251530::*Find)(int)` with the
routine stored in a `union {void (*fn)(); Find call;}`. Spelling the owner changes
the member-pointer type and the union no longer erases it the same way: the body
diverges at +0x75/+0xc8/+0xe0/+0xf4 (byte check FAIL 1/1). The union trick works for
*one* class's mfp, not for a substitution.

### 4c. Declare-only rows cannot be rowed, and their bytes belong to a vtable

`0x01105A28`, `0x01111824`, `0x01073758`: the emitter only declares the datum
(`extern const char g_x[]`), so `add_data_match` answers "is not defined once", and
the bytes are a vtable another TU already emits under its `??_7` name. Writing a
second byte copy at the same address duplicates retail's one table, so the row
waits on the owning TU, not on this one.

### 4d. Two of the three 0x012D5298 rows are stale emitters

Nothing under `game/` spells `g_default012D5298` any more; the address is owned by
`?g_rva012D5298Empty@@3VStringDataC@EAStringC@@A` and every live reader already
spells that. `pass-test` refuses "no source spells", so these rows cannot be
deleted by any tool this lane may use. A stale row is not the same as an open name.

### 4e. Unchanged from round 4, re-measured

- the 12 `DX8Wrapper` access twins are one class contract in
  `dx8wrapper.h` (`render_state_changed` 636, `render_state` etc.) — header, full gate;
- `dir32_record.py retire` still refuses where it would help, because the retired
  bare identifier (`render_state_changed`, `Rva0018C2D0TailDtor`) occurs under `game/`;
- `??_7` rows (90 of 182) are blocked on `??_G`/`??_E` coverage or on a recorded
  second name, not on spelling;
- `BfmeConv*` converter stand-ins remain false greens.

## 5. Leads for the next agent

1. **`add_data_match` needs a definition, and the definition usually exists.** One
   row this round was a data row over an initializer that was already in the tree
   (26 records, 25 content-checked literals). Sweep `locate_source` output for data
   shapes before anything else; the tool refuses cheaply and writes nothing.
2. **A row whose recorded owner is a better name is the cheapest close left** and
   it scales: `?g_012EF4CC`-style placeholder pairs are still common in
   `Rva006E2540.cpp`-like TUs. `rg '\?g_[0-9A-Fa-f]{8}\d+@@' game/` finds them.
3. **`?MasterShaderList` / `?MasterFilterList` (0x012BAE40 / 0x012BAE60) are one
   ledger group away, and the group is now scoped.** Measured from the retail image
   (not from a build):
   `MasterShaderList` = 0x012BAE40, seven pointers `0x012BAE14, 0x012BADF8,
   0x012BAE00, 0x012BAE08, 0x012BAE30, 0x012BAE38, 0x012BAE24`, then NULL (32 B).
   `MasterFilterList` = 0x012BAE60, nine pointers `0x012BADA4, 0x012BADC0,
   0x012BADAC, 0x012BADF0, 0x012BADCC, 0x012BADD8, 0x012BADB4, 0x012BADE0,
   0x012BADE8`, then NULL (40 B) — the source only lists four (Default, BW,
   MotionBlur, CrossFade) so five lists must be identified. Each list is
   `{... , NULL}` (0x012BAE14 = `012BC340, 012BC304, 012BC2E8, 0`) and its entries
   are shader objects. Measured this round: `TerrainShaderList` (0x012BAE14) and
   `FlatTerrainShaderList` (0x012BAE24) rowed cleanly because their objects are in
   the dir32 record; the other five fail at `+0x0` on their own object --
   0x012BBF84, 0x012BBF90, 0x012BC0B4/0x012BC0C8, 0x012BC080, 0x012BBF48 have no
   retail address in any ledger -- so those five shader objects are the next group,
   not the lists. `MasterFilterList` is further away: five of its nine lists are
   missing from the source entirely (contents 0x012BADCC = 0x01307284/0x013072B8,
   0x012BADD8 = 0x013073C0, 0x012BADB4 = 0x013071D4/0x013071E4, 0x012BADE0 =
   0x01307348, 0x012BADE8 = 0x01307228), and the four the source does list map in
   source order to 0x012BADA4, 0x012BADC0, 0x012BADAC, 0x012BADF0.
4. **`0x0134B0E8` `TheDX8MeshRenderer` is a genuine two-owner contradiction, not a
   spelling**: the data row says a 4-byte pointer (`DX8Wrapper::Do_Onetime_
   Device_Dependent_Inits` stores `new DX8MeshRendererClass`), `dxwrapper.cpp`
   defines an object and `W3DScene.cpp` calls `.Flush()` on it. Needs a maintainer
   ruling.
5. Rows with **no emitter at all** (114 of 169) are the standing majority: they
   close when the TU that reads the datum is written, and nothing in this lane can
   move them.
