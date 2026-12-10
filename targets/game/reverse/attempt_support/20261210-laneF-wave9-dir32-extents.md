# Lane F, wave 9 — dir32 residual rows: 26 closed, the extent method, what stands

Lane F of dispatch wave 9 round 2, model `deepseek-v4-1-flash-1017`. Queue: the
226 `dir32,` lines of `targets/game/reverse/body_guard_baseline.csv` left after
lane D. Read lane D's note first
(`20261210-laneD-wave9-dir32-identities.md`); this one adds the family that lane
D called "the sanctioned close but expensive", and the receipts for the rows
that still stand.

## 1. The stlport classic-locale buffers: 22 rows, one method

`stlport_classic_locale_impl.cpp` *declares* the classic-locale facet buffers
and placement-constructs each one into its own address (`new (&g_classicX) T(1)`
at lines 162-188); it does not define them, so `add_data_match` had no
definition to gate and all 26 rows sat in the queue. Lane D recorded the
`g_classic0130B550` precedent (POD storage in
`game/Libraries/Source/STLport/LocaleClassicFacetStorage.cpp`) as the close but
only did the one row. The other 25 are mechanical once you have the extent:

1. Add to `LocaleClassicFacetStorage.cpp` (a TU that deliberately includes no
   STLport header) a shadow of the facet type whose **mangled type encoding is
   identical** to the builder's extern, with a `char m_bfmeStorage[N]` of the
   proven extent, and a namespace-scope object of it named
   `g_classic<VA>`.
   - Templates: `_STL::numpunct<_C>`, `_STL::ctype<_C>`, `_STL::collate<_C>`,
     `_STL::codecvt<_I,_E,_S>` (already there), `_STL::num_get/num_put/
     money_get/money_put/time_get/time_put<_C, iterator>`. Declare
     `char_traits`/`(i/o)streambuf_iterator` as **forward declarations only** —
     a template argument needs no definition, only its name.
   - `wchar_t` must be spelled `unsigned short` (mangles `G`) and `mbstate_t`
     as `int` (`H`): this toolchain mangles the builtin `wchar_t` differently.
   - The *same* class template must not be defined twice in that TU. One
     definition covers both `char` and `unsigned short` instantiations when the
     sizes agree; `ctype` is the exception (`ctype<char>` is 0x18, `ctype<
     unsigned short>` is 0x10) and needs a `template <>` full specialization
     after the primary. Re-defining a template that an earlier row already
     defines fails as `C2955: use of class template requires template
     argument list` on the object line, not as C2011 -- that message is the
     tell.
2. `python3 tools/add_data_match.py '<mangled>' 0x<VA> .../LocaleClassicFacetStorage.cpp --va --size N --model M --evidence '...'`.
3. Delete the baseline line. **`pass-test` cannot verify these**: once the data
   row owns the name, `locate_source` finds the *storage* TU, which emits no
   DIR32 to itself, so a green pass-test is the false green lane D warns about.
   Verify by building the *builder* TU with the line deleted and reading
   `DIR32 addresses: OK (107 reference(s) checked)` and
   `Body guard: OK (3 row(s); 0 baselined finding(s))`.

### The extent method (this is the reusable part)

Two witnesses, cheapest first:

- **Neighbour bound.** The classic-locale buffers are laid out consecutively.
  `size = next named buffer VA - this VA`, when the gap is facet-sized. Always
  re-check that no recorded name, data row or function row starts strictly
  inside the claimed span (`dir32_addresses.csv` + `data_rows.csv` +
  `functions.csv`, compare RVAs to VAs with `+0x400000`).
- **`targets/game/reverse/retail_inventory/data_items.csv`** partitions every
  byte of .rdata/initialised .data into items, keyed by RVA (= VA - 0x400000).
  It is generated from the retail image alone, so it is evidence, not a ledger
  claim. Each classic facet reads as three referenced dwords at +0x00/+0x04/
  +0x08 (vtable, refcount, locale) followed by one long `.bss` span; e.g.
  `0x00F0B310,4` `0x00F0B314,4` `0x00F0B318,4` `0x00F0B31C,540` means the
  allocation is 0x0C + 0x21C = **0x228**. That is how the four `time_get`/
  `time_put` facets were closed even though their neighbours are 0x228 away:
  the four spans tile the run exactly
  (`0x0130B310+0x228 = 0x0130B538`, `0x0130B570+0x228 = 0x0130B798`,
  `0x0130B7F0+0x228 = 0x0130BA18`, `0x0130BA50+0x228 = 0x0130BC78`), each
  landing on the next named buffer. Use both witnesses; a bare neighbour bound
  is wrong whenever an unnamed object sits in the gap.

Closed this way (22 rows): 0x0130B260, B270, B280, B290, B2C8, B2D8, B2E8,
B2F8, B310, B538, B570, B798, B7A8, B7B8, B7C8, B7E0, B7F0, BA18, BA28, BA40,
BA50, BC78. (0x0130B2A0 and B550 were already owned.)

## 2. Rows closed by respelling a declaration (no data row)

The lane-D regex rules apply, and the *address* has to end its token:

- `bfmeRva012B5140FirstCopy` / `bfmeRva012B5198FirstCopy`
  (`StaticTripleCopies.cpp`) — the `F` of `FirstCopy` is a hex digit, so the
  whole name is not read as an address. Move the role in front:
  `bfmeFirstCopyRva012B5140`. Closed.
