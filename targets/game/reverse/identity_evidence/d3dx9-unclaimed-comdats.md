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

## d3dxmath.obj dispatch wrappers

Each public entry is the 6-byte `jmp [g_D3DXFastTable + cell]` (`FF 25 <cell>`)
immediately following its `init_D3DX*` initializer in `obj\i386\d3dxmath.obj`
section order. For every row below, the retail `.data` cell initially holds the
matched `init_D3DX*` body (`D3DXMathDispatchInits.cpp` or `d3dx9.lib`).
Source: `game/Libraries/Source/D3DX9/D3DXMathDispatchWrappers.cpp`.

| RVA | section | archive symbol | cell |
| --- | ---: | --- | ---: |
| 0x009F9D2E | 25 | `_D3DXVec2Normalize@8` | +0xB8 |
| 0x009F9D5E | 29 | `_D3DXVec2Hermite@24` | +0x44 |
| 0x009F9E1C | 37 | `_D3DXVec2CatmullRom@24` | +0xBC |
| 0x009F9F00 | 47 | `_D3DXVec2BaryCentric@24` | +0xC0 |
| 0x009F9F6D | 57 | `_D3DXVec2TransformArray@24` | +0xEC |
| 0x009F9FB0 | 69 | `_D3DXVec2TransformCoordArray@24` | +0xF0 |
| 0x009F9FF5 | 83 | `_D3DXVec2TransformNormalArray@24` | +0xF4 |
| 0x009FA041 | 105 | `_D3DXVec3Hermite@24` | +0xC4 |
| 0x009FA37D | 135 | `_D3DXVec3TransformArray@24` | +0xF8 |
| 0x009FA548 | 163 | `_D3DXVec3TransformNormalArray@24` | +0x100 |
| 0x009FA5DD | 169 | `_D3DXVec3Project@24` | +0x38 |
| 0x009FA5F4 | 173 | `_D3DXVec3ProjectArray@36` | +0x108 |
| 0x009FA60B | 179 | `_D3DXVec3Unproject@24` | +0x3C |
| 0x009FA64F | 185 | `_D3DXVec3UnprojectArray@36` | +0x10C |
| 0x009FA662 | 189 | `_D3DXVec4Cross@16` | +0x40 |
| 0x009FA765 | 195 | `_D3DXVec4Normalize@8` | +0x20 |
| 0x009FA795 | 199 | `_D3DXVec4Hermite@24` | +0xD0 |
| 0x009FA896 | 205 | `_D3DXVec4CatmullRom@24` | +0xD4 |
| 0x009FB093 | 261 | `_D3DXMatrixMultiplyTranspose@12` | +0x10 |
| 0x009FBCDB | 329 | `_D3DXMatrixRotationYawPitchRoll@16` | +0xA0 |
| 0x009FBCF2 | 333 | `_D3DXMatrixTransformation@28` | +0x9C |
| 0x009FBD92 | 341 | `_D3DXMatrixTransformation2D@28` | +0x11C |
| 0x009FBE6C | 351 | `_D3DXMatrixAffineTransformation@20` | +0xA4 |
| 0x009FC012 | 365 | `_D3DXMatrixAffineTransformation2D@20` | +0x120 |
| 0x009FC8F6 | 395 | `_D3DXMatrixShadow@12` | +0x6C |
| 0x009FC909 | 399 | `_D3DXMatrixReflect@8` | +0x70 |
| 0x009FC91C | 403 | `_D3DXQuaternionToAxisAngle@12` | +0x5C |
| 0x009FC964 | 409 | `_D3DXQuaternionRotationMatrix@8` | +0x60 |
| 0x009FCABE | 417 | `_D3DXQuaternionRotationAxis@12` | +0x74 |
| 0x009FCCE3 | 435 | `_D3DXQuaternionNormalize@8` | +0x50 |
| 0x009FD0D3 | 467 | `_D3DXQuaternionSquad@24` | +0xAC |
| 0x009FD141 | 473 | `_D3DXQuaternionSquadSetup@28` | +0xB4 |
| 0x009FD176 | 477 | `_D3DXQuaternionBaryCentric@24` | +0x90 |
| 0x009FD2C5 | 489 | `_D3DXPlaneIntersectLine@16` | +0x58 |
| 0x009FD3C5 | 501 | `_D3DXPlaneFromPoints@16` | +0x34 |
| 0x009FD47A | 507 | `_D3DXPlaneTransform@12` | +0x88 |
| 0x009FD530 | 513 | `_D3DXPlaneTransformArray@24` | +0x110 |
| 0x009FD9BB | 536 | `?D3DXPSGPTessellateNPatch@@YGXPAUD3DXVECTOR3@@PAUD3DXVECTOR2@@KPAM222K@Z` | +0x118 |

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

