# GeometryShape::operator= at 0x000FC640 (was ??4Rva000FC640@@QAEAAV0@ABV0@@Z), and GeometryInfo::rva0087E190's argument

The 77-byte body at 0x000FC640 was matched as the assignment operator of an
address-named class, `Rva000FC640`. The 469-byte GeometryInfo method at
0x0087E190 takes a reference to that class in its mangled name.

**The class is the shape element, from BFME 1 retail.** The implicit
copy-assignment operator of `GeometryShape` (geometry.h: four dimension fields,
an offset copied as a unit, an AsciiString name, the enabled byte), emitted by
the compiler from game/Libraries/Source/geometry/Geometry.cpp with no
hand-written body, is byte-exact at 0x000FC640 outside its one relocation slot
(tools/probe.py, 77/77). The same class's copy constructor (0x000FCED0),
destructor (0x0087EF90) and the STLport helpers over it are matched from that
definition too.

**Use, from BFME 1 retail.** `GeometryInfo::rva0087E190` (0x0087E190) assigns
`m_shapes[0]` to its argument through this operator when the vector at +0x2C
holds exactly one 0x24-byte element: the argument and the vector element are
one type. Its callers at 0x008F8800 and 0x008FA4B0 pass a default-built local
of that type (type 0, three 1.0f, zero offset, null name, enabled set), which
is the default shape.

**Names.** `GeometryShape` is this project's spelling for the element, not an
EA name. The method keeps its address-derived name: only its argument type is
corrected.

Probe: 77/77 and 469/469 bytes, exact outside the relocation slots.
