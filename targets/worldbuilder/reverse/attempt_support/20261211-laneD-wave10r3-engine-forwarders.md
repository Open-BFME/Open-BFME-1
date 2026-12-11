# Lane D wave 10 round 3 — the engine forwarders, and what still walls them

Date: 2026-12-11. Model: deepseek-v4-1-flash-1017. Sources grown:
`worldbuilder/Libraries/Source/string/StringBase.cpp`,
`worldbuilder/Libraries/Source/Math/MathCoord3D.cpp`,
`worldbuilder/Libraries/Source/Math/MathRegion3D.cpp`,
`worldbuilder/Libraries/Source/WWVegas/WWLib/unicode_string.cpp`, and a new
`worldbuilder/Libraries/Source/WWVegas/WWLib/ascii_string.cpp`.
Engine ledger 141 rows / 6,491 B → 161 / 6,947 B (20 rows, one commit each).

Round 2's note `20261211-laneD-wave10r2-shadow-tu-vein.md` holds the method (a
target-owned TU whose `// cl:` line carries only `-I` flags, one body per row
because `_check_definitions` requires the compile's authored PROC set to equal
the claimed set exactly). This note records what that method does and does not
reach now.

## The twenty rows

| row | RVA | size | source |
| --- | --- | --- | --- |
| `??4UnicodeString@@QAEAAV0@PBG@Z` | 0x1EB23 | 18 | `unicode_string.cpp` |
| `??YUnicodeString@@QAEAAV0@PBG@Z` | 0x1EB39 | 18 | `unicode_string.cpp` |
| `??YUnicodeString@@QAEAAV0@ABV0@@Z` | 0x1FD35 | 18 | `unicode_string.cpp` |
| `??0UnicodeString@@QAE@ABV0@@Z` | 0x1EAA6 | 18 | `unicode_string.cpp` |
| `??4UnicodeString@@QAEAAV0@ABV0@@Z` | 0x1CCC4 | 18 | `unicode_string.cpp` |
| `?zero@Coord3D@@QAEXXZ` | 0x156C9 | 15 | `MathCoord3D.cpp` |
| `??4Coord3D@@QAEAAV0@ABV0@@Z` | 0x15DDD | 18 | `MathCoord3D.cpp` |
| `??4Coord3DBase@@QAEAAU0@ABU0@@Z` | 0x14F3B | 18 | `MathCoord3D.cpp` |
| `?zero@Region3D@@QAEXXZ` | 0x1B48E | 30 | `MathRegion3D.cpp` |
| `??4IRegion2D@@QAEAAU0@ABU0@@Z` | 0x1B039 | 19 | `MathRegion3D.cpp` |
| `??4AsciiString@@QAEAAV0@PBD@Z` | 0x1E9B5 | 18 | `ascii_string.cpp` |
| `??YAsciiString@@QAEAAV0@PBD@Z` | 0x1E9CB | 18 | `ascii_string.cpp` |
| `??YAsciiString@@QAEAAV0@ABV0@@Z` | 0x1FCC0 | 18 | `ascii_string.cpp` |
| `?set@?$StringBase@D@@QAEXPBD@Z` | 0x1E433 | 37 | `StringBase.cpp` |
| `?set@?$StringBase@G@@QAEXPBG@Z` | 0x1E48F | 38 | `StringBase.cpp` |
| `?concat@?$StringBase@D@@QAEXPBD@Z` | 0x1E461 | 37 | `StringBase.cpp` |
| `?concat@?$StringBase@G@@QAEXPBG@Z` | 0x1E4BE | 38 | `StringBase.cpp` |
| `??$?8D@@YA_NABV?$StringBase@D@@0@Z` | 0x1FDD3 | 19 | `StringBase.cpp` |
| `??$?9D@@YA_NABV?$StringBase@D@@0@Z` | 0x30794 | 20 | `StringBase.cpp` |
| `??$?MD@@YA_NABV?$StringBase@D@@0@Z` | 0x1FE43 | 23 | `StringBase.cpp` |

