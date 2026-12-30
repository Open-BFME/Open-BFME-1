// cl: /O2 /Ob0 /G6

// GeometryInfo::rva0087E150 is matched in Geometry.cpp.  Only its out-of-range
// shape is left here: the data row names this file and this placeholder type, and
// data rows are moved by their own tool, which cannot yet re-home one.
struct BfmeShapeE15
{
	char m[0x24];
};

// Full 0x24-byte out-of-range sentinel at retail VA 0x012D4CE8.
// The three IEEE 1.0f words at +4/+8/+12 and byte 1 at +0x20
// are initialized in the shipped image; the remaining bytes are zero.
BfmeShapeE15 g_bfmeBadE15 = {{
	0, 0, 0, 0,
	0, 0, -128, 63,
	0, 0, -128, 63,
	0, 0, -128, 63,
	0, 0, 0, 0,
	0, 0, 0, 0,
	0, 0, 0, 0,
	0, 0, 0, 0,
	1, 0, 0, 0
}};