## createmesh.obj leaves

Source: `game/Libraries/Source/D3DX9/D3DXCreateMeshLeaves.cpp`. Buffer destructors reach `??3@YAXPAX@Z` (0x00881EB0). 0x00A5D480 is the one
`cleanmesh.obj` body.

| RVA | bytes | member | section | archive symbol |
| --- | ---: | --- | ---: | --- |
| 0x00A04EA4 | 3 | createmesh.obj | 56 | `??0IUnknown@@QAE@XZ` |
| 0x00A057A3 | 4 | createmesh.obj | 123 | `?CWeights@DXCrackFVF@@QAEKXZ` |
| 0x00A057A7 | 4 | createmesh.obj | 125 | `?CTexCoords@DXCrackFVF@@QAEKXZ` |
| 0x00A05D85 | 5 | createmesh.obj | 175 | `?ValidateBlendedMesh@CD3DXSkinInfo@@QAEJPAUID3DXMesh@@KPAU_D3DXBONECOMBINATION@@PAK2@Z` |
| 0x00A06028 | 3 | createmesh.obj | 189 | `??0CQuadric@@QAE@XZ` |
| 0x00A0602B | 1 | createmesh.obj | 191 | `??1CQuadric@@QAE@XZ` |
| 0x00A06C11 | 13 | createmesh.obj | 232 | `?UnlockIB@?$GXTri3Mesh@G$00$0PPPP@@@QAEJXZ` |
| 0x00A06C40 | 13 | createmesh.obj | 232 | `?UnlockIB@?$GXTri3Mesh@G$00$0PPPP@@@QAEJXZ` |
| 0x00A07F91 | 3 | createmesh.obj | 348 | `??0ID3DXSPMesh@@QAE@XZ` |
| 0x00A07F94 | 3 | createmesh.obj | 350 | `??0ID3DXBaseMesh@@QAE@XZ` |
| 0x00A0808F | 3 | createmesh.obj | 388 | `??0?$NeighborInfo@G@@QAE@XZ` |
| 0x00A080D7 | 3 | createmesh.obj | 396 | `??0?$NeighborInfo@I@@QAE@XZ` |
| 0x00A080F9 | 10 | createmesh.obj | 400 | `?BEndOfList@?$CFaceListIter@I$0A@$0?0@@QAE_NXZ` |
| 0x00A08124 | 10 | createmesh.obj | 406 | `??1?$CIndexQueue@G$0PPPP@@@QAE@XZ` |
| 0x00A0813B | 10 | createmesh.obj | 410 | `??1?$CIndexQueue@I$0?0@@QAE@XZ` |
| 0x00A0929F | 10 | createmesh.obj | 463 | `??0?$CSimplificationHeap@I@@QAE@XZ` |
| 0x00A092A9 | 10 | createmesh.obj | 465 | `??0?$CSimplificationHeap@G@@QAE@XZ` |
| 0x00A09346 | 3 | createmesh.obj | 479 | `??0?$CEdgeInfo@I@@QAE@XZ` |
| 0x00A0936C | 3 | createmesh.obj | 485 | `??0?$CEdgeInfo@G@@QAE@XZ` |
| 0x00A0A6F9 | 4 | createmesh.obj | 551 | `?DGetCost@?$CEdgeInfo@I@@QAEMXZ` |
| 0x00A0A6FD | 4 | createmesh.obj | 553 | `?DGetCost@?$CEdgeInfo@G@@QAEMXZ` |
| 0x00A0B492 | 3 | createmesh.obj | 612 | `??0ID3DXSkinInfo@@QAE@XZ` |
| 0x00A0E4DE | 3 | createmesh.obj | 664 | `??0ID3DXMesh@@QAE@XZ` |
| 0x00A0E4E1 | 3 | createmesh.obj | 666 | `??0ID3DXPMesh@@QAE@XZ` |
| 0x00A0E4E4 | 10 | createmesh.obj | 668 | `??1?$CSimVertexCache@G$0PPPP@@@QAE@XZ` |
| 0x00A0E4EE | 10 | createmesh.obj | 670 | `??1?$CSimVertexCache@I$0?0@@QAE@XZ` |
| 0x00A113AC | 3 | createmesh.obj | 738 | `?TryStartingEarlier@@YGXAAUSFaceCorner@@PAV?$CMeshStatus@G$00$0PPPP@@@@Z` |
| 0x00A11500 | 3 | createmesh.obj | 744 | `?TryStartingEarlier@@YGXAAUSFaceCorner@@PAV?$CMeshStatus@I$0A@$0?0@@@Z` |
| 0x00A18A4C | 3 | createmesh.obj | 1072 | `??0SVertexHashEntry@@QAE@XZ` |
| 0x00A5D480 | 10 | cleanmesh.obj | 7 | `?BEndOfList@COrbitVertexIter@@QAEHXZ` |

