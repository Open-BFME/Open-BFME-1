# Five GeometryShape / GeometryInfo bodies that lived under invented owners

Rows 0x0087DBA0, 0x0087E900, 0x0087EB30, 0x0087EB80 and 0x0087ECC0 were each
matched in a private file under an owner invented for that file
(`Rva0087DBA0Owner`, free `Rva0087E900`, `Rva0087EB30EffectParam`,
`Rva0087EB80Record`, `Rva0087ECC0Owner`). All five now compile from
game/Libraries/Source/geometry/Geometry.cpp on the canonical geometry.h.

## Facts from BFME 1 retail

- All five lie inside the run WorldBuilder's assert paths attribute to
  `Libraries\Source\geometry\Geometry.cpp` (ea_evidence.csv file rows
  0x0087DEC0 .. 0x00880020; 0x0087E900, 0x0087EB30, 0x0087EB80 carry their own
  file rows).
- **0x0087EB80** writes 0, 1.0, 1.0, 1.0, three zero floats, a null string and
  the byte 1 at +0x20: the 0x24-byte shape element in its default state. The
  matched `GeometryInfo::parseGeometryType` (0x00880480) and
  `vector<GeometryShape>::resize` (0x00880400) expand the same store sequence in
  line, so the element they construct is the class this constructor belongs to.
- **0x0087EB30** stores type, height (+4), major radius (+8), then the minor
  radius as `type == 2 ? arg4 : arg3`, then three floats copied from a pointer
  argument to +0x10, a null string and the byte 1: the same element built from
  values. The `type == GEOMETRY_BOX` selection is the one the matched
  `GeometryInfo::set` (0x008804E0) expands in line.
- **0x0087DBA0** switches on +0 (0: +8; 1, 2: +4) and adds +0x18. The matched
  `GeometryInfo::getMaxHeightAbovePosition` (0x0087E000) expands exactly this
  per element of the vector at +0x2C. Its neighbour 0x0087DBD0 is the matched
  `GeometryShape::getMaxHeightBelowPosition`.
- **0x0087ECC0** bounds-checks an index against the vector at this+0x2C with
  0x24 stride and stores a byte at element+0x20: receiver is GeometryInfo,
  target is a shape's enabled byte.
- **0x0087E900** reads a 0x24-byte element's +0x10..+0x18, turns x and y by the
  angle argument and adds a position; its two call sites (0x0087F342,
  0x0087F386) are in the body at 0x0087F2F0, which walks two GeometryInfo shape
  vectors.
- No direct call or thunk reaches 0x0087DBA0, 0x0087EB30, 0x0087EB80 or
  0x0087ECC0 (rel32 scan of .text).

## Names

- `GeometryShape::GeometryShape()` and `GeometryShape::GeometryShape(GeometryType,
  Real, Real, Real, const Coord3D&)`: constructors take the class's name;
  parameter roles follow the stores above.
- `GeometryShape::getMaxHeightAbovePosition`: Zero Hour's
  `GeometryInfo::getMaxHeightAbovePosition` switch (sphere: major radius;
  cylinder, box: height) applied to one shape, paired with the Below twin next
  to it. The per-shape placement is BFME 1's; the method name is carried from
  Zero Hour.
- `GeometryInfo::rva0087ECC0` and free `rva0087E900`: roles are known, EA's
  names are not, so both keep their address.

## Carried from the donor (lead only)

BFME2-Rebuild d4b755ce67 `src/Code/Libraries/Source/geometry/Geometry.cpp`
writes the same bodies as `GeometryInfo::setFlag(Int, char)` and
`calcShapePosition`. Neither name is used here.

## Not established

- 0x0087E900 returns BFME's `Coord3D` class (member-wise copy constructor) by
  value. Geometry.cpp still builds on coord.h's struct, so the row's name
  spells the return type `GeometryOffset`, this header's stand-in for that
  class. The spelling changes when the unit moves to coord3d.h.
- `GeometryShape` remains this project's name for the element.

Probe (tools/probe.py, 2026-12-30): each body EXACT modulo relocation slots at
45, 132, 75, 37 and 56 bytes.