- `g_010F5E84` (`Rva00450460ParserRegistrationCtor.cpp`) — the bare `g_`
  prefix is not one of `rva|va|obj|data|addr`, so the address is not read at
  all. `g_Va010F5E84`. Closed.

Generalisation for the next agent: when a row's name already *contains* the
retail VA but still fails, the cheapest legal close is almost always to make
the VA terminate the token (`g_Va<VA>`, `...Rva<VA>`) rather than to find a
data owner. It changes no byte, because the extern is declaration-only.

## 3. What still stands and why (do not rescan these)

| rows / VA | why it does not close in this lane |
| --- | --- |
| `??_7<Class>@@6B@` primary-base family: 0x010A8E18 PorcupineFormationBodyModule, 0x010BAD08 AttributeModifierAuraUpdate, 0x010BBE90 BattlePlanUpdate, 0x010C8E90 SupplyTruckAIUpdate | The record names the *primary base* (`@@6BBodyModuleInterface@@@`, `@@6BBattlePlanUpdateSecondaryBase@@@`, plain `@@6B@`). Getting there is a class-hierarchy edit in the module's own TU, i.e. restructuring which base is primary — not a spelling change. Same shape as lane D's Q4NewInlineCtorAdjusted note. |
| 0x01340100 `?RenderStates@DX8Wrapper@@0PAIA`, 0x01340600 `?Vertex_Shader_Constants@DX8Wrapper@@2PAVVector4@@A`, 0x013436B8 `?_QuadVertexLocationOrientationTable@PointGroupClass@@0PAY03VVector3@@A` | Pure **static-member access level** mismatches: record has `@@1`/`@@0`/`@@2`, dxwrapper.cpp's view has `@@0`/`@@2`/`@@0`. `@@0` public, `@@1` protected, `@@2` private. Access does not reach codegen, so the fix is one word in the *class declaration* — but both classes are declared in `inputs/reference/shims/...` headers (`dx8wrapper.h`, `pointgr.h`). Header edits are the 40-60 minute full gate and out of bounds for this lane. This is the cheapest remaining cluster in the whole queue for whoever owns a header pass: three words, zero bytes. |
| 0x0134050C `?IsInitted@DX8Wrapper@@1_NA`, 0x01340534 `?D3DDevice@DX8Wrapper@@0PAV...`, 0x0134058C `?m_pCleanupHook@DX8Wrapper@@1PAV...`, 0x013405D0 `?D3D8Lib@@3PAXA`, 0x012D71A4 `?_EnableTriangleDraw@SortingRendererClass@@0_NA` | Same header-owned class view, and here the *better* name is ours while the record holds a placeholder (`g_0134050C`, `g_013405D0`). Closing them means `add_data_match` on the real member, then `dir32_record.py retire <placeholder> --for <member>`; the retire tool refuses until the real name is ledger-owned, and the real name cannot be defined without the header's class view. |
| 0x012BAE60 `?MasterFilterList@W3DShaderManager` | Retail holds **nine** filter-list pointers + NULL (40 B); the source initialises four + NULL (20 B). Five lists (0x012BADCC, 0x012BADD8, 0x012BADB4, 0x012BADE0, 0x012BADE8) must be identified first; `add_data_match` stops at "initializer differs from retail at +0x10". |
| 0x012C7388 `?g_classicFacets012C7388@@3PAPAVfacet@locale@_STL@@A` | **Now unblocked in principle**: all 26 classic facet buffers have data owners, and retail's table is 160 B of *initialised* .data (`retail_inventory` `0x00EC7388,160,global`) = 40 `facet*`. Define the array from retail's own 40 dwords at VA 0x012C7388, mapping each dword to the facet row that now owns it. Worth checking how `add_data_match` treats a DIR32-relocated initialiser before starting. |
| 0x01073758 `?g_vtbl_01073758@@3PAPAXA` | Unchanged from lane D: five names are recorded at that VA and 28 bodies stamp it; picking which one retail's constructors store needs per-body evidence. |
| 0x01070EC0 / 0x01070EE0 / 0x01336E10 / 0x01336E30 `?obj@?1??getRva00887xxxSingleton...` | Unchanged: function-local statics named after a class placeholder; renaming drags the accessor, its statics and their pins at once. |
| `PlayerListConstructorClean.cpp` Snapshot subobject tables (9) | Unchanged: needs a maintainer ruling on the `BfmeBaseVUQ` spelling; `name_regression` refuses the downgrade. |

## 4. Recipe reminders that cost me time

- `repair_queue.locate_source(name)` takes **one** argument (the decorated name);
  passing an RVA too raises `TypeError`.
- `rg -F -f <names-file> --json game/` over the whole queue plus the mangling
  identifiers is the fast way to find emitters: **the decorated name itself
  appears in a source for only 5 of 226 rows**, so grep identifiers, not names.
- Re-running `build.unrecorded_dir32_problem` over the queue found **no** dead
  lines this round (lane D's three were the last): the detail text has moved on
  26 rows, but a changed detail is not a pass.
- Push contention on this host is heavy: expect 1-3 rejected pushes per commit
  and loop `git pull --rebase origin master` + `git push origin HEAD:master`.
- Every commit that deletes a `body_guard_baseline.csv` line needs a
  `Verifier-Change:` trailer or the pre-push hook refuses it.
