// cl: /DNDEBUG /DWIN32 /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWLib /Igame/GameEngine/Source/Common/System
// stlport
// Player's xfer, retail 0x000DC270 (3401 bytes): slot 3 (BFME's Snapshot xfer
// slot) of the vftable at 0x010840CC. Zero Hour Player::xfer
// (GeneralsMD Player.cpp) and the BFME 2 version give the order of the blocks:
// upgrades, team prototypes, build list, AI, resource gathering, tunnels,
// sciences, relations, score, attribute changes, timers, hotkey squads, battle
// plans. The retail link table rules out ?xfer@Player@@ with this signature, so
// the class keeps an address-derived name here.
#define protected public
#include <list>
#include <vector>
#undef protected
#include <string.h>
#include "../../../../Libraries/Source/string/StringBase.h"
#include "../../../../Libraries/Source/xfer/xfer.h"
#include "../../../Include/Common/ScalarTypes.h"
#include "../../../Include/Common/ObjectID.h"
#include "../../../Include/Common/Enums/ScienceType.h"

#include "ascii_string.h"
#include "unicode_string.h"
#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?loadPostProcess@Squad@@MAEXXZ")() throw(...);
extern "C" void __identifier("?name@Rva000D1970Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?xfer@Squad@@MAEXPAVXfer@@@Z")() throw(...);

