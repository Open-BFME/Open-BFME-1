# The contact-point group at 0x0087EBB0, 0x008800D0, 0x00880180 and its record-vector helpers

Seven rows were matched in private files under invented names (`bfmeApplyEB`,
`BfmeObjZH::bfmeSetZH`, `bfmeParseZH`, `bfmeCopyF4`, `bfmeFillF5`,
`BfmeVecCD::overflow`, `BfmeVec50::push_back`). They now compile from
game/Libraries/Source/geometry/Geometry.cpp on the canonical geometry.h.

## Facts from BFME 1 retail

- Call graph (rel32 scan of .text): 0x0087EBB0 is called from
  `GeometryInfo::parseGeometryHeight` (0x0087F1C4) and from 0x00880180
  (0x00880242); 0x008800D0 only from 0x00880180 (0x00880217); 0x0087FCD0 from
  0x008800D0 and 0x0087FF50; 0x0087F4D0 and 0x0087F520 only from 0x0087FCD0;
  nothing calls 0x0087FF50 or 0x00880180 directly.
- 0x00880180 is the parse callback of ThingTemplate's "GeometryContactPoint",
  "AttackContactPoint" and "SwoopContactPoint" fields (the matched field table
  in ThingTemplate.cpp), all with the GeometryInfo offset 0x60. Its `store` is
  therefore a GeometryInfo.
- 0x008800D0 appends a 0x10-byte record (three floats and an AsciiString) to
  the vector at this+0x38, the vector `GeometryInfo::getBestContactPoint`
  (0x0087F590) searches by label and `GeometryInfo::DoXfer` saves.
- 0x0087EBB0 takes the GeometryInfo as a stack argument, calls
  `GeometryInfo::getMaxHeightAbovePosition`, and writes (0, 0, height * 0.67)
  to +0x50, the member getBestContactPoint's trace text calls
  m_innermostContactPoint. It reads private members and receives the object as
  an argument, so it is written as a static member.
- The four helpers are STLport's own code over that record: with the record
  declared as position plus AsciiString, `std::vector<GeometryRecord>` emits
  `__uninitialized_copy` (67 bytes), `__uninitialized_fill_n` (65),
  `_M_insert_overflow` (239) and `push_back` (81) with retail's bytes, and
  0x008800D0 expands `push_back` in line as retail does.

## Names

- The helpers take the names the template gives them.
- `GeometryInfo::rva0087EBB0`, `rva008800D0` and `rva00880180` keep their
  address: their roles are known, EA's names are not. `GeometryRecord` is this
  project's name for the element (BFME2-Rebuild d4b755ce67 uses the same word; a
  lead only).

## Structural inference

The record's position must be a class with an empty default constructor and a
member-by-member copy for `push_back` to be expanded in line (with a plain
struct the compiler calls it out of line: 81 bytes against retail's 165). That
is the behaviour of BFME's Coord3D class; Geometry.cpp spells it
`GeometryOffset` until the unit moves to coord3d.h.

Probe (tools/probe.py, 2026-12-30): 96, 165 and 216 bytes EXACT modulo
relocation slots; helper sizes equal retail's.

## Dependency pin

`vector<GeometryRecord>::_M_insert_overflow` (0x0087FCD0) calls the thunk at
0x0000F4A2, which jumps to 0x000FEB70: an 81-byte body that destroys elements
of stride 0x10 over [this, this+4) and frees the block. Retail was linked
without COMDAT folding, so the copy this caller reaches is
`vector<GeometryRecord>::_M_clear`. symbols.csv pins that name to the thunk
with `route=0x000FEB70`. The body's own row is still a generated placeholder
(`gen-tgrid`, tgrid_103.cpp); it was not renamed.
