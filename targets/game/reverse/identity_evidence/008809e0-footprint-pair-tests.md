# The footprint pair tests at 0x008809E0 .. 0x00880D90 belong to the geometry unit

Six rows were matched in five private files under invented types
(`Rva008809E0Transform2D`, `BfmeBoxF0`, `Rva00880D10Info`,
`Rva00880D10Subject`, `BfmeCollisionShape`). They now compile from
game/Libraries/Source/geometry/Geometry.cpp.

## Facts from BFME 1 retail

- Call graph (rel32 scan of .text): 0x00880C30, 0x00880D10 and 0x00880D90 are
  called only from 0x0087F2F0 (`GeometryInfo::bfmeIntersects`, at 0x0087F441,
  0x0087F44E, 0x0087F466, 0x0087F477); 0x00880A30 only from 0x00880D10;
  0x00880AF0 only from 0x00880C30; nothing calls 0x008809E0.
- The three callees of 0x0087F2F0 receive the addresses of its two stack
  records, the ones the constructor at 0x0087F0F0 fills. So their parameters
  are that record type, not three different structs: +0x08 and +0x0C are the
  shape's major and minor radius, +0x24 the placed position, +0x30 the angle.
- 0x00880C30 and 0x00880D10 each build a 0x20-byte stack object with exactly
  the stores of 0x008809E0 (centre, one fsincos, -sin, the two extents, cos,
  sin, cos) and pass it as `this` to 0x00880AF0 / 0x00880A30. Written as calls
  of one constructor they reproduce retail, so 0x008809E0 is that class's
  constructor and the two bodies its members.
- The run lies between GeometryInfo::parseGeometryOther (0x00880780) and the
  first taintmanager body (0x00880DD0).

## Carried from the donor

BFME2-Rebuild d4b755ce67 `src/Code/Libraries/Source/geometry/Geometry.cpp`
keeps the same bodies in its Geometry.cpp (`OrientedBox2D::isWithinDistance`,
`circleIntersectsCircle`, `circleIntersectsBox`). Those names are leads only
and are not used.

## Names

All six keep their address: `Rva008809E0Box2D` (constructor, `rva00880A30`,
`rva00880AF0`) and free `rva00880C30`, `rva00880D10`, `rva00880D90`
(was `bfmeSphereOverlap`, a guessed name: the body compares 2D footprints, and
its callers pass cylinders as well as spheres).

The constructor's last two parameters are spelled `Real` (the retired row said
`int`): they are stored unchanged, which compiles the same either way, and the
callers pass the shape's two radii.

Probe (tools/probe.py, 2026-12-30): 73, 188, 296, 221, 127 and 61 bytes, each
EXACT modulo relocation slots.

## Method name kept (2026-12-30, after the name-regression check)

`Rva008809E0Box2D::contains` keeps the method name the earlier row carried
(`BfmeBoxF0::contains`); only the invented owner is retired.
