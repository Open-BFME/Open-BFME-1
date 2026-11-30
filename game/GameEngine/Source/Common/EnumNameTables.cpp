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

// THE WEAPON-BONUS AND DAMAGE NAME TABLES. Four more .data runs whose readers
// already declare them extern -- Armor.cpp (TheDamageNames), RiderChangeContain.cpp
// (TheBfmeWeaponSetFlagNames) and WeaponBonusSet_parseWeaponBonusSet.cpp (both
// weapon-bonus tables) -- and which no translation unit defined. Retail lays them
// out in one cluster: 0x012ACC70 (damage, 23), 0x012AD4B0 (bonus, 22), 0x012AD50C
// (the six per-bonus fields, 6) and 0x012AD6B0 (weapon set flags, 29).
//
// Extents again come from the pointer runs: each slot is the pointer retail holds
// at VA+4*i and the run ends at the first word that is not a NUL-terminated string
// pointer. None of the four carries a NULL slot.

extern const char *TheWeaponBonusNames[22] =
{
	"GARRISONED",	// 0x012AD4B0 -> 0x01074FE8
	"HORDE",	// 0x012AD4B4 -> 0x010880B8
	"CONTINUOUS_FIRE_MEAN",	// 0x012AD4B8 -> 0x01074860
	"CONTINUOUS_FIRE_FAST",	// 0x012AD4BC -> 0x01074844
	"NATIONALISM",	// 0x012AD4C0 -> 0x010A1234
	"PLAYER_UPGRADE",	// 0x012AD4C4 -> 0x01073A84
	"DRONE_SPOTTING",	// 0x012AD4C8 -> 0x010A1220
	"DEMORALIZED_OBSOLETE",	// 0x012AD4CC -> 0x010A1204
	"ENTHUSIASTIC",	// 0x012AD4D0 -> 0x010A11F4
	"VETERAN",	// 0x012AD4D4 -> 0x01073AA0
	"ELITE",	// 0x012AD4D8 -> 0x01073A98
	"HERO",	// 0x012AD4DC -> 0x010741B8
	"BATTLEPLAN_BOMBARDMENT",	// 0x012AD4E0 -> 0x010A11D8
	"BATTLEPLAN_HOLDTHELINE",	// 0x012AD4E4 -> 0x010A11BC
	"BATTLEPLAN_SEARCHANDDESTROY",	// 0x012AD4E8 -> 0x010A1198
	"SUBLIMINAL",	// 0x012AD4EC -> 0x010A1188
	"SOLO_HUMAN_EASY",	// 0x012AD4F0 -> 0x010A1174
	"SOLO_HUMAN_NORMAL",	// 0x012AD4F4 -> 0x010A115C
	"SOLO_HUMAN_HARD",	// 0x012AD4F8 -> 0x010A1148
	"SOLO_AI_EASY",	// 0x012AD4FC -> 0x010A1138
	"SOLO_AI_NORMAL",	// 0x012AD500 -> 0x010A1124
	"SOLO_AI_HARD",	// 0x012AD504 -> 0x010A1114
};

extern const char *TheWeaponBonusFieldNames[6] =
{
	"DAMAGE",	// 0x012AD50C -> 0x010A110C
	"RADIUS",	// 0x012AD510 -> 0x010A1104
	"RANGE",	// 0x012AD514 -> 0x0107511C
	"RATE_OF_FIRE",	// 0x012AD518 -> 0x010A10F4
	"PRE_ATTACK",	// 0x012AD51C -> 0x010A10E4
	"FIRING",	// 0x012AD520 -> 0x010A10DC
};

