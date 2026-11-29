# 0x001E8720 ?reloadWithBonus@Weapon@@IAEXPBVObject@@ABVWeaponBonus@@_N@Z (371 B)

Independent reconstruction from the BFME 2 donor
(`inputs/reference/open-bfme-2/Code/GameEngine/Source/GameLogic/Object/WeaponReloadWithBonus.cpp`)
plus the callee set, built standalone with `/DNDEBUG /MD /EHsc`:

* reaches **366/371 B, shape 0.933, 9 structural differences** (measured with
  `tools/probe.py`), i.e. *worse* than the existing stash
  `targets/game/reverse/attempts/0x001e8720.cpp` (0.9596, 2026-10-03).  Bank the
  older stash, not this one.
* the reconstruction is not stored; it is 60 lines and reproducible from this note:
  the source shape is exactly the BFME 2 body plus the retail-only early-out
  `if (clipSize > 0 && getRemainingAmmo() == clipSize && !reloadShared(sourceObj)) return;`
  and the `for (slot = 0; slot < 4; slot++)` sharing loop.

## The blocking shape (new information)

Both inlined provider lookups in retail materialise a *select*:

```
+0036 3b c7              cmp ecx, edi          ; findObjectByID result
+0038 74 08              je  +0x8
+003a 8b 88 fc 01 00 00  mov ecx, [eax+0x1fc]
+0040 eb 02              jmp +0x2
+0042 33 c9              xor ecx, ecx
+0044 3b cf              cmp ecx, edi          ; provider null test
```

Every C++ spelling of `Provider *p = source ? *(Provider **)((char *)source + 0x1fc) : NULL;`
followed by `if (p) ...` that was tried here — plain ternary, `T *const`, an
`__forceinline` helper returning the select, and a split `if (source) p = ...;` —
is folded by VC7.1 into a single `cmp/je <join>` with **no** materialised select,
because the pointer's only use is the immediately following null test (6 bytes
short, which then cascades into 11 relocation-operand drifts).

Next levers, in order:
1. give the selected pointer a **second live use** so the fold is illegal;
2. recover the real accessor (`Object+0x1fc` is a provider whose vtable slot
   `+0x100` is queried with `&m_template->[0x4e8]`) and call it as a real member —
   an out-of-line accessor cannot be folded into the caller's branch.
3. `reloadTime`: retail `fild reloadTime; fild curFrame; faddp st(1)` (both
   operands forced through `(Real)`); `(int)((float)reloadTime + (float)curFrame)`
   still lets the compiler use `fiadd [esp+0x1c]`.
4. The slot loop: retail hoists `cmp [eax+0x10], ebp` **above** the
   `setPossibleNextShotFrame` store; separate `setStatus` + `setPossibleNextShotFrame`
   statements emit them in the opposite order and add a stray `jmp / lea ecx,[ecx]`.
