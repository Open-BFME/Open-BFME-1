// cl: /O2 /Ob0 /G6
// The 0.67 that GeometryInfo::rva0087EBB0 (game/Libraries/Source/geometry/Geometry.cpp,
// retail 0x0087EBB0) multiplies the height by.  That body now uses the literal; only
// this named copy of the constant is left here, because its data row names this file
// and data rows are moved by their own tool, which cannot yet re-home one.
// Retail bytes: 1F 85 2B 3F.
extern const float g_Va01132A80 = 0.67f;