## Two levers that opened ten of the twenty

**1. A named block type reproduces retail's `movsd` block copy.** Retail copies
a 12- or 16-byte POD aggregate with `push esi; mov esi,[esp+8]; push edi; mov
eax,ecx; mov edi,eax; movsd ...; pop edi; pop esi; ret 4`. Writing the member
stores one by one (`x = that.x; y = that.y; z = that.z;`) compiles to 25 bytes
of `movss`, not 18. Assigning through a same-sized named block
(`*(Coord3DBlock *)this = *(const Coord3DBlock *)&that;`) reproduces retail
exactly, and the same shape landed the 16-byte `IRegion2D` copy at 0x1B039 four
`movsd` wide. See `docs/shape_levers.md`.

**2. A member of a class template is rowed by explicit specialization, not by a
shared helper.** `StringBase<T>::set(const T *)` and `concat(const T *)` call a
`stringLength` helper in the game TU. In a target-owned TU that helper becomes an
authored PROC (`?stringLength@@YAHPBD@Z`, or `??$stringLength@D@@…` as a
template), which is not an export, so no row can claim it and
`_check_definitions` refuses the row. `static`, `__forceinline` and a template
specialization of the helper all still emit it. What works: specialize the
member (`template <> void StringBase<char>::set(const char *str) { set(str,
str ? (int)strlen(str) : 0); }`) so the length is taken inline, exactly as retail
does (`test str; push str; call strlen/stub; xor eax,eax`), and drop the
`template void StringBase<char>::set(const char *);` instantiation line.

## Walls measured this round, with numbers

**1. `?format@?$StringBase@D@@QAAXPBDZZ` (0x12D720) is one byte short, 19 vs 20.**
Retail is `mov ecx,[esp+8]; lea eax,[esp+0xc]; push eax; push ecx;
mov ecx,[esp+0xc]; call format_va; ret` — it materialises `fmt` in a register
*before* the `lea`, then pushes the register (`51`) instead of re-reading the
slot (`ff 74 24 0c`). Ours (`8b4c2404 8d44240c 50 ff74240c e8 c3`) loads `this`
into ecx first. Tried and measured identical (19 B each): the plain
`format_va(fmt, (char *)(&fmt + 1))`, a `const char *f = fmt;` local, a
`char *args = (char *)(&fmt + 1); format_va(fmt, args);` local, and the same
two-local order. The wide twin at 0x12D980 has the identical 20-byte shape, so
it fails the same way. Not a lane decision: the lever is argument-load ordering,
which this compiler releases only from a source shape not yet found.

**2. `?format@UnicodeString@@QAAXV1@ZZ` (0x12DBD0) is 99 in retail, 68 here,
because the destructor is not inline in the shared header.** Retail closes with
a real SEH frame (`mov eax,fs:[0]; push -1; push 0x107c118; …`), calls
`?peek@?$StringBase@G@@ABEPAGXZ` for the by-value argument, then destroys it with
an *inlined* `releaseBuffer` call at 0x12DC20 and the `mov [esp+8],-1` state
store. Our `unicode_string.h` declares `~UnicodeString();` out of line, so the
same source calls the destructor's COMDAT instead of expanding it and the unwind
frame disappears. Reproducing it needs the destructor inlined in the header —
a shared-header edit, i.e. a full gate and a class-contract decision, not a
body. `?translate@UnicodeString` (0x12DC40, 55 B) has the same dependency plus a
call to the private `?peek@?$StringBase@D@@ABEPADXZ` (`&m_data->data[0]` and
`peek()` are not interchangeable: retail's source calls `peek`, and the null
guard `cmp dword [ecx],0` is emitted separately).

**3. Bodies with no INT3 boundary cannot be rowed at all, whatever they measure.**
`target_verify._extent` requires the byte after the extent to be `0xCC`, and the
editor packs several of these bodies back to back:

- `??1UnicodeString@@QAE@XZ` (0x1EB4F) is a 5-byte `jmp releaseBuffer`, followed
  immediately by `push ebp` (`55`), not INT3. Round 2's note lists it as open;
  it is not landable.
