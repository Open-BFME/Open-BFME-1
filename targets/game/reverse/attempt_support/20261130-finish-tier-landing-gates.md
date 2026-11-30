# Finish tier: the six probe-EXACT stashes and what actually gates each one

Measured 2026-11-30 (squad15, model deepseek-v4-1-flash, Wine 11 + VC7.1, BUILD_POOL=2)
at origin/master 43ee76618d. `tools/finish_measure.py` re-measured every banked
stash scoring >= 0.90 with the compiler; of 119 measured, exactly six are
byte-EXACT (0 non-relocation diffs). Each is listed with the ONE thing that still
refuses it, so the next worker starts at the gate instead of the source.

| stash | body | size | measured | the single remaining gate |
|---|---|---|---|---|
| `0x0035df10.cpp` | `?parse@Rva0035DF10ScriptParser@@QAE_NAAVDataChunkInput@@PAUDataChunkInfo@@@Z` (vtable 0x010E84E4 +1, ILT 0x00004539) | 227 | EXACT 227/227 | `add_match` byte gate: unresolved `?rvaUniqueName0035a2a0@@...` — see below, it is NOT a pin away |
| `0x0035dd40.cpp` | `?parse@Rva0035DD40GroupParser@@...` | 363 | EXACT 363/363 | same private helper family (`rvaUniqueName0035a060`, 0x0035A060) |
| `0x003492a0.cpp` | `??1ScriptEngine@@UAE@XZ` | 928 | EXACT 928/928 | data row 0x012F0754 must become file-static in this TU (`data-row-linkage`) |
| `0x006adae0.cpp` | `?helper@Rva006AE610@@AAEXHPAX@Z` | 458 | EXACT 458/458 | needs 0x0069D620 (13 B off) in-TU and 0x0069DBE0 re-homed |
| `0x001fb5d0.cpp` | `??0FireWeaponWhenDamagedBehavior@@QAE@PAVThing@@PBVModuleData@@@Z` | 652 | EXACT 652/652 | five secondary vtables recorded as `??_7MobMemberSlavedUpdate@@6B<base>@@@`; `dir32_record retire` has no route for a secondary table |
| `0x00077a90.cpp` | `?grow@Rva00077a90@@QAEXPAUInputArg@@@Z` | 373 | EXACT 373/373 | body needs inline asm (two retail marker blocks); `/Od /Ob0` bank |

## 0x0035DF10 is refused by the byte gate itself, and a pin cannot fix it

Reproduced at HEAD: `add_match.py` on the EXACT 227-byte body fails with

```
unresolved call(s): ?rvaUniqueName0035a2a0@@YAXPAVRva0035A220Owner@@PAVAsciiString@@@Z
  (add to targets/game/reverse/symbols.csv)
```