extern const char *TheBfmeWeaponSetFlagNames[29] =
{
	"VETERAN",	// 0x012AD6B0 -> 0x01073AA0
	"ELITE",	// 0x012AD6B4 -> 0x01073A98
	"HERO",	// 0x012AD6B8 -> 0x010741B8
	"PLAYER_UPGRADE",	// 0x012AD6BC -> 0x01073A84
	"PASSENGER_TYPE_ONE",	// 0x012AD6C0 -> 0x010A1580
	"PASSENGER_TYPE_TWO",	// 0x012AD6C4 -> 0x010A1568
	"GARRISONED",	// 0x012AD6C8 -> 0x01074FE8
	"CLOSE_RANGE",	// 0x012AD6CC -> 0x010A1558
	"RAMPAGE",	// 0x012AD6D0 -> 0x010A154C
	"CONTESTING_BUILDING",	// 0x012AD6D4 -> 0x01073464
	"WEAPON_RIDER1",	// 0x012AD6D8 -> 0x010A153C
	"WEAPON_RIDER2",	// 0x012AD6DC -> 0x010A152C
	"WEAPON_RIDER3",	// 0x012AD6E0 -> 0x010A151C
	"WEAPON_RIDER4",	// 0x012AD6E4 -> 0x010A150C
	"WEAPON_RIDER5",	// 0x012AD6E8 -> 0x010A14FC
	"WEAPON_RIDER6",	// 0x012AD6EC -> 0x010A14EC
	"WEAPON_RIDER7",	// 0x012AD6F0 -> 0x010A14DC
	"WEAPON_RIDER8",	// 0x012AD6F4 -> 0x010A14CC
	"SPECIAL_ONE",	// 0x012AD6F8 -> 0x010A14BC
	"SPECIAL_TWO",	// 0x012AD6FC -> 0x010A14AC
	"CONTAINED",	// 0x012AD700 -> 0x010A14A0
	"MOUNTED",	// 0x012AD704 -> 0x01074218
	"ENRAGED",	// 0x012AD708 -> 0x010733A4
	"SPECIAL_UPGRADE",	// 0x012AD70C -> 0x010A148C
	"WEAPONSET_TOGGLE_1",	// 0x012AD710 -> 0x01073DEC
	"WEAPONSET_TOGGLE_2",	// 0x012AD714 -> 0x01073DD4
	"WEAPONSET_TOGGLE_3",	// 0x012AD718 -> 0x01073DBC
	"WEAPONSET_HERO_MODE",	// 0x012AD71C -> 0x01073DA4
	"WEAPONSET_ONE_RING_MODE",	// 0x012AD720 -> 0x010A1470
};

extern const char *TheDamageNames[23] =
{
	"FORCE",	// 0x012ACC70 -> 0x01075614
	"CRUSH",	// 0x012ACC74 -> 0x0107560C
	"SLASH",	// 0x012ACC78 -> 0x01075604
	"PIERCE",	// 0x012ACC7C -> 0x010755FC
	"SIEGE",	// 0x012ACC80 -> 0x010755F4
	"STRUCTURAL",	// 0x012ACC84 -> 0x01075628
	"FLAME",	// 0x012ACC88 -> 0x0107567C
	"HEALING",	// 0x012ACC8C -> 0x010755E8
	"UNRESISTABLE",	// 0x012ACC90 -> 0x010755D8
	"WATER",	// 0x012ACC94 -> 0x010755D0
	"PENALTY",	// 0x012ACC98 -> 0x010755C4
	"FALLING",	// 0x012ACC9C -> 0x010755B8
	"TOPPLING",	// 0x012ACCA0 -> 0x010755AC
	"REFLECTED",	// 0x012ACCA4 -> 0x010756DC
	"PASSENGER",	// 0x012ACCA8 -> 0x010749D0
	"MAGIC",	// 0x012ACCAC -> 0x01075674
	"CHOP",	// 0x012ACCB0 -> 0x010755A4
	"HERO",	// 0x012ACCB4 -> 0x010741B8
	"SPECIALIST",	// 0x012ACCB8 -> 0x01075594
	"URUK",	// 0x012ACCBC -> 0x0107558C
	"HERO_RANGED",	// 0x012ACCC0 -> 0x0107557C
	"FLY_INTO",	// 0x012ACCC4 -> 0x01075570
	"UNDEFINED",	// 0x012ACCC8 -> 0x0107561C
};
