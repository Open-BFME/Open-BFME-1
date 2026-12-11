# Lane A, wave 11: three of the 59 "already recorded as" dir32 rows closed, and the four walls that hold the rest

Lane A of dispatch wave 11, model `deepseek-v4-1-flash-1017`, queue
`build/dispatch100/wave11/laneA-recorded.txt` (59 rows, the same set wave 10
measured in `20261211-laneA-wave10-dir32-recorded-sites.md`).

**Result: 3 rows closed in 2 commits** (0x01340534, 0x01340100, 0x01340564), all
in `game/GameEngineDevice/Source/W3DDevice/GameClient/Shadow/W3DProjectedShadowManagerRva007B14A0.cpp`.
The rest are blocked, but the *reason* is narrower than wave 10's "needs a ledger
owner" and two of the walls have a mechanical explanation, below.

## The lever that works: reference a name `dir32_addresses.csv` already holds

`build.verify_dir32_addresses` short-circuits on a recorded symbol:

```python
expected = recorded[sym] if sym in recorded else first.setdefault(sym, base)
if base != expected: ...
elif sym not in recorded: ... unrecorded_dir32_problem(...)
```

So a reference whose mangled name is already a key of `dir32_addresses.csv` is
judged by *address equality only*: no `unrecorded_dir32_problem`, no owner test,
no encoded-address test. Every close in this lane is that, plus a source edit
that makes the emitting unit produce the recorded spelling without moving a
byte. Three such edits were available:

| row | retired spelling | recorded spelling at that VA | lever |
| --- | --- | --- | --- |
| 0x01340534 | `?D3DDevice@DX8Wrapper@@0PAVShadowDecalDevice007B14A0@@A` | `?D3DDevice@DX8Wrapper@@0PAUIDirect3DDevice8@@A` | rename the TU-local stand-in `class ShadowDecalDevice007B14A0` to `struct IDirect3DDevice8` (the mangling is `PAU`, not `PAV`) |
| 0x01340100 | `?RenderStates@DX8Wrapper@@0PAIA` | `?RenderStates@DX8Wrapper@@1PAIA` | move the member from the view's `private:` block to `protected:` |
| 0x01340564 | `?render_state_changes@DX8Wrapper@@0IA` | `?render_state_changes@DX8Wrapper@@1IA` | same edit |

The access-section lever is real and general: a static data member's mangling
encodes its access as **0 = private, 1 = protected, 2 = public** (measured: the
same TU emitted `@@0` under `private:` and `@@1` after the section moved, with
the body still 3124 B and `DIR32 addresses: OK (170 references)`). `render_state`
moved with them (its `@@1` spelling is recorded at 0x01340EC0), `D3DDevice`
stayed private because the record has it at `@@0`.

Both retired spellings were confirmed to have exactly one emitter by scanning
the parent checkout's COFF cache (`grep -lF <symbol> build/match/*.obj`), and
both edits were verified by hand with the baseline lines already deleted --
`pass-test` cannot do it, it locates the emitter by the retired spelling.

## Wall 1: an address with no recorded name at all

0x01096650 has **no line in `dir32_addresses.csv`**. The baseline's "already
recorded as `??_7Rva0015F730TailDtor@@6B@`" comes from `build.dir32_identities`
(ledger names), not from the record, so referencing it runs
`unrecorded_dir32_problem` and dies in the encoded-address rule:

```
??0AIHarvestMachine@@QAE@PAVObject@@@Z +0x49: ??_7Rva0015F730TailDtor@@6B@:
    the name encodes 0x0015F730 but retail reads 0x01096650
```

