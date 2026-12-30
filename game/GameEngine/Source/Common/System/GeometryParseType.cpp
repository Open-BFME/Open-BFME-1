// Open-BFME: the public copy of the geometry type-name table, VA 0x012D4CD8.
//
// GeometryInfo::parseGeometryType (retail 0x00880480) now lives in
// game/Libraries/Source/geometry/Geometry.cpp, which reads the table as the
// static array geometry.h defines under DEFINE_GEOMETRY_NAMES, as Zero Hour
// does.  This file keeps the externally visible definition only because
// GeometryParseAdditional.cpp and GeometryParseOther.cpp still sit outside that
// unit and reach the table by name.  When they move in, this file goes.
//
// BFME-2 donor 486d26ceaafb owns the complete enum-name table.
// BFME-1 independently has these three literal pointers at VA 0x012D4CD8
// followed by null. Independent scalar defaults begin at VA 0x012D4CE8.
extern "C" const char *const GeometryNames[] = { "SPHERE", "CYLINDER", "BOX", 0 };
