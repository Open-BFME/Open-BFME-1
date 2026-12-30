# 0x0087F2F0 is GeometryInfo::CollidesWith (was ?bfmeIntersects@GeometryInfo@@QBE_NABUCoord3D@@MABV1@0M@Z)

## Facts

- BFME 1 retail: the 480-byte body walks the enabled shapes of two
  GeometryInfo objects, places each pair and dispatches on the two shape types
  to the box/box, round/box and round/round tests.
- WorldBuilder (workshop-vanilla-1.03 worldbuilder.exe): the body at
  0x001243C0, inside the run whose asserts cite
  `Z:\\LOTR\\Code\\Libraries\\Source\\geometry\\Geometry.cpp`, has the same
  structure (the same two shape walks from +0x2C, the same type dispatch) and
  its default case raises "Invalid geometry type in GeometryInfo::CollidesWith."
  The function names itself in its own message. It also asserts
  `ciInfoB.GetType() == GEOMETRY_SPHERE || ciInfoB.GetType() == GEOMETRY_CYLINDER`
  in the round/round arm.
- ea_evidence.csv already carries `GeometryInfo::CollidesWith` for 0x0087F2F0
  (route chain+direct, aligned).

The owner and signature are unchanged; only the method name moves from the
project's placeholder to EA's.

## Carried from the donor

BFME2-Rebuild d4b755ce67 spells the same member `CollidesWith` (its map symbol
`?CollidesWith@GeometryInfo@@QBE_NABVCoord3D@@MABV1@0M@Z`).

Probe: 480/480 EXACT modulo relocation slots from
game/Libraries/Source/geometry/Geometry.cpp.