The body nevertheless byte-checks 4/4 and the store is a one-line name swap
(`__identifier("...")`, the file's own style at lines 53-58), so this row is a
**checker false-reject**: `ENCODED_ADDRESS_RE` fires on a *vtable* name whose
embedded address is the class body's. `20261211-laneA-wave10-dir32-recorded-sites.md`
records the same finding from the tool side; it is not a source problem.

## Wall 2: `??_7Rva<addr>TailDtor` owners are one-slot macro tables

Rows 0x01097238, 0x0109B828, 0x010C9280 and friends own their address in the
record under a `VptrTailJumpDestructors.cpp` placeholder class
(`BFME_VPTR_TAIL_JUMP_DTOR(Rva0016ABA0TailDtor, ...)` and 84 more). Those classes
have **one** vtable slot; the classes the emitting TUs define have a full
interface. Referencing the placeholder would point a many-slot class's vptr at a
one-slot table retail owns for a different identity -- a naming regression the
byte gate cannot see, since DIR32 operands are masked.

The `novtable` + explicit-store stamp that closed six rows in earlier rounds
does **not** work here, and the failure is measured, not assumed: adding the
store statement to a TU whose ledger rows include `$L` funclets renumbers the
funclet group and the funclets stop holding their pins.

- 0x01097238, `Rva001812B0AIHordeMachineCtor.cpp`: `Functions: FAIL 4/9`,
  `$L851 does not hold this funclet and 8 bodies in the parent's group match it
  equally ($L861, $L860, ...)`.
- 0x010A4210, `GateOpenAndCloseBehaviorModuleDataCtorThunk.cpp`: `Functions: FAIL
  3/4`, `$L5654 bodylen=140 surviving=13/17 masked-equal=False`, plus a
  renumbered `?dup_00C0B4CD@@YAXXZ` pin.

Both were reverted. The stamp recipe is safe only in TUs with no funclet rows
(`ActiveBody_Constructor.cpp` was). The real close for this family is the lead
wave 10 named: recover the 85 placeholder identities, then `dir32_record.py
retire` each placeholder -- which is refused while the placeholder is still
spelled by a matched TU.

## Wall 3: `__identifier` resolves a decorated *data* name to its member

0x01340578 is `DX8Wrapper::CurrentCaps`; `vertmaterial.cpp` cannot name it (the
header declares it `protected:` and the file is free functions), so it declares
`extern BfmeVertexMaterialCaps *g_bfmeCaps1340578;`. Substituting
`#define g_bfmeCaps1340578 __identifier("?CurrentCaps@DX8Wrapper@@1PAVDX8Caps@@A")`
does **not** emit that symbol -- the compiler parses the decorated name:

```
vertmaterial.cpp(82) : error C2371: 'CurrentCaps' : redefinition; different basic types
vertmaterial.cpp(1005) : error C3861: 'protected: static DX8Caps *
    DX8Wrapper::CurrentCaps': identifier not found
```

`__identifier` of a `??_7...@@6B@` vtable name yields a raw symbol reference
(rows 51 and 11 above), but of a data member it yields the member, with its
access. Reverted. A free function can only reference that dword by editing the
shared header, which this lane may not do.

## Wall 4: the DX8 member rows disagree with the record through a view, not a spelling

0x01340100/0x01340564/0x01340600/0x01341150/0x01340EC0/0x0133F49C are emitted by
7 TUs each, and the emitters split by where their `DX8Wrapper` view comes from:

- `dxwrapper.cpp`, `DX8Wrapper_Apply_Default_State.cpp` include the repo's
  `dx8wrapper.h` (members in its `protected:` block at 579) and emit `@@1`.
- `W3DShrubBufferRva0071EEC0.cpp`, `W3DTreeBufferDrawTreesBfme.cpp` declare
  private local views and emit `@@0`.
- `W3DShaderManager.cpp`, `WaterShader007A6460.cpp`, `W3DWaterDraw.cpp`,
  `CloudTextureShaderSet.cpp`, `Rva0071A730.cpp`, `ShroudTextureShaderSet.cpp`,
  `RoadShaderPixelShader_init.cpp`, `SortingRendererInsertTriangles.cpp` emit
  `@@2`.

The record holds `@@0`/`@@1` (not `@@2`) for these addresses, so the `@@2` TUs
are the failing ones. `W3DShaderManager.cpp` is the one that matters: it emits
`@@2` while including the repo header whose members are protected, because it
wraps that include in an access override (lines 74-84, with the reason spelled
out at 64-73):

```c
#define private public
#define protected public
#include "dx8wrapper.h"
#undef private
#undef protected
```

The file needs it because `BFME_SET_TSS`/`BFME_SET_RS` cannot call DX8Wrapper's
own inline wrappers (MSVC 7.1 refuses them there). So the `@@2` spelling is a
deliberate workaround, and the row cannot be respelled from this side --
removing the override re-mangles every protected member declared later in the
file, which the file's own comment records as breaking ledger rows.

Header-bound in the same way: 0x013436B8
`?_QuadVertexLocationOrientationTable@PointGroupClass@@0PAY03VVector3@@A` is
declared `private:` in `pointgr.h:223` while the record holds `@@2`; the only
emitter is `pointgr.obj`, so the close is a header edit, which this lane may not
make.

## What was *not* attempted, and why

- 0x01083CFC and 0x01095704 stay operator corrections (wave 10's finding; the
  record's name there misidentifies a vtable as an `int` array and a
  PartitionFilter table as a particle class).
- 0x012F0054, 0x012F7020, 0x012F7024 are `$S`/`??_B` guards numbered from the
  TU's start; no source edit moves ours onto retail's number.
- 0x0107388B (`?TheNullChr@?1??str@?$StringBase@D@@...`) is emitted by 309 TUs.
- 0x012F0770 (`Rva012F0770Global.cpp`) is structurally wrong, not misspelled:
  the matched data row at that VA is 8 bytes with no ctor, and our TU's
  definition is a 12-byte class with a vptr whose initializer *is* the matched
  `_$E1` body, so renaming the datum breaks the byte match.
- 0x011283AC, 0x01126D84/0x01126DA0, 0x0112EB34, 0x01337A30 etc. carry 25-54
  recorded names each; no single reference can be an address's only name while
  the others stand.

## Leads

1. **The five closes above are the shape to look for**: a TU-local stand-in or a
   mis-sectioned member, where the recorded name is *already* a
   `dir32_addresses.csv` key. Grep the record for the address first; if it is
   empty (0x01096650) the row cannot close by respelling at all.
2. **`dir32_addresses.csv` and the baseline's "already recorded as" name are two
   different sets.** `awk -F, '$2=="0xRVA"' targets/game/reverse/dir32_addresses.csv`
   is the check that matters; `build.dir32_identities` is what the message quotes.
3. **The stamp recipe needs a funclet-free TU.** Check `functions.csv` for
   `?dup_` rows parented to the emitter before writing `__declspec(novtable)` +
   a store; if there are any, expect `Functions: FAIL n/m` on the funclet group.
4. **BattlePlanUpdate/AttributeModifierAuraUpdate/Porcupine/SupplyTruck rows are
   base-slot mismatches**, not spellings: our views store a primary table where
   retail stores a secondary one (`@@6B<Base>@@@`). They need the class's real
   base list, i.e. header adoption, which serialises the host.
