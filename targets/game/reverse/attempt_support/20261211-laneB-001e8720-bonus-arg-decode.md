# 0x001E8720 `Weapon::reloadWithBonus`: the 15-byte residue is one push-site

2026-12-11, model=deepseek-v4-1-flash-1017, lane `build/dispatch100/wave10/laneB-lifts.md`.
Bank: `targets/game/reverse/attempts/0x001e8720.cpp`. Re-probed: 371/371 B, 14 relocs,
15 non-relocation bytes, shape 0.983, 4 structural, first diff +0xF7.

Decoded at the instruction (retail RVA, VA = RVA + 0x400000):

```
  +00F7  retail  mov eax,[esp+0x18]      ; the WeaponBonus& argument
  +00FB  retail  mov ecx,[esi+4]         ; m_template, the receiver of the call
  +00FE  retail  push eax
         retail  call getClipReloadTime
  +00F7  ours    mov ecx,[esp+0x18]
  +00FB  ours    push ecx
  +00FE  ours    mov ecx,[esi+4]         ; receiver loaded only after the push
```

So retail materialises the receiver into ECX *before* pushing the argument and
keeps the argument pointer in EAX; ours pushes from ECX and then reloads the same
ECX with the receiver. The body is otherwise identical, and this is the only
remaining site.

Measured this session (new negative): hoisting the template into a local before
the ternary,

```cpp
const WeaponTemplate *tmpl = (const WeaponTemplate *)w->at04;
Real reloadTime = loadInstantly ? 0 : tmpl->getClipReloadTime(bonus);
```

is 370 B with 98 non-relocation bytes from +0x78 -- it also disturbs the earlier
`getRemainingAmmo`/status prologue, so the hoist is not the lever. The bank stays
the base; the open question is a spelling that makes MSVC load `[esi+4]` into
ECX before the argument push without moving the template pointer into a local.