## Shader compiler and loader leaves

Source: `game/Libraries/Source/D3DX9/D3DXShaderLeaves.cpp`. 0x00A452E6 loads `s_pAlloc` (0x013513FC) and tail-calls
`?Alloc@CAlloc@D3DXCore@@QAEPAEII@Z` (0x00A684B9).

| RVA | bytes | member | section | archive symbol |
| --- | ---: | --- | ---: | --- |
| 0x00A3CD92 | 7 | cpreprocessor.obj | 39 | `??0CPPPragmaDef@D3DXShader@@QAE@XZ` |
| 0x00A3DFD2 | 3 | cpreprocessor.obj | 110 | `??3CNode@D3DXShader@@SGXPAX@Z` |
| 0x00A40654 | 4 | ctokenize.obj | 19 | `?GetWarningCount@CTErrors@D3DXShader@@QAEIXZ` |
| 0x00A4520D | 4 | ccompiler.obj | 11 | `?GetNumArguments@CBaseProgram@D3DXShader@@QAEIXZ` |
| 0x00A452E6 | 11 | ccompiler.obj | 24 | `?Alloc@CNode@D3DXShader@@SGPAEII@Z` |
| 0x00A56DF8 | 3 | cconstanttable.obj | 85 | `??0ID3DXBuffer@@QAE@XZ` |
| 0x00A56DFB | 3 | cconstanttable.obj | 87 | `??0ID3DXConstantTable@@QAE@XZ` |
| 0x00A6861C | 3 | cnode.obj | 19 | `?Print@CNode@D3DXShader@@SGXPAV12@@Z` |
| 0x00A68B5A | 3 | cnode.obj | 86 | `?PrintUsage@CNodeUsage@D3DXShader@@SGXK@Z` |
| 0x00A6F7FF | 5 | cprogram.obj | 158 | `?ChangeAttrib@CProgram@D3DXShader@@QAEJG@Z` |
| 0x00A6F804 | 5 | cprogram.obj | 160 | `?Print@CProgram@D3DXShader@@QAEJPAPAVCInstruction@2@I@Z` |
| 0x00A7CA43 | 3 | cparse.obj | 206 | `?WarnCastInt@CParse@D3DXShader@@IAEXNPAUD3DXTOKEN@2@@Z` |
| 0x00A7CA46 | 3 | cparse.obj | 208 | `?WarnCastUint@CParse@D3DXShader@@IAEXNPAUD3DXTOKEN@2@@Z` |
| 0x00A89791 | 4 | cpslegacyprogram.obj | 82 | `?MatchCMP@CPSLegacyProgram@D3DXShader@@IAEJXZ` |
| 0x00A99E77 | 3 | loadutil.obj | 104 | `??0SLoadVertex@@QAE@XZ` |
| 0x00A99F7B | 3 | loadutil.obj | 108 | `??0SCorner@@QAE@XZ` |
| 0x00AB713B | 5 | cshaderprogram.obj | 185 | `?EmitSrcSwizzle@CShaderProgram@D3DXShader@@IAEJK@Z` |