class XferException
{
public:
	XferException(int tag, const char *format, ...);
	XferException(const XferException &that);
	~XferException(void);
	char *text;
	int tag;
};
// The ThrowInfo at 0x011DFE5C is recorded under this name, so the throw goes
// through it instead of a new __TI1?AVXferException@@.
extern int g_guardTargetTypeThrowInfo;
extern void __declspec(noreturn) __stdcall _CxxThrowException(void *, void *);
struct XferErrorStorage
{
	char *text;
	int tag;
};
__forceinline void throwXferError()
{
	XferErrorStorage error;
	((XferException *)&error)->XferException::XferException(5, 0);
	_CxxThrowException(&error, &g_guardTargetTypeThrowInfo);
}
struct XferVersion : public Xfer::Version
{
	XferVersion(unsigned char version, unsigned char currentVersion)
	{
		data[0] = version;
		data[1] = currentVersion;
	}
};
class Snapshot
{
public:
	virtual void s0();
};
enum UpgradeStatusType
{
	UPGRADE_STATUS_INVALID
};
class UpgradeTemplate
{
public:
	char m_00[8];
	AsciiString m_name;
};
class Upgrade : public Snapshot
{
public:
	UpgradeTemplate *m_template;
	int m_status;
	Upgrade *m_next;
};
class UpgradeCenter
{
public:
	const UpgradeTemplate *findUpgrade(const AsciiString &name) const;
};
extern UpgradeCenter *TheUpgradeCenter;
class TeamPrototype
{
public:
	char m_00[0xc];
	UnsignedInt m_id;
	UnsignedInt getID() const { return m_id; }
};
class Team
{
public:
	char m_00[8];
	UnsignedInt m_id;
	UnsignedInt getID() const { return m_id; }
};
class TeamFactory
{
public:
	TeamPrototype *findTeamPrototypeByID(UnsignedInt id);
	Team *findTeamByID(UnsignedInt id);
};
extern TeamFactory *TheTeamFactory;
class BuildListInfo
{
public:
	BuildListInfo();
	virtual ~BuildListInfo();
	BuildListInfo *getNext() { return m_next; }
	void setNextBuildList(BuildListInfo *next) { m_next = next; }
	char m_04[0x2c - 4];
	BuildListInfo *m_next;
	char m_30[0x8c - 0x30];
};
class Squad
{
public:
	Squad() : m_04(0), m_08(0), m_0c(0), m_10(0), m_14(0), m_18(0) {}
protected:
	virtual ~Squad();
public:
	UnsignedInt m_04, m_08, m_0c, m_10, m_14, m_18;
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, Squad, "?loadPostProcess@Squad@@MAEXXZ" )
	BFME_TABLE_SLOT( tableSlot02, Squad, "?name@Rva000D1970Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( tableSlot03, Squad, "?xfer@Squad@@MAEXPAVXfer@@@Z" )
};
class Rva000D6CF0BitFlags
{
public:
	Rva000D6CF0BitFlags() { memset(m_bits, 0, sizeof(m_bits)); }
	void xfer(Xfer *xfer);
	UnsignedInt m_bits[6];
};
class BattlePlanBonuses
{
public:
	Real m_armorScalar;
	Int m_bombardment, m_searchAndDestroy, m_holdTheLine;
	Real m_sightRangeScalar;
	Rva000D6CF0BitFlags m_validKindOf, m_invalidKindOf;
};
// The attribute handle and its owner; their transfers are 0x003A01E0 and 0x000D7390.
class BfmeOwnerCGF
{
public:
	BfmeOwnerCGF(UnsignedInt handle);
	void bfmeOneCGF(void *xfer);
	UnsignedInt m_handle;
};
// The matched constructor files this object under another class name.
class Rva0039CED0SingleStore
{
public:
	Rva0039CED0SingleStore(void *handle);
	void *m_handle;
};
class BfmeThingCGF
{
public:
	BfmeThingCGF(BfmeOwnerCGF *owner) : m_owner(owner) {}
	void bfmeTwoCGF(void *xfer);
	BfmeOwnerCGF *m_owner;
	_STL::vector<Real> m_values;
	ObjectID m_id;
};
struct Timer
{
	Timer()
	{
		m_readyFrame = 0xffffffff;
		m_templateID = 0;
	}
	UnsignedInt m_templateID;
	UnsignedInt m_readyFrame;
};
Xfer *Rva000D7010XferScienceVector(Xfer *xfer, _STL::vector<ScienceType> *sciences);
void xferBlob_0010CC40(Xfer *xfer, void *upgradeMask);
Xfer &operator==(Xfer &xfer, ObjectID &id);
Xfer *xferListUnsignedShort(Xfer *xfer, _STL::list<unsigned short> *values);
class Tracker
{
public:
	virtual void xfer(Xfer *xfer);
	char m_04[0x10];
};
class Player
{
public:
	Upgrade *addUpgrade(const UpgradeTemplate *upgradeTemplate, UpgradeStatusType status);
};
extern "C" void __identifier("?rva000da250@@YGXPAVXfer@@PAV?$hash_map@VAsciiString@@W4Rva000D6C60Mapped@@U?$hash@VAsciiString@@@rts@@U?$equal_to@VAsciiString@@@_STL@@V?$allocator@U?$pair@$$CBVAsciiString@@W4Rva000D6C60Mapped@@@_STL@@@6@@_STL@@@Z")() throw(...);
extern "C" void __identifier("?rva000da060@@YGXPAVXfer@@PAV?$hash_map@VAsciiString@@MU?$hash@VAsciiString@@@rts@@U?$equal_to@VAsciiString@@@_STL@@V?$allocator@U?$pair@$$CBVAsciiString@@M@_STL@@@5@@_STL@@@Z")() throw(...);
class Rva000DC270Player
{
public:
	virtual ~Rva000DC270Player();
	virtual void s1();
	virtual void s2();
	virtual void xfer(Xfer *xfer);
	__forceinline void xferFloatMap_000DA060( Xfer *xfer, void *map )
	{
		union { void (*symbol)(); void (Rva000DC270Player::*member)( Xfer *, void * ); } call;
		call.symbol = &__identifier("?rva000da060@@YGXPAVXfer@@PAV?$hash_map@VAsciiString@@MU?$hash@VAsciiString@@@rts@@U?$equal_to@VAsciiString@@@_STL@@V?$allocator@U?$pair@$$CBVAsciiString@@M@_STL@@@5@@_STL@@@Z");
		(this->*call.member)( xfer, map );
	}
	__forceinline void xferMappedMap_000DA250( Xfer *xfer, void *map )
	{
		union { void (*symbol)(); void (Rva000DC270Player::*member)( Xfer *, void * ); } call;
		call.symbol = &__identifier("?rva000da250@@YGXPAVXfer@@PAV?$hash_map@VAsciiString@@W4Rva000D6C60Mapped@@U?$hash@VAsciiString@@@rts@@U?$equal_to@VAsciiString@@@_STL@@V?$allocator@U?$pair@$$CBVAsciiString@@W4Rva000D6C60Mapped@@@_STL@@@6@@_STL@@@Z");
		(this->*call.member)( xfer, map );
	}
	char m_04[0x30 - 4];
	Snapshot m_30;
	char m_34[0x48 - 0x34];
	Snapshot m_money;
	char m_4c[8];
	Upgrade *m_upgradeList; // +0x054
	Int m_58;
	Int m_5c;
	Bool m_60;
	Int m_64, m_68, m_6c;
	BattlePlanBonuses *m_battlePlanBonuses; // +0x070
	char m_74[0x18];
	char m_8c[0x18];
	Snapshot m_energy;
	char m_a8[0x1c0 - 0xa8];
	BuildListInfo *m_pBuildList; // +0x1c0
	char m_1c4[0x1d8 - 0x1c4];
	char m_1d8[0x14];
	char m_1ec[0x14];
	char m_200[0x20];
	Snapshot *m_ai; // +0x220
	UnsignedInt m_224;
	Snapshot *m_resourceGatheringManager;         // +0x228
	Snapshot *m_tunnelSystem;                     // +0x22c
	Team *m_defaultTeam;                          // +0x230
	_STL::vector<ScienceType> m_sciences;         // +0x234
	_STL::vector<ScienceType> m_sciencesDisabled; // +0x240
	_STL::vector<ScienceType> m_sciencesHidden;   // +0x24c
	Int m_rankLevel;                              // +0x258
	Real m_skillPointsModifier;                   // +0x25c
	Real m_260;
	Int m_sciencePurchasePoints, m_levelUp, m_levelDown;
	UnicodeString m_generalName; // +0x270
	Snapshot m_274;
	char m_278[0x10];
	_STL::list<TeamPrototype *> m_playerTeamPrototypes; // +0x288
	Snapshot *m_playerRelations;                        // +0x28c
	Snapshot *m_teamRelations;                          // +0x290
	Bool m_canBuildUnits, m_canBuildBase, m_observer, m_297;
	Real m_298;
	Bool m_29c, m_29d, m_29e;
	Bool m_attackedBy[32]; // +0x29f
	UnsignedInt m_2c0;
	Int m_2c4[32];
	unsigned short m_344;
	char m_346[2];
	Snapshot m_scoreKeeper;
	char m_34c[0x63c - 0x34c];
	Int m_63c;
	_STL::list<BfmeThingCGF *> m_attributeChanges; // +0x640
	Real m_644;
	Int m_648;
	_STL::list<unsigned short> m_64c;
	_STL::list<Timer> m_timers; // +0x650
	Squad *m_squads[10];        // +0x654
	Squad *m_currentSelection;  // +0x67c
	Bool m_680, m_681;
	Tracker m_684;
	char m_698[8];
	Int m_skillPoints; // +0x6a0
};

