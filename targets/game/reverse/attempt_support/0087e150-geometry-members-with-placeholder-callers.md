# Six GeometryInfo members that compile exactly but cannot move yet

Rows 0x0087E8D0, 0x0087F9C0, 0x0087E150, 0x0087DC00, 0x0087DC20 and 0x0087DC30
are matched in private split files under invented owners
(`BfmeThingTemplateShadowSelector`, `BfmeObjF9`, `BfmeObjE15`, `Rva0087DC00`,
`BfmeGeometryInfo`). Written as ordinary GeometryInfo members on the canonical
geometry.h they reproduce retail from
game/Libraries/Source/geometry/Geometry.cpp: the bodies are in
`0087e150-geometry-members-with-placeholder-callers.cpp.txt` (tools/probe.py,
EXACT modulo relocation slots; 0x0087DC30 not probed).

## Why they are not landed

Moving a row gives it a GeometryInfo name, and every matched caller names the
old owner through its own private class view, several through member-pointer
unions (`call.emitter = &BfmeThingTemplateShadowSelector::usePluralShadowName`).
Caller files, by old owner: ShadowSelector 4, BfmeObjF9::setFlag 7,
BfmeObjE15 11, Rva0087DC00 5, box radii 9; about 30 distinct files plus
generated assembly that needs the old pins kept. AGENTS.md pauses bulk renames
during the verifier upgrade, so this was left for when that lifts.

## What transfers

- `getGeometryShape` is the name ea_evidence.csv carries for 0x0087E150 (route
  chain, aligned). The out-of-range answer is a file-static default shape
  (`static GeometryShape s_defaultShape;`), which needs its data row and
  dynamic initialiser placed with the body.
- 0x0087F9C0 and the landed 0x0087FA50 need `AsciiString::compare(const
  AsciiString&)` in line (`it->m_name.compare(name) == 0`); `operator==` calls
  out of line and misses. The flag store is `(Bool &)flag` (BFME2-Rebuild
  d4b755ce67 uses the same spelling in `GeometryInfo::setFlag`).
- 0x0087E8D0 is "exactly one shape and it is a box". WorldBuilder has the
  assert text `bridgeObj->getGeometryInfo().isBox()`; nothing ties that name to
  this address yet. The current name `usePluralShadowName` is a guess from one
  caller.
- 0x0087DC20/30 return +0x24 and +0x28, which calcBoundingStuff fills; their
  `boxMajorRadius`/`boxMinorRadius` names come from one caller.

Inputs: cl 13.10, unit flags `/DNDEBUG /MD /EHs-c- /D_STLP_USE_STATIC_LIB`,
`// stlport`; donor BFME2-Rebuild d4b755ce67
`src/Code/Libraries/Source/geometry/Geometry.cpp`.