## Texture leaves and empty math constructors

Source: `game/Libraries/Source/D3DX9/D3DXTextureLeaves.cpp`. The four `MathType` constructors keep opaque names: more identical sections fit
those positions than there are bodies, so the listed symbol is one candidate,
not a claim.

| RVA | bytes | member | section | archive symbol |
| --- | ---: | --- | ---: | --- |
| 0x009F9FFB | 3 | d3dxmath.obj | 85 | `??0D3DXVECTOR2@@QAE@XZ` |
| 0x009FA011 | 3 | d3dxmath.obj | 85 | `??0D3DXVECTOR2@@QAE@XZ` |
| 0x009FA014 | 3 | d3dxmath.obj | 87 | `??0D3DXVECTOR3@@QAE@XZ` |
| 0x009FF5F6 | 3 | d3dx9tex.obj | 24 | `??0D3DXVECTOR3@@QAE@XZ` |
| 0x00A28E06 | 3 | cimage.obj | 33 | `?d3dx_jpeg_ignore_message@D3DXTex@@YGXPAUjpeg_common_struct@D3DX@@@Z` |
| 0x00A28E26 | 3 | cimage.obj | 37 | `?d3dx_jpeg_init_source@D3DXTex@@YGXPAUjpeg_decompress_struct@D3DX@@@Z` |
| 0x00A28E54 | 3 | cimage.obj | 43 | `?d3dx_jpeg_term_source@D3DXTex@@YGXPAUjpeg_decompress_struct@D3DX@@@Z` |
| 0x00A29B5E | 1 | cimage.obj | 65 | `?d3dx_png_read_warning_fn@D3DXTex@@YAXPAUpng_struct_def@D3DX@@PBD@Z` |
| 0x00A29B6B | 1 | cimage.obj | 69 | `?d3dx_png_write_warning_fn@D3DXTex@@YAXPAUpng_struct_def@D3DX@@PBD@Z` |
| 0x00A29B8F | 1 | cimage.obj | 73 | `?flush_png_data@D3DXTex@@YAXPAUpng_struct_def@D3DX@@@Z` |
| 0x00A2C01D | 9 | cblt.obj | 14 | `??1TF_Row@D3DXTex@@QAE@XZ` |
| 0x00A2C42B | 6 | cblt.obj | 25 | `?BltBox2D_R8G8B8@CBlt@D3DXTex@@IAEJXZ` |
| 0x00A2D163 | 6 | cblt.obj | 63 | `?BltBox2D_A8P8@CBlt@D3DXTex@@IAEJXZ` |
| 0x00A2D169 | 6 | cblt.obj | 65 | `?BltBox2D_P8@CBlt@D3DXTex@@IAEJXZ` |

## SSE vector class members

Source: `game/Libraries/Source/D3DX9/D3DXSseVectorHelpers.cpp`. `skinning.obj` and `arraymath.obj` both hold the two assignment operators; the
symbols agree, so only the contributing member is open.

| RVA | bytes | member | section | archive symbol |
| --- | ---: | --- | ---: | --- |
| 0x00A9CD2F | 6 | d3dxmathsse.obj | 75 | `??0F32vec4@@QAE@U__m128@@@Z` |
| 0x00A9CD5C | 13 | d3dxmathsse.obj | 79 | `??BF32vec4@@QBE?AU__m128@@XZ` |
| 0x00A9CDB9 | 6 | d3dxmathsse.obj | 85 | `??0F32vec1@@QAE@U__m128@@@Z` |
| 0x00A9CDBF | 13 | d3dxmathsse.obj | 87 | `??BF32vec1@@QBE?AU__m128@@XZ` |
| 0x00A9D1D0 | 3 | arraymath.obj | 3 | `??0F32vec4@@QAE@XZ` |
| 0x00A9D215 | 15 | skinning.obj | 19 | `??4F32vec4@@QAEAAV0@ABV0@@Z` |
| 0x00A9D224 | 15 | skinning.obj | 21 | `??4F32vec4@@QAEAAV0@ABU__m128@@@Z` |
| 0x00A9E03D | 15 | skinning.obj | 11 | `??0F32vec4@@QAE@ABV0@@Z` |

