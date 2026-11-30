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

// THE THING-TEMPLATE NAME TABLES. ThingTemplate.cpp declares all six extern (two
// of them through __identifier("?name@@mangling")), and none had a definition or
// a data row: dir32 recorded the six VAs from the readers, so a clean link reported
// them unresolved. They are one contiguous .data cluster in retail -- 0x012AC2EC
// (RadarPriority), 0x012AC3A0 (BuildCompletion), 0x012AC3B0 (BuildableStatus),
// 0x012AC3C8 (EditorSorting), 0x012AC410 (browser names, 58) and 0x012AC4FC
// (dead-collide sizes) -- each a run of string pointers.
//
// EXTENTS ARE MEASURED, NOT GUESSED. Each slot below is the pointer retail holds
// there (0x012AC2EC + 4*i), every target is a NUL-terminated string, and the run
// ends where the next word stops being a string pointer. RadarPriorityNames is the
// only one with a NULL terminator in its run (slot 5 at 0x012AC300, followed by
// TheShadowNames at 0x012AC304), so it is 6 slots and not 5.

extern const char *RadarPriorityNames[6] =
{
	"INVALID",	// 0x012AC2EC -> 0x01092DC4
	"NOT_ON_RADAR",	// 0x012AC2F0 -> 0x01092DB4
	"STRUCTURE",	// 0x012AC2F4 -> 0x010739E8
	"UNIT",	// 0x012AC2F8 -> 0x01092DAC
	"LOCAL_UNIT_ONLY",	// 0x012AC2FC -> 0x01092D98
	0,				// 0x012AC300
};

extern const char *BuildCompletionNames[3] =
{
	"INVALID",	// 0x012AC3A0 -> 0x01092DC4
	"APPEARS_AT_RALLY_POINT",	// 0x012AC3A4 -> 0x01092BE8
	"PLACED_BY_PLAYER",	// 0x012AC3A8 -> 0x01092BD4
};

extern const char *BuildableStatusNames[4] =
{
	"Yes",	// 0x012AC3B0 -> 0x01092BD0
	"Ignore_Prerequisites",	// 0x012AC3B4 -> 0x01092BB4
	"No",	// 0x012AC3B8 -> 0x01092BB0
	"Only_By_AI",	// 0x012AC3BC -> 0x01092BA0
};

extern const char *EditorSortingNames[16] =
{
	"NONE",	// 0x012AC3C8 -> 0x010736D8
	"STRUCTURE",	// 0x012AC3CC -> 0x010739E8
	"UNIT",	// 0x012AC3D0 -> 0x01092DAC
	"SHRUBBERY",	// 0x012AC3D4 -> 0x01088764
	"MISC_MAN_MADE",	// 0x012AC3D8 -> 0x01092B90
	"MISC_NATURAL",	// 0x012AC3DC -> 0x01092B80
	"DEBRIS",	// 0x012AC3E0 -> 0x01092B78
	"SYSTEM",	// 0x012AC3E4 -> 0x01092B70
	"AUDIO",	// 0x012AC3E8 -> 0x01092B68
	"TEST",	// 0x012AC3EC -> 0x01092B60
	"FOR_REVIEW",	// 0x012AC3F0 -> 0x01092B50
	"ROAD",	// 0x012AC3F4 -> 0x01092B48
	"WAYPOINT",	// 0x012AC3F8 -> 0x01092B3C
	"EMITTERS",	// 0x012AC3FC -> 0x01092B30
	"SCORCH",	// 0x012AC400 -> 0x01092B28
	"OBSOLETE",	// 0x012AC404 -> 0x01092B1C
};

