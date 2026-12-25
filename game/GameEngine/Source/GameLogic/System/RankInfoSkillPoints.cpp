// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/AsciiString.h
class AsciiString
{
public:
	int bfmeCompare1294(const char *text) const;
};

class BfmeGameLogic1294
{
public:
	bool bfmeUsePrimaryRank1294();
};

class GameLogic;

extern GameLogic *TheGameLogic;					// retail 0x012F0898

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/RankInfo.h
class RankInfo
{
public:
	int getSkillPointsNeeded(const AsciiString &side) const;

private:
	char m_padding00[0x10];
	int m_default10;
	int m_primary14;
	int m_sideA18;
	int m_sideB1c;
	int m_sideC20;
	int m_sideD24;
};

int RankInfo::getSkillPointsNeeded(const AsciiString &side) const
{
	BfmeGameLogic1294 *logic = (BfmeGameLogic1294 *)TheGameLogic;

	if (logic != 0 && logic->bfmeUsePrimaryRank1294()) {
		if (m_primary14 != -1)
			return m_primary14;
	} else {
		if (side.bfmeCompare1294("Gondor") == 0 && m_sideA18 != -1)
			return m_sideA18;
		if (side.bfmeCompare1294("Rohan") == 0 && m_sideB1c != -1)
			return m_sideB1c;
		if (side.bfmeCompare1294("Mordor") == 0 && m_sideC20 != -1)
			return m_sideC20;
		if (side.bfmeCompare1294("Isengard") == 0 && m_sideD24 != -1)
			return m_sideD24;
	}
	return m_default10;
}

// Link-Census: the callees below have a byte-matched retail body under another name.
#pragma comment(linker, "/alternatename:?bfmeCompare1294@AsciiString@@QBEHPBD@Z=?compare@?$StringBase@D@@QBEHPBD@Z")
#pragma comment(linker, "/alternatename:?bfmeUsePrimaryRank1294@BfmeGameLogic1294@@QAE_NXZ=?_bfme_isInLivingWorldCampaign@GameLogic@@QAE_NXZ")
