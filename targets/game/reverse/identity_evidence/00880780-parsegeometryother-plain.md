# GeometryInfo::parseGeometryOther as plain code, and the four vector<GeometryInfo> helpers

Rows 0x0087FFC0, 0x0087FFF0, 0x008802E0 and 0x00880440 were matched in private
files as `bfmeCopyFC`, `Rva0087FFF0Fill`, `BfmeVec2E::overflow` and
`BfmeVec440::push_back`. 0x00880780 (`GeometryInfo::parseGeometryOther`) was
matched in GeometryParseOther.cpp with three devices: `extern template` on both
vector destructors, a `dllimport __forceinline` empty destructor, and a
`volatile` reload of the INI parameter. All five now compile from
game/Libraries/Source/geometry/Geometry.cpp on the canonical geometry.h.

## Facts from BFME 1 retail

- 0x00880780 constructs a GeometryInfo through the thunk to 0x00100580, and
  copies it through the thunk to 0x000FFD10. Both bodies lie in another unit's
  address range, far from the geometry run (0x0087DAE0 .. 0x00880D90): they are
  inline functions whose selected copies came from another object.
- 0x00880780 appends the finished 0x5C-byte object to the vector its `store`
  argument names; 0x008802E0 is that vector's growth path, 0x0087FFC0 and
  0x0087FFF0 its uninitialized copy and fill, 0x00880440 its out-of-line
  `push_back` (no direct caller). All four move 0x5C-byte elements through
  0x000FFD10, GeometryInfo's copy constructor.

## Structural inference, confirmed by compilation

With the two GeometryInfo constructors defined inline in geometry.h (so this
unit sees their bodies, as an includer of EA's header would) and the copy
constructor left to the compiler, the plain loop

    token = next(); if (token) { shape = geom.m_shapes[0]; do { ... } while (token); }

compiles to retail's 468 bytes with 26 relocations: the shape pointer stays in
EBP and the INI pointer is reloaded, which is exactly what the `volatile`
device forced. With the constructors only declared the same source is 487
bytes. `std::vector<GeometryInfo>` then emits the four helpers at retail's
sizes (47, 45, 279, 59).

The inline constructor bodies written in geometry.h are this project's reading
of 0x00100580 and 0x001B3C60. The copies this unit emits are not the ones
retail's linker selected (those were built with exception handling in another
unit) and are not claimed here; their rows stay with GeometryInfoConstructor.cpp,
GeometryInfoDefaultConstructor.cpp and GeometryInfoCopyConstructor.cpp.

## Dependency pin

`vector<GeometryInfo>::_M_insert_overflow` (0x008802E0) calls the thunk at
0x00008A7B, which jumps to 0x00136170, a 100-byte body that destroys 0x5C-byte
elements and frees the block. symbols.csv pins
`vector<GeometryInfo>::_M_clear` to the thunk; the body's own row still carries
a placeholder element name and was not renamed.

Probe (tools/probe.py, 2026-12-30): 0x00880780 468/468 EXACT modulo relocation
slots.
