// cl: /MD /DNDEBUG
//
// zlib 1.1.4's error table, `z_errmsg[10]`, which upstream defines in zutil.c
// as ten string pointers.  It is recovered in C++ rather than in zutil.c
// because two of its slots are the EMPTY string and retail's copy of the table
// points them at ONE SPECIFIC empty-string site, which the C spelling in
// zutil.c cannot name.
//
// THE MEASUREMENT.  Retail .rdata VA 0x012C5E40 (40 B) holds ten pointers:
//
//   slot 0  0x0112D3B4  "need dictionary"        Z_NEED_DICT       2
//   slot 1  0x0112DEC4  "stream end"             Z_STREAM_END      1
//   slot 2  0x0107301C  ""                       Z_OK              0
//   slot 3  0x0112DEB8  "file error"             Z_ERRNO         (-1)
//   slot 4  0x0112DEA8  "stream error"           Z_STREAM_ERROR  (-2)
//   slot 5  0x0112DE9C  "data error"             Z_DATA_ERROR    (-3)
//   slot 6  0x0112DE88  "insufficient memory"    Z_MEM_ERROR     (-4)
//   slot 7  0x0112DE78  "buffer error"           Z_BUF_ERROR     (-5)
//   slot 8  0x0112DE60  "incompatible version"   Z_VERSION_ERROR (-6)
//   slot 9  0x0107301C  ""                       sentinel
//
// which is exactly upstream's list, in upstream's order, with upstream's two
// empty slots -- so the source is pristine and only the spelling of the empty
// slots is a decision.
//
// THE TWO EMPTY STRINGS OF THIS IMAGE.  `""` has two copies in retail: the one
// at VA 0x0107388B, which the char* comparison helpers (StringBase<char>::
// compare, UnicodeString::str, operator<<, ???) reach, and the one at
// 0x0107301C, which a hundred other call sites reach.  Our compiler emits one
// COMDAT for `""`, and symbols.csv can pin it at exactly one address, so a
// table cannot express "the other copy" by writing `""`: that spells the pinned
// site, and the row is then refused.  The 0x0107301C copy is a LEDGER ROW in its
// own right -- `?g_Rva0107301CEmptyString@@3QBDB`, 1 B, matched, defined in
// game/GameEngine/Source/Common/Rva00770E70Ctor.cpp -- so retail's slot is
// reachable through that owner's name.  Referencing the named owner is the
// ownership rule: the site the ledger can row is the site the table points at,
// and no second pin (which pin_consistency refuses as a non-text duplicate) is
// needed.  Both zlib error tables in this image point at that same copy.
//
// C linkage keeps the symbol `_z_errmsg`, which is how dir32 spells it; the
// declaration below mangles to the row's name because it reuses the row's
// spelling.  The array itself is CONST, and that is measured, not stylistic:
// retail puts this table in read-only .rdata (0x012C5E40), so the pointers are
// not writable, unlike the D3DX copy below which retail leaves in .data.  A
// non-const declaration here lands the array in .data and the row is refused on
// its section.

extern const char g_Rva0107301CEmptyString[];

extern "C" const char * const z_errmsg[10] = {
"need dictionary",     /* Z_NEED_DICT       2  */
"stream end",          /* Z_STREAM_END      1  */
g_Rva0107301CEmptyString, /* Z_OK           0  */
"file error",          /* Z_ERRNO         (-1) */
"stream error",        /* Z_STREAM_ERROR  (-2) */
"data error",          /* Z_DATA_ERROR    (-3) */
"insufficient memory", /* Z_MEM_ERROR     (-4) */
"buffer error",        /* Z_BUF_ERROR     (-5) */
"incompatible version",/* Z_VERSION_ERROR (-6) */
g_Rva0107301CEmptyString};

// The SECOND copy of the same upstream table in this image. Retail holds it
// non-const: VA 0x012E4E94 is in .data, not .rdata, so the array -- not just
// the strings it points at -- is writable there, and the declaration below is
// deliberately non-const to keep it in .data. dir32 names this copy
// `_d3dx_z_errmsg` (the D3DX family's statically linked zlib), and it holds the
// same ten pointers as _z_errmsg above, both empty slots included, which is why
// it is defined here beside the readable one rather than in a D3DX unit.
//
// NOTHING IN THE IMAGE REFERENCES IT: neither its VA nor its RVA appears as a
// 32-bit operand anywhere, so no matched body constrains this row -- the bytes
// and dir32's name are the whole evidence. Measured extent is the same 40 B;
// 0x012E4E94+0x28 begins unrelated scalars (0, 9, 5, 0x760 ...).
extern "C" const char *d3dx_z_errmsg[10] = {
"need dictionary",
"stream end",
g_Rva0107301CEmptyString,
"file error",
"stream error",
"data error",
"insufficient memory",
"buffer error",
"incompatible version",
g_Rva0107301CEmptyString};