## Codec leaves

Source: `game/Libraries/Source/D3DX9/D3DXCodecLeaves.cpp`. The jpeg sections are 16 bytes including `nop` padding; the rows
claim only the body through its `ret`.

| RVA | bytes | member | section | archive symbol |
| --- | ---: | --- | ---: | --- |
| 0x00AAAFB0 | 3 | jcmarker.obj | 12 | `?emit_dac@D3DX@@YGXPAUjpeg_compress_struct@1@@Z` |
| 0x00AC2120 | 5 | jdcoefct.obj | 8 | `?dummy_consume_data@D3DX@@YGHPAUjpeg_decompress_struct@1@@Z` |
| 0x00AC7250 | 3 | jdcolor.obj | 22 | `?start_pass_dcolor@D3DX@@YGXPAUjpeg_decompress_struct@1@@Z` |
| 0x00ACBE50 | 3 | jcsample.obj | 2 | `?start_pass_downsample@D3DX@@YGXPAUjpeg_compress_struct@1@@Z` |
| 0x00ACD150 | 3 | jccolor.obj | 18 | `?null_method@D3DX@@YGXPAUjpeg_compress_struct@1@@Z` |
| 0x00ACDECB | 1 | trees.obj | 4 | `_tr_static_init@0` |
| 0x00ACF648 | 6 | zutil.obj | 12 | `_d3dx_zlibVersion@0` |

## crc32.obj table and accessor

Source: `game/Libraries/Source/D3DX9/D3DXCrcTable.cpp`. `crc32.obj` section 2
holds the 1024-byte IEEE 802.3 CRC-32 table (`_crc_table`, retail VA
`0x01158EE8`, exact across all 1024 bytes) and section 3 holds
`_d3dx_get_crc_table@0` (6 bytes at `0x00AABF82`, immediately preceding the
attached `_d3dx_crc32@12` row at `0x00AABF88`), returning `&_crc_table[0]`.

| RVA / VA | bytes | member | section | archive symbol |
| --- | ---: | --- | ---: | --- |
| 0x00AABF82 (RVA) | 6 | crc32.obj | 3 | `_d3dx_get_crc_table@0` |
| 0x01158EE8 (VA) | 1024 | crc32.obj | 2 | `_crc_table` |

## CCodec_UYVY deleting destructor

Source: `game/Libraries/Source/D3DX9/D3DXCodecUyvyDeletingDtor.cpp`. 0x00A3BA78 (28 bytes) is `ccodec.obj` section 549,
`??_GCCodec_UYVY@D3DXTex@@UAEPAXI@Z`. Its call at 0x00A3BA7B goes to 0x00A3A72F, the attached
`??1CCodecYUV@D3DXTex@@UAE@XZ` row, so the unit derives from that class and needs no pin.

## jpeg emit_byte

Source: `game/Libraries/Source/D3DX9/D3DXJpegEmitByte.cpp`. The archive section is 48 bytes; its last three are `nop`
padding. The symbol is file-local (storage class 3), and retail reads `cinfo` from ESI,
so the C++ stays `static` with a caller in the unit. `/O2 /MD` reloads the output pointer
after the byte store (53 bytes); `/Oa` or `/Ow` gives the 45 retail bytes.

| RVA | bytes | member | section | archive symbol |
| --- | ---: | --- | ---: | --- |
| 0x00AAAB40 | 45 | jcmarker.obj | 2 | `?emit_byte@D3DX@@YGXPAUjpeg_compress_struct@1@H@Z` |

## CD3DXCrackDecl accessors

Source: `game/Libraries/Source/D3DX9/D3DXCrackDeclAccessors.cpp`. Several archive objects hold sections with these
bytes. `loadx.obj` 94, 96 and 98 are `GetTexCoordSizes`, `GetElements` and
`GetNumElements`, and retail has the same three bodies back to back from 0x00A58E6D.

