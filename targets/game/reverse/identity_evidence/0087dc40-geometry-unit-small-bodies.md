# Ten small bodies of the geometry unit that sat in generic "tiny body" files

0x0087DC40, 0x0087DCB0, 0x0087DD60, 0x0087DD70, 0x0087DD80, 0x0087DDA0,
0x0087DDD0, 0x0087E9A0, 0x0087EC10 and 0x0087FF10 were matched as address-named
getters, forwarders, `dup_` aliases onto unrelated library symbols, and (0x0087FF10)
as `vector<Money>::push_back`. All ten lie inside the run WorldBuilder's assert
paths attribute to `Libraries\\Source\\geometry\\Geometry.cpp`, and none has a
direct caller (rel32 scan of .text): they are the out-of-line copies of code the
unit's other bodies expand in line.

## Facts from BFME 1 retail, per body

- **0x0087FF10** (59): `push_back` with a 0x24-byte stride that grows through
  0x0087FBE0, the matched `vector<GeometryShape>::_M_insert_overflow`, and
  constructs through the GeometryShape copy constructor. Money is 4 bytes; the
  retired name was wrong. `std::vector<GeometryShape>` emits this body from
  Geometry.cpp.
- **0x0087DCB0** (7): `[this+4] - 0x24`: `back()` of the same vector.
- **0x0087E9A0** (14): `[this] + index * 16`: `operator[]` of the 0x10-stride
  record vector.
- **0x0087EC10** (10): stores zero at +0x0C and returns `this`: the default
  constructor of the 0x10-byte record whose AsciiString is at +0x0C.
- **0x0087DC40** (25): cdecl (Xfer, pointer); calls the Xfer virtual at +0x90
  with the string at VA 0x01132A70, "GeometryType", the pointer and 4.
  `GeometryInfo::DoXfer` (0x00880600) contains the same call in line for each
  shape's type.
- **0x0087DD60** (10): stores its byte argument at this+0x20, the enabled byte
  of the shape element.
- **0x0087DD70 / DD80 / DDA0**: address of this+0x44; copy three floats from a
  reference to this+0x44; the same to this+0x50. Only GeometryInfo has
  coordinates at +0x44 and +0x50 in this unit.
- **0x0087DDD0** (61): ThingTemplate's field table registers it for
  "GeometryName" with the GeometryInfo offset 0x60. It calls
  `INI::parseAsciiString` on the name of the last shape when the shape vector
  is not empty, the same guard as the matched `parseGeometryActive`.

## Names

- The three STLport members and the record constructor take the names the
  templates and the class give them.
- `GeometryInfo::parseGeometryName`: from the field keyword, as its sibling
  parse callbacks are named.
- `rva0087DC40`, `GeometryShape::rva0087DD60`, `GeometryInfo::rva0087DD70`,
  `rva0087DD80`, `rva0087DDA0` keep their address. Leads only: 0x0087DC40 reads
  like an `operator==(Xfer&, GeometryType&)` in the style of Xfer's own
  operators; 0x0087DDA0 sets the member getBestContactPoint's trace text calls
  m_innermostContactPoint.

## Structural inference

0x0087DD60's owner is taken to be GeometryShape (PlacedShape embeds a shape at
+0 and would give the same bytes). 0x0087DD70's return type is spelled as a
pointer; a reference compiles the same.

## Left where they are

The other tiny bodies in the range (five `mov eax,[ecx]`, two `mov eax,[ecx+4]`,
one 15-byte indexer, three identical three-float stores, 0x0087DD30) are
identical to more than one template or inline instance this unit emits, so the
bytes cannot say which name belongs at which address.

Probe (tools/probe.py, 2026-12-30): all ten EXACT modulo relocation slots;
0x00880600 still 384/384 with the helper call.

## WorldBuilder as second witness (workshop-vanilla-1.03 worldbuilder.exe, 2026-12-30)

WorldBuilder's copy of the unit (its bodies reference the same
`Z:\\LOTR\\Code\\Libraries\\Source\\geometry\\Geometry.cpp` assert path) holds the
same small bodies in the same order, and there some of them are called:

- its twin of 0x0087DD60 (0x001220C0) is called from the body asserting
  `shape>=0 && shape<m_shapes.size()` right after indexing the vector at +0x2C,
  and from the two name-matching flag setters: the receiver is one element of
  `m_shapes`. That settles the owner (GeometryShape) and confirms the member
  name `m_shapes`.
- its twins of 0x0087DD70, 0x0087DD80 and 0x0087DDA0 (0x001220D0, 0x001220E0,
  0x00122100) are called from the twin of 0x0087EBB0 and of the contact-point
  parser 0x00880180, on the GeometryInfo passed in.

Written through these members, 0x0087EBB0, 0x00880180, 0x0087ECC0 and
0x0087F9C0 still compile to retail's bytes, and the two flag setters take a
plain `Bool` (the retired spelling took `char` and stored it through a
`(Bool &)` cast): rows 0x0087ECC0 and 0x0087F9C0 are re-spelled accordingly.

WorldBuilder does not call the remaining identical tiny bodies or the eight
accessors at 0x00880960 (its twins at 0x00126C40 are uncalled too), so it
cannot name those. Leads it does give, not applied: the accessor called on the
`ciInfo` locals in its CollidesWith is the one the assert text spells
`GetType()`; its twin of 0x0087FA50 carries the message
"GeometryInfo setLabelShapedNonMatchingActive could not execute on label".

## Method names kept (2026-12-30, after the name-regression check)

`GeometryInfo::setAt44`, `setAt50` and `fieldAt44` keep the method names the
earlier rows carried (`setAt44`, `setAt50`, `field`); only their invented owners
are retired.
