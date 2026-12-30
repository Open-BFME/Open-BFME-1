# GeometryInfo::get2DBounds at 0x0087E370 (was ?method@Rva0087E370@@QBEXABUCoord3D@@MAAURegion2D@@@Z)

The 734-byte body at 0x0087E370 was matched under an address-derived owner,
`Rva0087E370::method(const Coord3D &, Real, Region2D &) const`.

**Owner and name, from a BFME 1 caller and its Zero Hour twin.** The matched
`?ClassifyObjectFootprint@Pathfinder@@AAEXPAVObject@@_N1@Z` (0x003FA5B0) calls
this body on the object's geometry with the object's position, its orientation
and a local Region2D, then turns the region into pathfind cells. Zero Hour's
`Pathfinder::classifyObjectFootprint` (GeneralsMD AIPathfind.cpp:3422) is
`obj->getGeometryInfo().get2DBounds(*obj->getPosition(), obj->getOrientation(), objBounds)`
at that point. The matched Drawable body at 0x00420B60 calls it the same way on
`Object::getGeometryInfo()`.

**Signature, from BFME 1 retail.** `this` in ECX, three stack arguments and
`ret 0xC`: a pointer read as three floats, a float used by fsin/fcos, and a
pointer written as four floats (lo.x, lo.y, hi.x, hi.y). That is Zero Hour's
`get2DBounds(const Coord3D &geomCenter, Real angle, Region2D &bounds) const`.

**Body.** It starts the region at the centre, then for each enabled 0x24-byte
shape at +0x2C offsets the centre through 0x0087DB10 and applies Zero Hour's
switch: sphere and cylinder grow the region by the major radius, box by the
four rotated corners in Zero Hour's order. BFME runs it once per shape.

**Not established.** The name of the per-shape helper at 0x0087DB10
(`?bfmeApplyVNB@BfmeXformVNB@@QAEXPAUBfmeVecVNB@@M@Z`) stays as it is.

Probe: 734/734 bytes in game/Libraries/Source/geometry/Geometry.cpp.