| RVA | bytes | member | section | archive symbol |
| --- | ---: | --- | ---: | --- |
| 0x00A58EAE | 3 | loadx.obj | 96 | `?GetElements@CD3DXCrackDecl@@QAEPBU_D3DVERTEXELEMENT9@@XZ` |
| 0x00A58EB1 | 4 | loadx.obj | 98 | `?GetNumElements@CD3DXCrackDecl@@QAEKXZ` |

## F2IEnd

Source: `game/Libraries/Source/D3DX9/D3DXFloatToIntEnd.cpp`. Three objects each keep a file-local copy. `fldcw` has no C++ spelling in
MSVC 7.1, so the one-instruction body is inline asm.

| RVA | bytes | member | section | archive symbol |
| --- | ---: | --- | ---: | --- |
| 0x00A2D40D | 7 | cblt.obj | 79 | `?F2IEnd@@YGXI@Z` |
| 0x00A30A37 | 7 | ccodec.obj | 37 | `?F2IEnd@@YGXI@Z` |
| 0x00A66794 | 7 | dxtn.obj | 23 | `?F2IEnd@@YGXI@Z` |

## Transform and program destructors

Source: `game/Libraries/Source/D3DX9/D3DXProgramDestructors.cpp`. Each store names its class table by relocation, and
the three programs jump to `??1CShaderProgram@D3DXShader@@UAE@XZ` (0x00AB8350). The unit
declares the full virtual order of the archive tables. A COFF comparison found its
`??_7`, `??_G` and `??1` copies of the archive classes byte-identical, with equal
relocation names. The archive marks the three program `??1` sections no-duplicates while
this unit emits them pick-any; whether that affects a link was not tested.

| RVA | bytes | member | section | archive symbol |
| --- | ---: | --- | ---: | --- |
| 0x00A6C484 | 7 | cprogram.obj | 75 | `??1CTransform@D3DXShader@@UAE@XZ` |
| 0x00A6C4C0 | 7 | cprogram.obj | 84 | `??1CTReorderInstructions@D3DXShader@@UAE@XZ` |
| 0x00A92B55 | 11 | cpsprogram.obj | 14 | `??1CPSProgram@D3DXShader@@UAE@XZ` |
| 0x00A95F8E | 11 | cvsprogram.obj | 22 | `??1CVSProgram@D3DXShader@@UAE@XZ` |
| 0x00A98C9F | 11 | cfxlprogram.obj | 12 | `??1CFXLProgram@D3DXShader@@UAE@XZ` |

## png error callbacks

Source: `game/Libraries/Source/D3DX9/D3DXPngErrorHandlers.cpp`. `longjmp` is `noreturn`, so the compiler ends each caller with `int3`; the
archive section includes it and so do the 12-byte rows. Retail calls the import stub at
0x009F7E4C (`FF 25 [0x01359448]`, MSVCR71 `longjmp`), pinned as `_longjmp` with a route.

| RVA | bytes | member | section | archive symbol |
| --- | ---: | --- | ---: | --- |
| 0x00A29B52 | 12 | cimage.obj | 63 | `?d3dx_png_read_error_fn@D3DXTex@@YAXPAUpng_struct_def@D3DX@@PBD@Z` |
| 0x00A29B5F | 12 | cimage.obj | 67 | `?d3dx_png_write_error_fn@D3DXTex@@YAXPAUpng_struct_def@D3DX@@PBD@Z` |
| 0x00A62C09 | 12 | pngerror.obj | 5 | `?png_default_error@D3DX@@YGXPAUpng_struct_def@1@PBD@Z` |
| 0x00A62C15 | 3 | pngerror.obj | 7 | `?png_default_warning@D3DX@@YGXPAUpng_struct_def@1@PBD@Z` |

## Not landed: CBufferA16 constructor

0x00A571C7 (14 bytes) is `cbuffer.obj` section 47, `??0CBufferA16@D3DXCore@@QAE@XZ`. The
bank reproduces it, but only with `??0CBuffer@D3DXCore@@QAE@XZ` (0x00A57151) defined out of
line in the same unit: the body keeps `this` in ECX across that call. Spelled inline the base
constructor gives 18 bytes. The out-of-line form is a second strong definition beside
`d3dx9.lib`, so the body is banked instead.
