# 0x009FAA48..0x009FACA0: one 600-byte row was eight d3dxmath.obj bodies

The ledger held `_D3DXVec4Transform@12` at 0x009FAA48 with 600 bytes, from a
`__declspec(naked)` file that spelled every byte with `__emit`. The first six bytes
are that function. The rest is its neighbours, back to back with no padding.
`re_attempts.log` already said so (`identity-suspect`, "multiple adjacent D3DX
routines over 600B"). The range ends at the attached `init_D3DXMatrixMultiply`.

Member `obj\i386\d3dxmath.obj` of `inputs/vendor/d3dx9/d3dx9.lib` holds the same
eight bodies in the same order. "Fixed" counts bytes outside relocation fields, all
of which equal retail.

| rva | size | section | archive symbol | fixed | source now |
|---|---|---|---|---|---|
| 0x009FAA48 | 6 | 217 | `_D3DXVec4Transform@12` | 2 | `D3DXMathDispatch.cpp` |
| 0x009FAA4E | 159 | 219 | `?c_D3DXVec4Transform@@YGPAUD3DXVECTOR4@@PAU1@PBU1@PBUD3DXMATRIX@@@Z` | 159 | archive |
| 0x009FAAED | 17 | 221 | `?init_D3DXVec4TransformArray@@YGPAUD3DXVECTOR4@@PAU1@IPBU1@IPBUD3DXMATRIX@@I@Z` | 9 | archive |
| 0x009FAAFE | 6 | 223 | `_D3DXVec4TransformArray@24` | 2 | `D3DXMathDispatch.cpp` |
| 0x009FAB04 | 191 | 225 | `?c_D3DXVec4TransformArray@@YGPAUD3DXVECTOR4@@PAU1@IPBU1@IPBUD3DXMATRIX@@I@Z` | 191 | archive |
| 0x009FABC3 | 13 | 227 | `?init_D3DXMatrixDeterminant@@YGMPBUD3DXMATRIX@@@Z` | 5 | `D3DXMathDispatch.cpp` |
| 0x009FABD0 | 6 | 229 | `_D3DXMatrixDeterminant@4` | 2 | `D3DXMathDispatch.cpp` |
| 0x009FABD6 | 202 | 231 | `?c_D3DXMatrixDeterminant@@YGMPBUD3DXMATRIX@@@Z` | 202 | archive |

The bodies with few fixed bytes are tied down by `g_D3DXFastTable` (0x012DBDF8). Each
public entry jumps through one slot, and retail's initial value of that slot is the
initializer in front of it: +0x08 holds 0x00DFAA3B, +0x104 holds 0x00DFAAED, +0x2C
holds 0x00DFABC3.

Those four are below the build's floor of eight fixed bytes for an archive row, so
they are C++ that calls through the table. Three carry address-qualified names because
the archive member defines the SDK names. The row at 0x009FAA48 keeps its SDK name,
which matched callers use, and its object symbol is `_Rva009FAA48Vec4Transform@12`.
