# Lane WB wave 11 — the FX-particle family diverges by profile, then runs out

Date: 2026-12-11. Model: deepseek-v4-1-flash-1017. Files owned:
`game/GameEngine/Source/GameClient/System/FXParticleSystem/fx_particle_system.cpp`
(20 rows already landed) and the divergent sources under
`worldbuilder/GameEngine/Source/GameClient/System/FXParticleSystem/`.

## What the family actually contains

Both ledgers were read, and every FX-particle export of the WorldBuilder image
was located by compiling its `game/` source under `--profile engine-size` and
comparing the emitted object body with the image at the export's resolved
`target_rva`. The measurement:

- 878 exports carry `FXParticleSystem` / `ParticleSystemTemplate` in the name.
- **34** of them satisfy the verifier's extent rule — a body that decodes
  completely, ends in `ret`/`jmp`, and is followed by `0xCC`. 21 were already
  landed (the 20 `fx_particle_system.cpp` rows plus `??4RandomAlphaKeyframe`);
  the remaining **13** are this lane's whole queue.
- The other 844 are packed at one-byte granularity (for example 0x0052E284 is a
  bare `ret` followed immediately by the next function's `mov eax, imm32`), so
  `_extent`'s `INT3` requirement can never be met there. This is not a body
  problem; it is a layout property of the editor's linker output.

## Why the `game/` sources cannot be reused

`tools/target_verify.py` owns the compiler flags, and `build.source_extra_flags`
refuses any `// cl:` token that is not `-I`. Of the 419 `game/` sources whose
ledger rows name the FX-particle tree, **400 refuse** the engine profiles
because their `// cl:` lines carry `/MD`, `/EHsc`, `/DNDEBUG`, `/O2`, `/Ob2` or
`/GX-`. 19 compile; after the 21 landed rows, none of them reproduces an open
target, which is why every row below is a `worldbuilder/` divergent unit.

## The pattern that works (8 rows landed this wave)

The divergence for the template family is *profile-only*: the game target builds
at `-O2` and the editor at `-O1`, and the same source produces a different
null-check idiom. Retail holds `neg/sbb/and`; the `-O2` game body holds
`test/jz`. Three source-level levers were needed to make a `worldbuilder/` unit
pass, all of them measured:

1. **Fit the unit's definitions to the claim.** `_check_definitions` runs for
   `worldbuilder/` sources only and requires authored `PROC`s to be exactly the
   claimed set, so a unit may not pull in a base destructor. The game-side twins
   derive from `ModuleTemplate` and `CategoryModuleInfo<N>` and emit three extra
   bodies; declaring the specialisation with no bases and writing the vtable
   stores out against retail's *exported* vtable data leaves one `PROC`.
   `__declspec(novtable)` suppresses the compiler's own stores.
2. **`volatile` for store order.** Without it, `-O1` hoists the most-derived
   vtable pair ahead of the bool stores in `??0?$CategoryModuleTemplate@$07@@QAE@XZ`
   and the 31-byte body comes out reordered.
3. **A bit-pattern zero for the `and` idiom.** `x = 0.0f` on a float member
   compiles to `fldz`/`fstp`; `*(unsigned int *)&x = 0` compiles to
   `and dword ptr [eax + off], 0`, which is one byte shorter and is what both
   keyframe constructors hold.

Template-name spelling, confirming the game-side notes: an explicit
specialisation's non-type argument mangles as `$0<arg-1>`, so `$0A@` is written
`<0>` and `$07` is written `<8>`.

## Landed this wave

| row | RVA | bytes |
| --- | --- | --- |
| `??1?$CategoryModuleTemplateBase@$0A@@…@@UAE@XZ` | 0x0035FF9 | 24 |
| `??1?$CategoryModuleTemplate@$0A@@…@@UAE@XZ` | 0x00360D7 | 24 |
| `??1?$CategoryModuleTemplateBase@$07@…@@UAE@XZ` | 0x0036C8C | 24 |
| `??1?$CategoryModuleTemplate@$07@…@@UAE@XZ` | 0x0036D6F | 24 |
| `??0?$CategoryModuleTemplate@$07@…@@QAE@XZ` | 0x0036D49 | 31 |
| `??4?$CategoryModuleTemplate@$07@…@@QAEAAV01@ABV01@@Z` | 0x003517C | 27 |
| `??0Keyframe@FXParticleSystem@@QAE@XZ` | 0x0034FF4 | 11 |
| `??0RGBColorKeyframe@FXParticleSystem@@QAE@XZ` | 0x0035018 | 21 |

## The five that did not land

### `??0?$CategoryModuleTemplate@$07@…@@QAE@ABV01@@Z`, 0x0036D8D, 52 B — partial, one instruction displaced

The reconstruction is complete and probes to 52 bytes that differ from retail
only in where `pop edi` lands: retail restores `edi` after the `+8` word store
and before the first vtable store, `-O1` schedules the `mov dword ptr [esi], vt`
into that gap. Six source shapes were measured (`ternary` versus `if/else`
versus a named temporary, `volatile` members, `void *` versus `unsigned int`
members, member-init versus body assignment) and every one reproduces the same
misplacement; `if/else` instead switches the whole null check to `test/jz` and
lengthens the body to 58 B. The working candidate:

```cpp
extern "C" const char __identifier("??_7?$CategoryModuleTemplate@$07@FXParticleSystem@@6BModuleTemplate@1@@")[];
extern "C" const char __identifier("??_7?$CategoryModuleTemplate@$07@FXParticleSystem@@6B?$CategoryModuleInfo@$07@1@@")[];
// CategoryModuleTemplateBase<N> declared with the copy ctor that
// 0x0036CAA already lands; the derived class is __declspec(novtable).
template <int N>
CategoryModuleTemplate<N>::CategoryModuleTemplate(const CategoryModuleTemplate &that)
	: CategoryModuleTemplateBase<N>(that)
{
	const CategoryModuleTemplate *o = &that;
	const unsigned short *p = o ? (const unsigned short *)((const char *)o + 8) : 0;
	*(volatile unsigned short *)((char *)this + 8) = *p;
	((volatile unsigned int *)this)[0] = (unsigned int)__identifier("??_7?$CategoryModuleTemplate@$07@FXParticleSystem@@6BModuleTemplate@1@@");
	((volatile unsigned int *)this)[1] = (unsigned int)__identifier("??_7?$CategoryModuleTemplate@$07@FXParticleSystem@@6B?$CategoryModuleInfo@$07@1@@");
}
```

The emitted body is `56578b7c240c578bf1e8<rel32>8bc783c708f7d81bc023c7668b0066894608c706<vt0>5fc74604<vt4>8bc65ec20400`;
retail puts the `5f` two bytes earlier. A shape that lets the *compiler* emit
the vtable pair (which is where the pop lands correctly) is not usable: including
`fx_particle_system.h` pulls in six extra `PROC`s (both base destructors, three
`??_G` scalars and the class destructor) and the definition check refuses it.

### Four rows blocked on unverified callees outside this family

Each of these has a reconstruction in reach; each stops at `_relocate`'s kind-20
rule, which accepts a call target only when it is an image export, an IAT thunk,
or a **landed ledger row**.

| row | RVA | bytes | unresolved call targets |
| --- | --- | --- | --- |
| `??0RandomAlphaKeyframe@…@@QAE@XZ` | 0x0035049 | 44 | 0x003844D2 (`GameClientRandomVariable`, `56 8b f1 83 3e 00 75 65`) |
| `??1ParticleSystemInfo@…@@UAE@XZ` | 0x0039FDD | 75 | 0x007E1FF8 (EH prolog), 0x0012C400 ×3 (AsciiString release) |
| `??0ParticleSystemInfo@…@@QAE@ABV01@@Z` | 0x003A03A | 293 | 0x007E1FF8, 0x0012C6D0 ×3 |
| `??4ParticleSystemInfo@…@@QAE@AAV01@ABV01@@Z` | 0x00351C1 | 236 | 0x0012C7F0 ×3 |

0x0039FDD is an SEH-framed destructor and is the cheapest of the four: retail is
`mov eax, 0x010716E7; call __EH_prolog` then three `lea ecx, [esi + 0x78/0x68/0x10];
call 0x0012C400` with the EH state descending 2→1→0, `mov dword ptr [esi], 0x010DC2FC`,
`pop esi`, `mov fs:[0], ecx`, `leave`, `ret`. The game target's twin,
`ParticleSystemInfoDestructorThunk.cpp`, reaches the same shape through
`/alternatename` aliases that the editor target cannot use.

StringBase and `GameClientRandomVariable` are not this lane's files, so the
unblock is another lane's: land any of 0x0012C400, 0x0012C6D0, 0x0012C7F0,
0x007E1FF8 or 0x003844D2 in the WorldBuilder ledger and all four rows above
become verifiable in one pass, with the bodies already known from their `game/`
twins. Note that wave 11's other WB lane independently recorded
`game_client_random_variable.cpp` as an emission wall, which is consistent with
0x003844D2 staying unresolved.

## Reusable instrument

The locating script is not tracked; it is four lines of `target_verify._compile`
plus `build._object_layout` over a source list, comparing each exported symbol's
object body with `target.read_rva(export_target_rva, len(body))` while skipping
the object's relocation slots. Two traps it documents: `candidates.json`'s
`target_rva` must still be passed through `target.follow_ilt`, and the image byte
after the body must be `0xCC` before a row is worth reconstructing.