Retail's call site is `+002f mov ecx,[esi+0xc] / +0032 mov [esp+0x18],0 /
+003a call 0x75a2a0 / +003f mov ecx,[esi+0xc] / +0042 add esp,4`: the owner rides
in ECX, one `AsciiString*` rides on the stack, and the CALLER cleans it. That is
a compiler-private convention, so the caller reproduces it only while the helper
is a visible `static __declspec(noinline)` definition in the same TU
(`docs/shape_levers.md` "Compiler-private ABI"). Consequence, measured:

* the TU must therefore *emit* a body for 0x0035A2A0, and the bank's helper is
  350/350 B but 68 non-relocation bytes off (shape 0.958/7, first at +59:
  retail keeps `suffix` in EAX and `name` in ECX at the loop top, the bank keeps
  them in ECX/EDX);
* pinning the address-derived name at 0x0035A2A0 instead would make the linked
  image carry that 68-byte-different body where `game/gen_asm` already places
  retail's exact bytes — a duplicate/wrong body, not a repair.

So the caller lands only after the helper lands. The helper is a documented
two-attractor wall (see `0x0035a2a0-20261106-unique-name-helper.md`, ~200 measured
variants): the *argument form* `format("%s %d", name.str(), ++suffix)` reproduces
retail's loop top exactly but drops the owner out of EBX into ESI; every spelling
that keeps the owner in EBX pushes `text` before `suffix`. Re-measured here
(14 relocs, 350/350, 68 diffs) — unchanged, no new lever.

## Repair routes that are measured shut (do not retry these)

1. **A new pin at an ICF-folded ILT.** `tools/ilt_oracle.py check NAME 0x000292A3`
   returns `CONTRADICTED p_false=5.22e-04` for *every* spelling tried —
   `??0ST_RootBase@@...`, `??0AnimalAIUpdateBase@@...`, `??0SupplyTruckAIUpdate@@...`
   — because the folded thunk sits outside every slot window of its target. The
   nine pins already there survive only as baseline debt. `ilt_guard` (pre-commit)
   refuses any *new* contradicted pin, so a repair that needs one is closed:
   * the SupplyTruckAIUpdate ctor unit's `AnimalAIUpdateBase` -> `ST_RootBase`
     class-view rename (dir32 0x010C8FE8, recorded as
     `??_7SupplyTruckAIUpdate@@6BST_RootBase@@@`) makes DIR32 and Body guard pass
     (8 references OK, 0 baselined) but then `??0ST_RootBase@@QAE@PAVThing@@PBVModuleData@@@Z`
     is unresolved and cannot be pinned. Reverted; the debt stays.
   * the same reason closes `0x00269C50`'s second recorded lever ("an
     address-derived name at ILT 0x0001F505").
2. **A secondary vtable cannot be retired.** `dir32_record_guard` proves ownership
   for primary `??_7C@@6B@` tables only; that is why the five
   `??_7MobMemberSlavedUpdate@@6B<base>@@@` names at 0x010A3F04/3E40/3E34/3DE8/3DD4
   still block `??0FireWeaponWhenDamagedBehavior` (652 B, EXACT) four months of
   attempts later. The recorded data-block route is a `false-reject
   dir32-recorded-name-precedence`; do not retry it another way.
3. **A class name cannot encode two folded addresses.** The `the name encodes
   0xXXXX but retail reads 0xYYYY` family (16 rows) is one class emitted at two
   different addresses (e.g. `??1Rva006967A0` at 0x004046F6 and `??0Rva006967A0`
   at 0x00431EDF); a single rename satisfies one row and breaks the other.

## What did move

* `0x00269C50`'s first recorded lever is now CLOSED, not unspent:
  `?aboutToDoSpecialPower@SpecialPowerModule@@IAEXPBVCoord3D@@@Z` is a matched row
  at 0x00268CB0 and ILT 0x00046C13 carries `?invoke@Rva00268CB0@@QAEXPAVObject@@@Z`.
  The bank re-measures at 1073/1073 B, 23 non-relocation diffs, shape 0.997; the
  residue needs opposite rotation corrections at +0xc7 and +0x181, so it is now
  compiler-internal. Update the stash header when touching it.
* `tools/land_ambiguous.py` landed 0 of 18 exact-ambiguous copies (all 18 have no
  `??_C@` string anchor).
* The named tier has 195/197 reloc-named candidates already landed; the two that
  remain are 18655 B and 12233 B dumps.

## Resume order for the next worker

1. 0x0035A2A0/0x0035A060 helper (350 B each) — still the only key to 1290 B
   (0x35A060 + 0x35A2A0 + 0x35DD40 + 0x35DF10). New idea worth one probe: the
   *latch* block at +0045 reloads `suffix` from `[esp+0x18]`, which means the
   suffix local is address-taken or re-read; try a spelling where the increment
   writes a named `int` that is also read after the loop.
2. 0x003492A0 (928 B) — one data-row move + ~10 member-dtor pins.
3. 0x006ADAE0 (458 B) — 0x0069D620 in TÜ (13 B) plus the 0x0069DBE0 re-home.
