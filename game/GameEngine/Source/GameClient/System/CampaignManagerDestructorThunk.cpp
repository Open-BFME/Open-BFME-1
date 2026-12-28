// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport
// readable body of ??1CampaignManager@@QAE@XZ: game/GameEngine/Source/GameClient/System/CampaignManager.cpp
// Open-BFME5: CampaignManager destructor converted from the retail SEH body.

#include <list>

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?rva005BC4C0@CampaignManager@@UAEXXZ")() throw(...);
extern "C" void __identifier("?rva005BC4D0@CampaignManager@@UAEPBDXZ")() throw(...);
extern "C" void __identifier("?xfer@CampaignManager@@UAEXPAVXfer@@@Z")() throw(...);

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/CampaignManager.h
class Campaign
{
public:
	virtual ~Campaign();
	void deleteInstance() { delete this; }
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Snapshot.h
class Snapshot
{
public:
	~Snapshot() { }

protected:
	virtual void crc() = 0;
public:
	BFME_TABLE_BASE
	virtual void tableSlot01() = 0;
	virtual void tableSlot02() = 0;
	virtual void tableSlot03() = 0;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/CampaignManager.h
class CampaignManager : public Snapshot
{
public:
	~CampaignManager();

private:
	std::list<Campaign *> m_campaignList;
	Campaign *m_currentCampaign;
	Campaign *m_currentMission;

protected:
	virtual void crc() { }
public:
	BFME_TABLE_SLOT( tableSlot01, Snapshot, "?rva005BC4C0@CampaignManager@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot02, Snapshot, "?rva005BC4D0@CampaignManager@@UAEPBDXZ" )
	BFME_TABLE_SLOT( tableSlot03, Snapshot, "?xfer@CampaignManager@@UAEXPAVXfer@@@Z" )
};

// ??1CampaignManager@@QAE@XZ
CampaignManager::~CampaignManager()
{
	m_currentCampaign = NULL;
	m_currentMission = NULL;

	std::list<Campaign *>::iterator it = m_campaignList.begin();
	while (it != m_campaignList.end())
	{
		Campaign *campaign = *it;
		it = m_campaignList.erase(it);
		if (campaign)
			campaign->deleteInstance();
	}
}
