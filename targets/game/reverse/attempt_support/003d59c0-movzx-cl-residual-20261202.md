# 0x003D59C0 — anonymous 39-byte body, blocked on a 3-byte MSVC codegen residual

Ledger row: `?d_003d59c0@@YAXXZ,,0x003D59C0,39,game/gen_asm/d_003d5070.asm,matched,gen-dump;bounds=high`
Also referenced by `?j_00044b6b@@YAXXZ` (5-byte ILT thunk, target = 0x003D59C0).

## Retail body (39 bytes, `ret 0x10`, leaf, no relocations)

```
8b442408   mov eax,[esp+8]     ; arg1 (flags owner)
8b480c     mov ecx,[eax+0xc]   ; bits
8bc1       mov eax,ecx
83e007     and eax,7           ; kind
740d       je  +0x1b
83f801     cmp eax,1
7408       je  +0x1b
b801000000 mov eax,1
c21000     ret 0x10
c1e912     shr ecx,0x12
0fb6c1     movzx eax,cl        ; <-- the residual
83e001     and eax,1
c21000     ret 0x10
```

Semantics are unambiguous:

```cpp
unsigned int __stdcall f(void *, const void *owner, void *, void *)
{
	unsigned int bits = *(const unsigned int *)((const char *)owner + 0x0c);
	unsigned int kind = bits & 7;
	if (kind == 0 || kind == 1) return (bits >> 0x12) & 1;
	return 1;
}
```

## Residual (why it is not landed)

`build/diag_*.obj` from that exact C++ is **36 bytes** and differs only by a
register swap plus a missing zero-extend:

```
8b442408 8b400c 8bc8 83e107 740d 83f901 7408 b801000000 c21000 c1e812 83e001 c21000
          ^^^^^^ ^^^^ ^^^^^ ^^^^^                                     ^^^^^^
```

i.e. MSVC 7.1 puts `bits` in `eax` / `kind` in `ecx` and **folds**
`(unsigned char)(bits>>0x12) & 1` down to a single `and`. Retail keeps `bits`
in `ecx` and materialises the byte (`movzx eax,cl`) before the `and`.

## Variants already compiled and measured (all 36 B unless noted)

- plain `if (kind == 0 || kind == 1) return (bits >> 0x12) & 1;`
- explicitly declared `unsigned char hi = (unsigned char)(bits >> 0x12); return hi & 1;`
- `(unsigned int)(unsigned char)((bits>>0x12)) & 1`, `% 2` on int, `& 1u`
- `& (unsigned char)1`, `& true`, `(ushort)(bits>>0x12) & 1`, `>> 0` no-op
- one-bit bitfield struct (`kind:3, pad:15, flag:1`) — same 36 B
- `switch (bits & 7) { case 0: case 1: … }` — 34 B, wrong branch shape
- `bool` return — 33 B (`mov al,1`)
- `const unsigned int *` arg + `o[3]` — same 36 B
- `static inline bit0(unsigned char)` helper — inlined away, 36 B
- `unsigned char` local marked `volatile` — 46 B, but **its first 20 bytes are
  byte-identical to retail** (`…b801000000 c21000`), proving the retail register
  allocation comes from the byte being materialised before the mask.
- `static_cast<unsigned char>(bits >> 0x12) % 2` — 48 B, also matches retail up to
  and including `c1e912 0fb6c1` (shr ecx,0x12 / movzx eax,cl), then diverges into
  the signed-remainder fixup `and eax,0x80000001; … and eax,1`.
- `(bits >> 16)` byte + `>> 2` — 39 B but tail is `shr eax,0x10; shr eax,2`.

## Where to look next

The exact retail tail is what MSVC 7.1 emits when the **unsigned byte value is
consumed by a wider operation it cannot fold** (see the two `movzx eax,cl`
variants above). The source almost certainly materialises the byte through a
construct with a second use or a signed/unsigned mismatch, e.g. `(char)`-typed
field, `% (char)2`, or a `Bool`-returning inline accessor whose body is not
visible to the folder. All shapes that keep the opaque fold reproduce the
36-byte version, so do **not** re-run the plain reconstruction — find a source
construct that forces the byte live across the mask.

No identity evidence exists for this body (no reference/donor match), so it is
not worth more than a bounded search.

## 2026-12-06

Unsigned consumption of the materialized byte folds the `movzx` away and also
loses the ECX allocation (36 bytes, 11 diffs, first at +5): `hi % 2u`,
`(unsigned)hi & 1u`, `unsigned full = hi; return full & 1u`, and
`int s = hi; return (unsigned)s & 1u`. `int s = (unsigned char)(bits >> 0x12);
return s % 2;` stays on the 48-byte signed-remainder tail (6 diffs, first at
+33), same as `% (unsigned char)2`. A dead `if (s < 0) return 0;` before that
modulo grows the body. The open construct is still one that keeps
`shr ecx,0x12; movzx eax,cl` and then emits `and eax,1` with no
`0x80000001` fixup.
