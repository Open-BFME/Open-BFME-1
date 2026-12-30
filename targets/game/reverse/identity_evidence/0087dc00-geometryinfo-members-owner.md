# Six bodies whose owner is GeometryInfo (0x0087DC00, DC20, DC30, E150, E8D0, F9C0)

Each was matched in a private split file under an owner invented for that
file: `Rva0087DC00::get`, `BfmeGeometryInfo::boxMajorRadius` /
`boxMinorRadius`, `BfmeObjE15::bfmeAtE15`,
`BfmeThingTemplateShadowSelector::usePluralShadowName`, `BfmeObjF9::setFlag`.

## Facts from BFME 1 retail

- All six are thiscall bodies inside the run WorldBuilder's assert paths
  attribute to `Libraries\Source\geometry\Geometry.cpp` (ea_evidence.csv file
  rows 0x0087DEC0 .. 0x00880020).
- Each reads GeometryInfo's own members at GeometryInfo's offsets:
  0x0087DC00 copies the three floats at +0x18 (the centre calcBoundingStuff
  0x0087EE60 writes); 0x0087DC20 / 0x0087DC30 return +0x24 / +0x28 (also
  written by calcBoundingStuff); 0x0087E150, 0x0087E8D0 and 0x0087F9C0 walk or
  index the 0x24-stride vector at +0x2C, the shape vector of the matched
  `GeometryInfo::set` (0x008804E0). 0x0087F9C0 ends by calling
  `GeometryInfo::calcBoundingStuff`, a private member.
- Their matched callers pass a GeometryInfo: Object's at Object+0xAC, the
  thing template's at +0x60, or a GeometryInfo argument.

One object cannot be six classes, so the invented owners are retired in favour
of GeometryInfo. Written as plain members on the canonical geometry.h, each body
compiles to retail's bytes from game/Libraries/Source/geometry/Geometry.cpp.

## Names

- Method names keep their address (`rva0087DC00`, `rva0087DC20`, `rva0087DC30`,
  `rva0087E150`, `rva0087E8D0`, `rva0087F9C0`): the roles are known, EA's names
  are not established for BFME 1.
- Leads only, not applied: ea_evidence.csv carries
  `GeometryInfo::getGeometryShape` for 0x0087E150 (route chain, aligned);
  WorldBuilder has the assert text `bridgeObj->getGeometryInfo().isBox()`,
  which nothing ties to 0x0087E8D0; BFME2-Rebuild d4b755ce67 calls 0x0087F9C0's
  twin `setFlag`. The retired `usePluralShadowName`, `boxMajorRadius` and
  `boxMinorRadius` were guesses from single callers.

Probe (tools/probe.py, 2026-12-30): each EXACT modulo relocation slots
(0x0087DC30 verified by the landing gate).

## Method names kept (2026-12-30, after the name-regression check)

The first landing of these rows gave the methods address-derived names. The
earlier rows carried descriptive method names under their invented owners, and
nothing found since refutes those names, only the owners. The methods therefore
keep the established names on the real class: `GeometryInfo::get`,
`boxMajorRadius`, `boxMinorRadius`, `usePluralShadowName` and the two
`setFlag` overloads (by name and by index). `rva0087E150` keeps its address:
its earlier name `bfmeAtE15` was itself a placeholder.
