# 0x0087FA50 is a GeometryInfo member (was ?rva0087FA50@BfmeObjF9@@QAEXABVBfmeStrF9@@D@Z)

## Facts from BFME 1 retail

- The 311-byte body walks [this+0x2C, this+0x30) by 0x24 twice, comparing the
  AsciiString at element+0x1C with its first argument and reading or writing
  the byte at element+0x20. That vector is GeometryInfo's shape vector: the
  matched `GeometryInfo::calcBoundingStuff` (0x0087EE60) and
  `GeometryInfo::set` (0x008804E0) use the same members.
- Its matched callers pass Object's geometry (Object+0xAC):
  `ActiveBody::setCorrectDamageState` (0x00210BF0) and the body at 0x00210730.
- WorldBuilder's assert paths place the address in
  `Libraries\Source\geometry\Geometry.cpp` (ea_evidence.csv 0x0087FA50, wb1).

So the receiver is GeometryInfo and the argument an AsciiString; `BfmeObjF9`
and `BfmeStrF9` were one file's private views of them.

## Name

Unchanged: the method keeps its address. ea_evidence.csv carries
`GeometryInfo::setActiveAllShapesNotMatchingLabel` for this address (route
chain, aligned); that rename belongs to tools/ea_queue.py.

The second parameter is spelled `bool`: both spellings give the same bytes, and
the body stores it into the shapes' Bool.

Probe (tools/probe.py, 2026-12-30): 311/311 EXACT modulo relocation slots from
game/Libraries/Source/geometry/Geometry.cpp.
