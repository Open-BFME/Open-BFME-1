# D3DX9 (Summer 2003) COMDATs that no ledger row covered

Scope: the gaps left between matched rows in the statically linked D3DX region,
RVA 0x009F9B82-0x00AD5401. `tools/carve_unclaimed.py` does not serve them: they
are shorter than its 32-byte floor or have no `int3` padding, because the
archive's code sections are 1-byte aligned.

## Method

Source of truth: `inputs/vendor/d3dx9/d3dx9.lib`, whose members are the original
COFF objects. Every code section of all 228 members was parsed (6,002 sections).

1. Anchors. A ledger row attached to the archive (`member=` in its notes) is an
   anchor when exactly one section of that member carries the row's symbol and
   reproduces retail there. 2,454 rows qualify, and all of them keep the
   member's section order, so the linker laid each member out in that order.
2. Candidates. For a gap, only sections of the bounding member that lie strictly
   between the two bounding anchors are considered.
3. Bytes. A candidate must equal retail outside its relocation fields.
4. Relocations. Each DIR32/REL32 field is resolved with its own addend and must
   reach the address the ledger, `symbols.csv` or `dir32_addresses.csv` records
   for that symbol. For `?g_D3DXFastTable@@3UD3DXFASTTABLE@@A` (0x012DBDF8)
   this makes the table cell part of the identity.

A section's own size supplies the complete extent; no end was guessed from a
neighbouring `ret`. Where several identical sections survive, the gap order
assigns them only if the number of bodies equals the number of candidates;
otherwise the body is left unclaimed.

## Names

Each C++ definition keeps an address-qualified name (`Rva<address>...`), and the
tables below give the archive symbol it reproduces. Defining the archive symbol
itself makes a second strong definition next to `d3dx9.lib`: the 20 `init_D3DX*`
units under `GameEngineDevice/Source/W3DDevice/` do so and all 20 stand in
`link_queue.csv` as `duplicates`, while every address-qualified unit in
`game/Libraries/Source/D3DX9/` links.

The C++ is a reconstruction: the symbol, extent, calling convention and cell
offsets are facts from the archive and retail; parameter and member names are
descriptive.

## d3dxmath.obj dispatch initializers

Each cell of the table first holds its `init_` body. All twelve are
`push 1 / call _D3DXCpuOptimizations@4 (0x00A27656) / jmp [cell]`, 13 bytes.
Source: `game/Libraries/Source/D3DX9/D3DXMathDispatchInits.cpp`, in
the shape of the twenty siblings already matched there (`D3DX*Init.cpp`).

| RVA | section | symbol | cell |
| --- | ---: | --- | --- |
| 0x009F9D21 | 23 | `init_D3DXVec2Normalize` | +0xB8 |
| 0x009FA655 | 187 | `init_D3DXVec4Cross` | +0x40 |
| 0x009FA758 | 193 | `init_D3DXVec4Normalize` | +0x20 |
| 0x009FB086 | 259 | `init_D3DXMatrixMultiplyTranspose` | +0x10 |
| 0x009FC8E9 | 393 | `init_D3DXMatrixShadow` | +0x6C |
| 0x009FC8FC | 397 | `init_D3DXMatrixReflect` | +0x70 |
| 0x009FC90F | 401 | `init_D3DXQuaternionToAxisAngle` | +0x5C |
| 0x009FC957 | 407 | `init_D3DXQuaternionRotationMatrix` | +0x60 |
| 0x009FCCD6 | 433 | `init_D3DXQuaternionNormalize` | +0x50 |
| 0x009FD2B8 | 487 | `init_D3DXPlaneIntersectLine` | +0x58 |
| 0x009FD3B8 | 499 | `init_D3DXPlaneFromPoints` | +0x34 |
| 0x009FD46D | 505 | `init_D3DXPlaneTransform` | +0x88 |

## d3dxmath.obj scalar and four-float helpers

Inline functions of `d3dx9math.inl` that d3dxmath.obj emitted out of line; no
relocations except `acosf`, whose REL32 reaches `__CIacos` (0x009F7256).
Sources: `D3DXMathFloat4Helpers.cpp`, and `Rva009F9F92.cpp` for `acosf`.

| RVA | bytes | section | archive symbol |
| --- | ---: | ---: | --- |
| 0x009F9F86 | 12 | 63 | `_acosf@4` |
| 0x009FAEE9 | 32 | 239 | `??0D3DXQUATERNION@@QAE@MMMM@Z` |
| 0x009FAF55 | 44 | 245 | `??HD3DXQUATERNION@@QBE?AU0@ABU0@@Z` |
| 0x009FAF8E | 44 | 249 | `??GD3DXQUATERNION@@QBE?AU0@ABU0@@Z` |
| 0x009FB2CF | 32 | 265 | `??0D3DXPLANE@@QAE@MMMM@Z` |
| 0x009FBE45 | 39 | 349 | `?D3DXQuaternionDot@@YGMPBUD3DXQUATERNION@@0@Z` |
| 0x009FBF7F | 39 | 357 | `?D3DXPlaneDot@@YGMPBUD3DXPLANE@@PBUD3DXVECTOR4@@@Z` |

Two attached archive rows carry the quaternion operator names at other
addresses: 0x00A2CD00 (`??H`) and 0x00A3099A (`??G`). The bytes cannot tell the
types apart, but the order can: 0x00A2CD00 lies between `cblt.obj` sections 49
and 53, whose section 51 is `D3DXCOLOR::operator+`, and 0x00A3099A follows
`ccodec.obj`'s color operators, whose section 29 is `D3DXCOLOR::operator-`. Those
rows are left as they are; this note is the lead for correcting them.
