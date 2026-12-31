// cl: /DNDEBUG /MD /EHsc
// Open-BFME: AI::parseSideInfo at retail 0x0014BF10, 299 bytes.
// The SideInfo field table identifies this callback. The allocation size and
// member offsets match AISideInfo, whose existing constructor body is named
// ??0Gen_0014B790 at retail 0x0014B6B0 (destructor 0x0014B790).

#include "../../../Include/Common/ScalarTypes.h"

extern "C" int __cdecl memcmp(const void *, const void *, unsigned int);
#pragma intrinsic(memcmp)

#include "../../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

struct FieldParse;

class INI
{
public:
	const char *getNextToken(const char *separators = 0);
	void initFromINI(void *instance, const FieldParse *fieldParse);
	static void parseInt(INI *, void *, void *, const void *);
	static void parseAsciiString(INI *, void *, void *, const void *);
};

#include "../../../Include/Common/FieldParse.h"

class Gen_0014B790
{
public:
	Gen_0014B790();
	virtual ~Gen_0014B790();

	AsciiString m_side;
	Int m_easy;
	Int m_normal;
	Int m_hard;
	char m_skillSets[5 * 0x54];
	AsciiString m_baseDefenseStructure1;
	Gen_0014B790 *m_next;
};

typedef Gen_0014B790 AISideInfo;

class TAiData
{
public:
	void addSideInfo(AISideInfo *info)
	{
		info->m_next = m_sideInfo;
		m_sideInfo = info;
	}

	unsigned char m_pad00[4];
	float m_structureSeconds;
	float m_teamSeconds;
	int m_resourcesWealthy;
	int m_resourcesPoor;
	unsigned int m_forceIdleFramesCount;
	float m_structuresWealthyMod;
	float m_teamWealthyMod;
	float m_structuresPoorMod;
	float m_teamPoorMod;
	float m_teamResourcesToBuild;
	float m_guardInnerModifierAI;
	float m_guardOuterModifierAI;
	float m_guardInnerModifierHuman;
	float m_guardOuterModifierHuman;
	unsigned int m_guardChaseUnitFrames;
	unsigned int m_guardEnemyScanRate;
	unsigned int m_guardEnemyReturnScanRate;
	float m_wallHeight;
	float m_alertRangeModifier;
	float m_aggressiveRangeModifier;
	float m_attackPriorityDistanceModifier;
	float m_skirmishGroupFudgeValue;
	float m_maxRecruitDistance;
	float m_repulsedDistance;
	unsigned char m_enableRepulsors;
	unsigned char m_forceSkirmishAI;
	unsigned char m_rotateSkirmishBases;
	unsigned char m_attackUsesLineOfSight;
	unsigned char m_attackIgnoreInsignificantBuildings;
	unsigned char m_pad69[3];
	float m_minDistanceForGroup;
	unsigned char m_pad70[4];
	float m_minClumpDensity;
	int m_infantryPathfindDiameter;
	int m_vehiclePathfindDiameter;
	int m_rebuildDelaySeconds;
	float m_supplyCenterSafeRadius;
	float m_aiDozerBoredRadiusModifier;
	unsigned char m_aiCrushesInfantry;
	unsigned char m_pad8d[0xec - 0x8d];
	AISideInfo *m_sideInfo;
};

class AI
{
public:
	static void parseSideInfo(INI *, void *instance, void *store, const void *userData);
	static void parseSkillSet(INI *, void *instance, void *store, const void *userData);
};

void AI::parseSideInfo(INI *ini, void *instance, void *store, const void *userData)
{
	const char *c = ini->getNextToken();
	AsciiString side(c);

	static const FieldParse myFieldParse[] =
	{
		{ "ResourceGatherersEasy", INI::parseInt, 0, 8 },
		{ "ResourceGatherersNormal", INI::parseInt, 0, 12 },
		{ "ResourceGatherersHard", INI::parseInt, 0, 16 },
		{ "BaseDefenseStructure1", INI::parseAsciiString, 0, 0x1b8 },
		{ "SkillSet1", AI::parseSkillSet, 0, 0x14 },
		{ "SkillSet2", AI::parseSkillSet, 0, 0x68 },
		{ "SkillSet3", AI::parseSkillSet, 0, 0xbc },
		{ "SkillSet4", AI::parseSkillSet, 0, 0x110 },
		{ "SkillSet5", AI::parseSkillSet, 0, 0x164 },
		{ 0, 0, 0, 0 }
	};

	AISideInfo *resourceInfo = ((TAiData *)instance)->m_sideInfo;
	while (resourceInfo)
	{
		if (side.compare(resourceInfo->m_side) == 0)
			break;
		resourceInfo = resourceInfo->m_next;
	}
	if (resourceInfo == 0)
	{
		resourceInfo = new AISideInfo;
		((TAiData *)instance)->addSideInfo(resourceInfo);
	}
	resourceInfo->m_side = side;
	ini->initFromINI(resourceInfo, myFieldParse);
}
