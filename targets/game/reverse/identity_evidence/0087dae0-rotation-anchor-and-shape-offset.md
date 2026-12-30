# 0x0087DAE0, 0x0087DB10 and 0x0087E0D0: three more geometry-unit bodies under invented owners

Matched before as free `parseGeometryRotationAnchorOffset`
(SmallIniParseCallbacks.cpp), `BfmeXformVNB::bfmeApplyVNB` (BfmeConv1501.cpp) and
`BfmeCalcBWF::bfmeCalcBWF` (BfmeCalcBWF.cpp). They now compile from
game/Libraries/Source/geometry/Geometry.cpp on the canonical geometry.h.

## Facts from BFME 1 retail

- 0x0087DAE0 is the first body of the run WorldBuilder attributes to
  `Libraries\\Source\\geometry\\Geometry.cpp`. ThingTemplate's field table
  registers it for "GeometryRotationAnchorOffset" with the GeometryInfo offset
  0x60, like the other GeometryInfo parse callbacks. It adds 8 to `store` and
  tail-calls `INI::parseCoord2D`: the field is a Coord2D at GeometryInfo+0x08.
- 0x0087E0D0 is thiscall on the thing template's GeometryInfo (its matched
  callers 0x00087CC0 and 0x00087CF0 pass template+0x60). It copies a Coord3D,
  compares the two floats at +0x08 and +0x0C with zero, and otherwise adds
  them, turned by its angle argument, to x and y. Those are the same two floats
  0x0087DAE0 parses.
- 0x0087DB10 is thiscall on one 0x24-byte shape element: its callers pass
  elements of the vector at GeometryInfo+0x2C (`GeometryInfo::get2DBounds`
  0x0087E3DB, and 0x001C20A9, 0x001C23FD, 0x003FA985 after indexing through
  0x0087E150). It reads the offset at +0x10..+0x18, turns x and y by its angle
  through Trig.cpp's `Cos` / `Sin` (0x00873920, 0x00873910) and adds the result
  to a Coord3D.

## Names

- `GeometryInfo::parseGeometryRotationAnchorOffset`: the function name is the
  retired row's (formed from the field keyword, as its sibling parse callbacks
  are); the owner is new and follows from the store type.
- Member `m_rotationAnchorOffset` at +0x08: from the field keyword.
- `GeometryShape::rva0087DB10` and `GeometryInfo::rva0087E0D0` keep their
  address. `rva0087DB10` is spelled `const`; the retired row was not, the body
  writes nothing to the shape, and both spellings give the same bytes.

Probe (tools/probe.py, 2026-12-30): 16, 134 and 120 bytes EXACT modulo
relocation slots. The plain 0x0087E0D0 needs none of the `volatile` reload the
retired file used.