extern const char *const ThingTemplateBrowserNames012AC410[58] =
{
	"NONE",	// 0x012AC410 -> 0x010736D8
	"STRUCTURE",	// 0x012AC414 -> 0x010739E8
	"UNIT",	// 0x012AC418 -> 0x01092DAC
	"SHRUBBERY",	// 0x012AC41C -> 0x01088764
	"MISC_MAN_MADE",	// 0x012AC420 -> 0x01092B90
	"MISC_NATURAL",	// 0x012AC424 -> 0x01092B80
	"DEBRIS",	// 0x012AC428 -> 0x01092B78
	"SYSTEM",	// 0x012AC42C -> 0x01092B70
	"AUDIO",	// 0x012AC430 -> 0x01092B68
	"TEST",	// 0x012AC434 -> 0x01092B60
	"FOR_REVIEW",	// 0x012AC438 -> 0x01092B50
	"ROAD",	// 0x012AC43C -> 0x01092B48
	"WAYPOINT",	// 0x012AC440 -> 0x01092B3C
	"EMITTERS",	// 0x012AC444 -> 0x01092B30
	"SCORCH",	// 0x012AC448 -> 0x01092B28
	"OBSOLETE",	// 0x012AC44C -> 0x01092B1C
	"NEXT",	// 0x012AC450 -> 0x01080ED8
	"GONDOR",	// 0x012AC454 -> 0x01087B6C
	"ROHAN",	// 0x012AC458 -> 0x01087B74
	"MORDOR",	// 0x012AC45C -> 0x01087B64
	"ISENGARD",	// 0x012AC460 -> 0x01087B58
	"NEUTRAL",	// 0x012AC464 -> 0x01087AEC
	"PROPS",	// 0x012AC468 -> 0x01092B14
	"HEROES",	// 0x012AC46C -> 0x01092B0C
	"TROOPS",	// 0x012AC470 -> 0x01092B04
	"REGION",	// 0x012AC474 -> 0x01092AFC
	"MINAS_TIRITH",	// 0x012AC478 -> 0x01092AEC
	"OSGILIATH",	// 0x012AC47C -> 0x01092AE0
	"DEAD_MARSHES",	// 0x012AC480 -> 0x01092AD0
	"EDORAS",	// 0x012AC484 -> 0x01092AC8
	"HELMS_DEEP",	// 0x012AC488 -> 0x01092AB8
	"PATHS_OF_DEAD",	// 0x012AC48C -> 0x01092AA8
	"FANGORN_FOREST",	// 0x012AC490 -> 0x01092A94
	"MISTY_MOUNTAINS",	// 0x012AC494 -> 0x01092A80
	"RIVENDELL",	// 0x012AC498 -> 0x01092A74
	"MORIA",	// 0x012AC49C -> 0x01092A6C
	"SHIRE",	// 0x012AC4A0 -> 0x01092A64
	"MISC_VILLAGE",	// 0x012AC4A4 -> 0x01092A54
	"MISC_TALL_GRASSLAND",	// 0x012AC4A8 -> 0x01092A3C
	"MISC_TOWN",	// 0x012AC4AC -> 0x01092A30
	"MISC_WOODLAND",	// 0x012AC4B0 -> 0x01092A20
	"MISC_WATER",	// 0x012AC4B4 -> 0x01092A10
	"ROCKS",	// 0x012AC4B8 -> 0x01092A08
	"TREES",	// 0x012AC4BC -> 0x01092A00
	"WEATHERTOP",	// 0x012AC4C0 -> 0x010929F0
	"LOTHLORIEN",	// 0x012AC4C4 -> 0x010929E0
	"AMON_HEN",	// 0x012AC4C8 -> 0x010929D4
	"CIRITH_UNGOL",	// 0x012AC4CC -> 0x010929C4
	"ITHILIEN",	// 0x012AC4D0 -> 0x010929B8
	"MOUNTAINS",	// 0x012AC4D4 -> 0x010929AC
	"GRASSLANDS",	// 0x012AC4D8 -> 0x0109299C
	"FORESTS",	// 0x012AC4DC -> 0x01092990
	"BARREN",	// 0x012AC4E0 -> 0x01092988
	"AI",	// 0x012AC4E4 -> 0x01092984
	"TACTICAL_MARKERS",	// 0x012AC4E8 -> 0x01092970
	"CINEMATICS",	// 0x012AC4EC -> 0x01092960
	"SKYBOXES",	// 0x012AC4F0 -> 0x01092954
	"ATMOSPHERIC_EFFECTS",	// 0x012AC4F4 -> 0x0109293C
};

extern const char *const ThingTemplateDeadCollideSizeNames012AC4FC[3] =
{
	"SMALL",	// 0x012AC4FC -> 0x01092934
	"MEDIUM",	// 0x012AC500 -> 0x0109292C
	"LARGE",	// 0x012AC504 -> 0x01092924
};
