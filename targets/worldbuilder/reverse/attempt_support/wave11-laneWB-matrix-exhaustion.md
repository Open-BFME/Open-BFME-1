# Wave 11, lane WB-engine: the matrix family is measured out

Model `deepseek-v4-1-flash-1017`, handoff dated 2026-12-11. Read this before
opening a matrix lane again: the family has **no landable row left** under the
current verifier, and the two rows that remain are blocked by policy, not by
missing source. Everything below was measured this wave, not recalled.

## Census

The WorldBuilder image exports exactly 26 `Matrix4D` symbols and no other
matrix-family symbol at all (0 `Matrix3D`, 0 `Matrix3`, 0 `Quat`):

```sh
python3 - <<'EOF'
import json
ex = json.load(open('targets/worldbuilder/reverse/inventory.json'))['exports']
print(len([x for x in ex if 'Matrix' in x['name']]))   # 26
EOF
```

`targets/worldbuilder/reverse/functions.csv` holds 23 of them. The game target
holds all 26 (`matrix4d.cpp` 23 + `Matrix4DSetNative.cpp` 3; `rg Matrix4D
targets/game/reverse/exports.csv`). The game-side matrix3d/matrix3/matrix4/
matrix4x4 cluster is contiguous with padding-only gaps: no unclaimed Matrix3D
body exists between `0x8D6370` and `0x8D9C00`, and the 268 bytes after
`?Inverse@Matrix4D` in the game are `0xCC` padding.

So the lane's whole surface is three rows:

| row | name | RVA | size | export | status |
|---|---|---|---|---|---|
| 1 | `??0Matrix4D@@QAE@XZ` | `0x19881` | 3 | ord 278 | blocked: verifier extent rule |
| 2 | `?Set@Matrix4D@@QAEAAV1@ABVCoord3D@@M@Z` | `0x1D6B6` | 344 | ord 1311 | blocked: unexported callees |
| 3 | `??0Matrix4D@@QAE@ABVCoord3D@@M@Z` | `0x1EB79` | 344 | ord 276 | blocked: same body as 2 |

## Row 1: the verifier's INT3 rule, not the source

`??0Matrix4D@@QAE@XZ` is three bytes `8b c1 c3` (`mov eax,ecx / ret`) at
`0x19881`. It is correct and complete; identity is export ordinal 278, whose
route resolves to that RVA. `game/Libraries/Source/WWVegas/WWMath/matrix4d.cpp`
already defines it as `Matrix4D::Matrix4D() {}` and compiles to exactly those
three bytes.

`worldbuilder.py probe` refuses it:

```
worldbuilder: RVA 0x19881: extent lacks following INT3 boundary evidence; investigate extent explicitly
```

`target_verify._extent` requires `read_rva(rva + len(code), 1) == b"\xcc"`.
Here the byte at `0x19884` is `0x8b`: retail placed `?SetIdentity` immediately
after the ctor with no padding (the game image pads it, which is why the same
row lands there). No source spelling can make a 3-byte body followed by
non-INT3 pass. This row needs a verifier change (accept an adjacency boundary
when the following byte is the start of another verified row), which belongs to
the target-tooling lane, not to a matrix lane.

## Rows 2 and 3: one 344-byte body, twice

Both RVAs hold byte-identical bodies of 344 bytes (`ret 8`, then `0xCC` padding).
Only 7 bytes differ, all inside three `call rel32` displacements. Structure:

- `+0x00..+0x73` (115 bytes) an assertion preamble,
- `+0x73..+0x158` a Rodrigues axis-angle fill: `fld [ebp+0xc] / fsincos /
  fstp [ebp+8] / fstp [ebp-4]`, then the `fld1`/`fldz` literal fill, `mov
  eax,edi`, `ret 8`.

The assertion strings are independent identity witnesses and pin the source:

- file `z:\lotr\code\libraries\source\math\MathMatrix4D.h` (`0x10DC8E4`)
- line `0x148` = **328**
- expression `fabsf(c3dAxis.GetLengthSqrd() - 1.0f) < 0.001f` (`0x10DC920`)

