# Quad vertex constructor used by the smoke and glow filter

The filter's postRender at 0x007DBD40 constructs four local vertices. At +0x19B it pushes 0x00407AC2, count 4, size 0x2C and the address of the local array, and calls the compiler's array constructor helper (`??_H`). 0x00007AC2 is the ILT thunk to 0x007DB9B0, whose three bytes are `mov eax,ecx; ret`: a constructor with an empty body that returns `this`. The compiler emits exactly that for Rva007DB9B0Vertex, whose only constructed member is a D3DXVECTOR4 with an empty default constructor. The array is then filled at a 0x2C stride and passed to DrawPrimitiveUP with stride 0x2C.

The existing row for 0x007DB9B0 is an address-derived leaf body name from a carve, with no class evidence of its own.

pin-identity-override: ??0Rva007DB9B0Vertex@@QAE@XZ 0x007DB9B0 caller=0x007DBD40 constructor argument of the array constructor helper for the filter's four 0x2C-byte vertices