- `??0UnicodeString@@QAE@XZ` (0x1EAA0) is 6 bytes (`mov eax,ecx; and dword
  [eax],0; ret`) followed by the next body at 0x1EAA6.
- `??0AsciiString@@QAE@XZ` (0x1E932) is 6 bytes followed by 0x1E938.
- `?validate@?$StringBase@D@@ABEXXZ` (0x1CA87) is a bare `ret`; its wide twin at
  0x1CA88 is 1 byte followed by a different body (`8b 44 24 04 83 c0 08 c3`).
  A linear sweep that stops at the first `ret`/`jmp` *followed by* INT3 reports
  10 and 9 bytes for these and is wrong — reject any extent that contains an
  earlier `ret`/`jmp`.

**4. AsciiString's and UnicodeString's constructors stop on an instantiated base
destructor, not on shape.** `??0AsciiString@@QAE@PBDH@Z` (0x1E964, 22 B) probes
byte-exact from `: StringBase<char>(str, len)`, and `land` then refuses the TU
with `unclaimed target definitions: ??1?$StringBase@D@@AAE@XZ,
?validate@?$StringBase@D@@ABEXXZ`: the base construction's unwind path
instantiates the inline base destructor and its inline `validate`, and both are
unrowable under wall 3. Round 2's wall 6, reached from the constructor side.

**5. Five cast-to-`` this `` constructor rows read an unwitnessed .data zero
pool.** `??0Coord3D@@QAE@XZ` (0x1FC5), `??0Coord2D@@QAE@XZ` (0x15E3E),
`??0Region2D@@QAE@XZ` (0x1A380), `??0ICoord2D@@QAE@XZ` (0x1AA54) and
`??0ICoord3D@@QAE@XZ` (0x1B050) all load a dword from 0x10FE3B8 or 0x10FE3B0 and
store it to +0, +4 (and +8) instead of the `fldz/fstp` shape the landed
`zero()`/`SetZero` rows use. Those two addresses are outside every section in
the image's section table (`.data` ends at 0x1083CC4), so no data row can
witness them as written; the sources also spell the initialisation as
`fldz`, which is the other shape.

**6. `??0Region3D@@QAE@XZ` (0x1B856) and `??0IRegion3D@@QAE@XZ` (0x1BBB5) call
two sub-object constructors** (`??0Coord3D@@QAE@XZ` / `??0ICoord3D@@QAE@XZ`,
exported, so the relocations are fine) but the members these headers declare are
six loose floats/ints, not the two sub-objects retail constructs. Making the
call appear needs `new (this) Coord3D()` in the body, which is not what the
retail source said, so these stay banked rather than guessed.

## What is left, and how to enumerate it

170 open engine exports survive the strict extent filter this round. The
enumeration that produced them (rebuild it in the next scratch `build/`):

1. join the editor's non-forwarder exports with the game ledger's `matched`
   rows, dropping names already in `targets/worldbuilder/reverse/functions.csv`;
2. for each, `follow_ilt(entry)` and search the smallest `n` with
   `image[rva+n] == 0xCC` such that `[rva, rva+n)` decodes fully, ends in
   `ret`/`jmp`, contains **no earlier `ret`/`jmp`**, and every immediate branch
   target is inside the extent;
3. keep the bodies whose only memory operands are `[esp+N]`/`[ecx+N]`/`[eax+N]`
   and whose calls all resolve to exports — that set is where an 18-to-38-byte
   forwarder lands in one attempt.

The biggest remaining block is still `Xfer::operator==` (8 rows at 45 against our
44) and the 23 `StringBase` name getters behind the `length`-at-+8 layout wall;
both remain decisions for a class-contract/profile pass, not a body. `Trig.cpp`'s
`?Sin`/`?Cos`/`?Tan`/`?ACos`/`?ASin` still resolve through the static CRT's
`__CI*` helpers, and `?deg2rad`/`?rad2deg` still need the two `__real@` dwords
that the HIGHLOW table does not witness.