So the WorldBuilder implementation lives in the header `MathMatrix4D.h` of the
`Math` library, names its axis parameter `c3dAxis`, and asserts unit length
there — which is exactly the `worldbuilder/Libraries/Source/Math/` family this
lane owns, not the game's `matrix4d.cpp`.

### The assert preamble, disassembled

```
call 0x406334              ; ecx = c3dAxis -> float  (Coord3D::GetLengthSqrd candidate)
fsub [0x10DC95C]           ; 1.0f
push ecx; push ecx; fstp qword [esp]; call 0xBE1F10   ; CRT fabs(double)
fcomp [0x10DC958]          ; 0.001f
test ah,5; jnp <skip>
push 0; call 0x52E0E0      ; assert guard, bool
mov ecx,[0x1446508]; call [eax+0x60]                 ; handler query, bool
mov ecx,[0x1446508]; push expr; push 328; push file; call [eax+0x64]
mov edx,[eax]; push 0; call [edx+0x44]               ; report
```

### Why it cannot land

`target_verify._relocate` resolves a type-20 call relocation either through
`known` (the target's exports plus already-landed row names) or through a
`ff 25` import thunk. `target_verify._identity` accepts only `export` or
`mfc:` evidence. The three callees are neither exports nor import thunks, so no
ledger row can ever name them, so `known` can never contain them. This is the
gap `docs/worldbuilder.md` already names ("support for independently witnessed
unexported callees"); it is a prerequisite, not a matrix task.

Two further prerequisites if that gap closes:

1. the `__FILE__` literal must byte-match `z:\lotr\code\libraries\source\math\MathMatrix4D.h`,
   so the TU needs `#line 328 "z:\\lotr\\code\\libraries\\source\\math\\MathMatrix4D.h"`
   before the assertion;
2. the absolute operand `[0x1446508]` needs a `targets/worldbuilder/reverse/data.csv`
   row whose witnesses are HIGHLOW sites `0x41D6F7` and `0x41D706`.

### The source shape to write when those unblock

Not the game's `matrix4d.cpp` body: that one carries the `static float
bfmeOne = 1.0f` twin and compiles at `engine-size` to 234 bytes with a
`_bfmeOne` relocation, while retail's tail is `fld1`/`fldz` literals. Write the
assert, keep the repo-precedent inline-asm `fld/fsincos/fstp/fstp` block (see
`game/Libraries/Source/WWVegas/WWMath/matrix4d.cpp` and
`identity_evidence/Matrix4D_Set_007E61C0.md`), and use clean `1.0f` literals.

## Measured compiler axis: `fsincos` is not a clean-C++ emission, at either profile

The game attempt log records 180+ shapes and 20 `sinf`/`cosf` spellings that
never emit `fsincos` (D9 FB) under the game profile. This wave measured the
WorldBuilder profiles too, with `target_verify._compile` on a scratch TU:

| profile | flags | `sinf`/`cosf` emission |
|---|---|---|
| `engine-size` | `-O1 -Gy -GR- -EHsc` | `call _sin` / `call _cos` |
| `engine-speed` | `-O2 -Gy -GR- -EHsc` | inline `fsin` / `fcos` |

Neither profile emits `fsincos`. Retail WorldBuilder's `fsincos` therefore
comes from the inline-asm block, exactly as in the game's `matrix4d.cpp` — not
from a compiler intrinsic. This closes the "try a size-optimized profile" axis
for every `fsincos` body in both targets; do not re-run it.

## What is left for the next agent

1. Row 1 is a one-line verifier change in `target_verify._extent` (adjacency
   boundary). Whoever owns the target-tooling lane should take it.
2. Rows 2 and 3 need unexported-callee support plus `0x52E0E0` and `0x406334`
   identifications. `0x406334` is strongly named `Coord3D::GetLengthSqrd` by
   the assertion literal itself, but its row would have to live in
   `MathCoord3D.cpp`, which is the coord lane's file.
3. Do not re-open the game matrix family: 26/26 exports matched, cluster
   contiguous, no dump-sourced matrix row anywhere
   (`rg -i 'matrix.*gen_(asm|small)' targets/game/reverse/functions.csv` is empty).
