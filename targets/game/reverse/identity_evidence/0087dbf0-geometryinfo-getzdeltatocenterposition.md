# GeometryInfo::getZDeltaToCenterPosition at 0x0087DBF0 (was ?bfmeZDeltaToCenter@BfmeBoundaryGeometry3D@@QBEMXZ)

The 4-byte body at 0x0087DBF0 (`fld dword ptr [ecx+0x20]; ret`) was matched as
`BfmeBoundaryGeometry3D::bfmeZDeltaToCenter`, an invented class.

**Owner, from BFME 1 retail.** Every known caller passes a GeometryInfo:
- `?distCalcProc_BoundaryAndBoundary_3D@@YAMPBUCoord3D@@PBVObject@@H@Z`
  (0x009F4860) calls it on the geometry of each object and adds the result to
  the z difference;
- the 109-byte body at 0x0018CE80 calls it on the member at `this+0xAC` of an
  object whose position is at +0x38. ObjectGeometry.cpp proves that
  Object+0xAC..+0x107 is the GeometryInfo and +0x38 the position;
- `AIGiantBirdSwoopState::onEnter` (0x002C3020) calls it on a local built by
  the matched GeometryInfo copy constructor (0x000FFD10) from Object+0xAC.

**Name, from the Zero Hour twin of a BFME 1 caller.** Zero Hour's
`distCalcProc_BoundaryAndBoundary_3D` (GeneralsMD PartitionManager.cpp:903)
computes the z difference with `geomB->getZDeltaToCenterPosition()`. The BFME
body of that same-named function makes this call at that point.

**Body.** Zero Hour returns `(m_type == GEOMETRY_SPHERE) ? 0 : m_height * 0.5`.
BFME returns the float at +0x20. That is the z of the three floats at +0x18,
which the matched `GeometryInfo::calcBoundingStuff` (0x0087EE60) fills with the
middle of the shapes' bounds, `(max + min) * 0.5` per axis. The stored value is
the multi-shape form of the same quantity.

**Not established.** No Zero Hour name is claimed for the member at +0x18.

Probe: 4/4 bytes, no relocation, in game/Libraries/Source/geometry/Geometry.cpp.
