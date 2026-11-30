// Two of the enum name tables SAGE parses INI with: a NUL-terminated array of
// `const char *` in declaration order, which is how INI::scanIndexList maps a
// token to an enumerator index.
//
// WHY THEY LIVE IN A DATA-ONLY UNIT. Both were unowned data names: dir32 recorded
// ?TheLocomotorSetNames@@3PAPBDA at VA 0x012B1220 and ?TheShadowNames@@3PAPBDA at
// VA 0x012AC304 because matched rows read them (AIUpdate.cpp scans a locomotor
// set name, and the shadow-name parser indexes the other), but no translation
// unit defined either, so both would have failed a clean link.
//
// WHAT RETAIL HOLDS. name_tables.tsv rows 0x012b1220 (14 names) and 0x012ac304
// (13 names) are the maximal runs; each is followed by a NUL pointer - slot 14 at
// 0x012B1258 and slot 13 at 0x012AC33C - which fixes each extent at 60 and 56
// bytes, and the datum after each (a float at 0x012B125C, two pointers at
// 0x012AC340) is not part of them. Every string below is that table slot's
// pointer target in the image, and the compiler's literal for each is pinned at
// that address in symbols.csv.
extern const char *TheLocomotorSetNames[15] =
{
	"SET_NORMAL",			// 0x010B92CC
	"SET_NORMAL_UPGRADED",		// 0x010B92B4
	"SET_FREEFALL",			// 0x010B92A4
	"SET_WANDER",			// 0x010B9294
	"SET_PANIC",			// 0x010B9288
	"SET_TAXIING",			// 0x010B9278
	"SET_SUPERSONIC",		// 0x010B9264
	"SET_MOUNTED",			// 0x010B9254
	"SET_ENRAGED",			// 0x010B9244
	"SET_SCARED",			// 0x010B9234
	"SET_CONTAINED",		// 0x010B9224
	"SET_COMBO",			// 0x010B9218
	"SET_COMBO2",			// 0x010B9208
	"SET_COMBO3",			// 0x010B91F8
	0,				// 0x012B1258
};

extern const char *TheShadowNames[14] =
{
	"SHADOW_DECAL",				// 0x01092D88
	"SHADOW_VOLUME",			// 0x01092D78
	"SHADOW_VOLUME_NEW",			// 0x01092D60
	"SHADOW_DYNAMIC_PROJECTION",		// 0x01092D40
	"SHADOW_DIRECTIONAL_PROJECTION",	// 0x01092D1C
	"SHADOW_ALPHA_DECAL",			// 0x01092D04
	"SHADOW_ADDITIVE_DECAL",		// 0x01092CE8
	"SHADOW_VOLUME_NON_SELF_1",		// 0x01092CC8
	"SHADOW_VOLUME_NON_SELF_2",		// 0x01092CA8
	"SHADOW_VOLUME_NON_SELF_3",		// 0x01092C88
	"SHADOW_ALPHA_DECAL_DYNAMIC",		// 0x01092C68
	"SHADOW_ADDITIVE_DECAL_DYNAMIC",	// 0x01092C44
	"SHADOW_MERGE_DECAL",			// 0x01092C2C
	0,					// 0x012AC33C
};