// _STL::list::push_back stays out of line in a function this big, so the node
// link is written here.
template <class T> __forceinline _STL::_List_node<T> *makeNode(const T &x)
{
	_STL::_List_node<T> *node =
	    (_STL::_List_node<T> *)_STL::__node_alloc<true, 0>::allocate(sizeof(_STL::_List_node<T>));
	_STL::_Construct(&node->_M_data, x);
	return node;
}
template <class T> __forceinline void insertAt(typename _STL::list<T>::iterator position, const T &x)
{
	_STL::_List_node_base *node = makeNode(x), *next = position._M_node, *previous = next->_M_prev;
	node->_M_next = next;
	node->_M_prev = previous;
	previous->_M_next = node;
	next->_M_prev = node;
}
template <class T> __forceinline void addBack(_STL::list<T> &values, const T &x)
{
	insertAt<T>(values.end(), x);
}
// Each reference below counts towards MSVC's numbering of temporaries, and that
// numbering decides the operand order of the element copy in the first
// m_sciencesDisabled.clear().
#define XFER_FIELD(value)                                                                                    \
	{                                                                                                        \
		Xfer &stream = *xfer;                                                                                \
		stream == value;                                                                                     \
	}
void Rva000DC270Player::xfer(Xfer *xfer)
{
	Bool full = !xfer->IsLightCRC();
	XferVersion version(1, 4);
	*xfer == version;
	if (xfer->IsCRC())
		*xfer == m_29e;
	if (full)
	{
		*xfer == m_30;
		*xfer == m_money;
		unsigned short upgradeCount = 0;
		Upgrade *upgrade;
		for (upgrade = m_upgradeList; upgrade; upgrade = upgrade->m_next)
			++upgradeCount;
		*xfer == upgradeCount;
		*xfer == m_297;
		if (xfer->IsLoading())
		{
			m_sciencesDisabled.clear();
			m_sciencesHidden.clear();
		}
		Rva000D7010XferScienceVector(xfer, &m_sciencesDisabled);
		Rva000D7010XferScienceVector(xfer, &m_sciencesHidden);
		AsciiString upgradeName;
		if (xfer->IsStoring())
		{
			for (upgrade = m_upgradeList; upgrade; upgrade = upgrade->m_next)
			{
				const UpgradeTemplate *t = upgrade->m_template;
				upgradeName = t->m_name;
				*xfer == upgradeName;
				*xfer == *upgrade;
			}
		}
		else
		{
			m_63c = 0;
			for (unsigned short i = 0; i < upgradeCount; ++i)
			{
				*xfer == upgradeName;
				const UpgradeTemplate *upgradeTemplate = TheUpgradeCenter->findUpgrade(upgradeName);
				if (upgradeTemplate == 0)
					throwXferError();
				upgrade = ((Player *)this)->addUpgrade(upgradeTemplate, UPGRADE_STATUS_INVALID);
				*xfer == *upgrade;
			}
		}
		*xfer == m_58;
		*xfer == m_680;
		*xfer == m_5c;
		*xfer == m_60;
		xferBlob_0010CC40(xfer, m_74);
		xferBlob_0010CC40(xfer, m_8c);
		*xfer == m_energy;
		unsigned short prototypeCount = (unsigned short)m_playerTeamPrototypes.size();
		*xfer == prototypeCount;
		UnsignedInt prototypeID;
		if (xfer->IsStoring())
		{
			for (_STL::list<TeamPrototype *>::iterator it = m_playerTeamPrototypes.begin();
			     it != m_playerTeamPrototypes.end(); ++it)
			{
				TeamPrototype *prototype = *it;
				prototypeID = prototype->getID();
				*xfer == prototypeID;
			}
		}
		else
		{
			m_playerTeamPrototypes.clear();
			for (unsigned short i = 0; i < prototypeCount; ++i)
			{
				*xfer == prototypeID;
				TeamPrototype *prototype = TheTeamFactory->findTeamPrototypeByID(prototypeID);
				if (prototype == 0)
					throwXferError();
				addBack(m_playerTeamPrototypes, prototype);
			}
		}
		unsigned short buildListInfoCount = 0;
		BuildListInfo *buildListInfo;
		for (buildListInfo = m_pBuildList; buildListInfo; buildListInfo = buildListInfo->getNext())
			++buildListInfoCount;
		*xfer == buildListInfoCount;
		if (xfer->IsStoring())
		{
			for (buildListInfo = m_pBuildList; buildListInfo; buildListInfo = buildListInfo->getNext())
				*xfer == *(Snapshot *)buildListInfo;
		}
		else
		{
			delete m_pBuildList;
			m_pBuildList = 0;
			for (unsigned short i = 0; i < buildListInfoCount; ++i)
			{
				buildListInfo = new BuildListInfo;
				buildListInfo->setNextBuildList(0);
				if (m_pBuildList == 0)
					m_pBuildList = buildListInfo;
				else
				{
					BuildListInfo *last = m_pBuildList;
					while (last->getNext() != 0)
						last = last->getNext();
					last->setNextBuildList(buildListInfo);
				}
				*xfer == *(Snapshot *)buildListInfo;
			}
		}
		Bool aiPlayerPresent = m_ai ? true : false;
		*xfer == aiPlayerPresent;
		if ((aiPlayerPresent == true && m_ai == 0) || (aiPlayerPresent == false && m_ai != 0))
			throwXferError();
		if (m_ai)
			*xfer == *m_ai;
		Bool resourceGatheringManagerPresent = m_resourceGatheringManager ? true : false;
		*xfer == resourceGatheringManagerPresent;
		if ((resourceGatheringManagerPresent == true && m_resourceGatheringManager == 0) ||
		    (resourceGatheringManagerPresent == false && m_resourceGatheringManager != 0))
			throwXferError();
		if (m_resourceGatheringManager)
			*xfer == *m_resourceGatheringManager;
		Bool tunnelTrackerPresent = m_tunnelSystem ? true : false;
		*xfer == tunnelTrackerPresent;
		if ((tunnelTrackerPresent == true && m_tunnelSystem == 0) ||
		    (tunnelTrackerPresent == false && m_tunnelSystem != 0))
			throwXferError();
		if (m_tunnelSystem)
			*xfer == *m_tunnelSystem;
		UnsignedInt teamID = m_defaultTeam ? m_defaultTeam->getID() : 0;
		*xfer == teamID;
		if (xfer->IsLoading())
			m_defaultTeam = TheTeamFactory->findTeamByID(teamID);
		if (xfer->IsLoading())
			m_sciences.clear();
		Rva000D7010XferScienceVector(xfer, &m_sciences);
		*xfer == m_rankLevel;
		if (version.data[1] >= 3)
		{
			*xfer == m_skillPointsModifier;
			*xfer == m_skillPoints;
		}
		else
		{
			Int oldSkillPoints = 0;
			*xfer == oldSkillPoints;
			m_skillPointsModifier = (Real)oldSkillPoints;
			m_skillPoints = m_rankLevel;
		}
		*xfer == m_sciencePurchasePoints;
		*xfer == m_levelUp;
		*xfer == m_levelDown;
		*xfer == m_generalName;
		*xfer == *m_playerRelations;
		*xfer == *m_teamRelations;
		*xfer == m_canBuildUnits;
		*xfer == m_681;
		*xfer == m_canBuildBase;
		*xfer == m_observer;
		*xfer == m_298;
		*xfer == m_29c;
		for (Int i = 0; i < 32; ++i)
		{
			*xfer == m_attackedBy[i];
			*xfer == m_2c4[i];
		}
		*xfer == m_344;
		*xfer == m_scoreKeeper;
		unsigned short changeCount = (unsigned short)m_attributeChanges.size();
		*xfer == changeCount;
		if (xfer->IsStoring())
		{
			for (_STL::list<BfmeThingCGF *>::iterator it = m_attributeChanges.begin();
			     it != m_attributeChanges.end(); ++it)
			{
				BfmeThingCGF *change = *it;
				change->m_owner->bfmeOneCGF(xfer);
				change->bfmeTwoCGF(xfer);
				*xfer == change->m_id;
			}
		}
		else
		{
			if (m_attributeChanges.size() != 0)
				throwXferError();
			for (UnsignedInt i = 0; i < changeCount; ++i)
			{
				BfmeOwnerCGF *owner = (BfmeOwnerCGF *)(void *)new Rva0039CED0SingleStore((void *)1);
				BfmeThingCGF *change = new BfmeThingCGF(owner);
				change->m_owner->bfmeOneCGF(xfer);
				change->bfmeTwoCGF(xfer);
				*xfer == change->m_id;
				addBack(m_attributeChanges, change);
			}
		}
		if (version.data[1] < 2)
		{
			unsigned short count = 0;
			*xfer == count;
			if (!xfer->IsStoring())
			{
				for (UnsignedInt i = 0; i < count; ++i)
				{
					Real oldValue;
					ObjectID oldID;
					*xfer == oldValue;
					*xfer == oldID;
				}
			}
		}
		else
		{
			*xfer == m_644;
			*xfer == m_648;
		}
		unsigned short timerListSize = (unsigned short)m_timers.size();
		*xfer == timerListSize;
		if (xfer->IsStoring())
		{
			for (_STL::list<Timer>::iterator it = m_timers.begin(); it != m_timers.end(); ++it)
			{
				Timer *timer = &(*it);
				*xfer == timer->m_templateID;
				*xfer == timer->m_readyFrame;
			}
		}
		else
		{
			if (m_timers.size() != 0)
				throwXferError();
			for (UnsignedInt i = 0; i < timerListSize; ++i)
			{
				Timer timer;
				*xfer == timer.m_templateID;
				*xfer == timer.m_readyFrame;
				addBack(m_timers, timer);
			}
		}
		unsigned short squadCount = 10;
		*xfer == squadCount;
		if (squadCount != 10)
			throwXferError();
		for (unsigned short i = 0; i < squadCount; ++i)
		{
			if (m_squads[i] == 0)
				throwXferError();
			*xfer == *(Snapshot *)m_squads[i];
		}
		Bool currentSelectionPresent = m_currentSelection ? true : false;
		*xfer == currentSelectionPresent;
		if (currentSelectionPresent)
		{
			if (m_currentSelection == 0 && xfer->IsLoading())
				m_currentSelection = new Squad;
			*xfer == *(Snapshot *)m_currentSelection;
		}
	}
	Bool battlePlanBonus = m_battlePlanBonuses != 0;
	*xfer == battlePlanBonus;
	if (xfer->IsLoading())
	{
		if (m_battlePlanBonuses)
		{
			delete m_battlePlanBonuses;
			m_battlePlanBonuses = 0;
		}
		if (battlePlanBonus)
			m_battlePlanBonuses = new BattlePlanBonuses;
	}
	if (m_battlePlanBonuses)
	{
		*xfer == m_battlePlanBonuses->m_armorScalar;
		*xfer == m_battlePlanBonuses->m_sightRangeScalar;
		*xfer == m_battlePlanBonuses->m_bombardment;
		*xfer == m_battlePlanBonuses->m_holdTheLine;
		*xfer == m_battlePlanBonuses->m_searchAndDestroy;
		m_battlePlanBonuses->m_validKindOf.xfer(xfer);
		m_battlePlanBonuses->m_invalidKindOf.xfer(xfer);
	}
	XFER_FIELD(m_64)
	XFER_FIELD(m_68)
	XFER_FIELD(m_6c)
	if (!xfer->IsLightCRC())
	{
		XFER_FIELD(m_29d)
		XFER_FIELD(m_274)
		XFER_FIELD(m_260)
		m_684.xfer(xfer);
		xferListUnsignedShort(xfer, &m_64c);
		XFER_FIELD(m_2c0)
		if (version.data[1] >= 4)
		{
			xferFloatMap_000DA060(xfer, m_1d8);
			xferFloatMap_000DA060(xfer, m_1ec);
			xferMappedMap_000DA250(xfer, m_200);
		}
	}
}
