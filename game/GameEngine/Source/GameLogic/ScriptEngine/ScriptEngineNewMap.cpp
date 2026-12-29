// Retail places ScriptEngine::newMap at RVA 0x00342E40 and gives it 1,059 bytes.
// Vtable VA 0x010E7A30 routes slot 9 through ILT 0x00049BF2 to this body.
// The released Zero Hour twin and header name slot 9 as newMap.
// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /Igame/Libraries/Source/WWVegas/WWLib /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include
// stlport

#include <list>
#include <utility>
#include <vector>

#include "../../../Include/Common/ScalarTypes.h"


// The released NameKeyGenerator.h and matched KEYNAME at 0x00098B70
// prove this is the 32-bit enum rather than an int typedef. The enum is
// only forwarded here to avoid importing the unreconstructed subsystem graph.
enum NameKeyType;

#include "../../../Include/Common/Enums/ScienceType.h"




#include "ascii_string.h"
#include "Common/LatchRestore.h"
extern "C" void __identifier("?clear@?$_List_base@UGen_t_0033d0b0_p8cd@@V?$allocator@UGen_t_0033d0b0_p8cd@@@_STL@@@_STL@@QAEXXZ")() throw(...);

extern AsciiString KEYNAME(NameKeyType key);

class Player
{
public:
	NameKeyType getNameKey() const { return m_playerNameKey; }
	char m_beforeNameKey[0x20];
	NameKeyType m_playerNameKey;
};

class PlayerList
{
public:
	Player *getNthPlayer(Int index);
};

extern PlayerList *ThePlayerList;

class Rva0033E490Owner
{
public:
	void update(void *first, void *second);
};

extern void j_00023736(void);

static __forceinline void callRva0033E490(
	Rva0033E490Owner *owner, void *first, void *second)
{
	typedef void (Rva0033E490Owner::*Call)(void *, void *);
	union
	{
		void (*raw)(void);
		Call typed;
	} call;
	call.raw = j_00023736;
	(owner->*call.typed)(first, second);
}

struct BfmeTreeNode
{
	void *m_color;
	BfmeTreeNode *m_parent;
	BfmeTreeNode *m_left;
	BfmeTreeNode *m_right;
};

struct BfmeTree
{
	BfmeTreeNode *m_header;
	Int m_count;
	void *m_compare;
};

extern "C" void __identifier("?_M_erase@?$_Rb_tree@HU?$pair@$$CBHUGen_t_0033d150_p12cd@@@_STL@@U?$_Select1st@U?$pair@$$CBHUGen_t_0033d150_p12cd@@@_STL@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHUGen_t_0033d150_p12cd@@@_STL@@@2@@_STL@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBHUGen_t_0033d150_p12cd@@@_STL@@@2@@Z")() throw(...);
extern "C" void __identifier("?_M_erase@?$_Rb_tree@HU?$pair@$$CBHUGen_t_0033d1a0_p8cd@@@_STL@@U?$_Select1st@U?$pair@$$CBHUGen_t_0033d1a0_p8cd@@@_STL@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHUGen_t_0033d1a0_p8cd@@@_STL@@@2@@_STL@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBHUGen_t_0033d1a0_p8cd@@@_STL@@@2@@Z")() throw(...);
extern "C" void __identifier("?_M_erase@?$_Rb_tree@U?$pair@VAsciiString@@V1@@_STL@@U?$pair@$$CBU?$pair@VAsciiString@@V1@@_STL@@W4ObjectID@@@2@U?$_Select1st@U?$pair@$$CBU?$pair@VAsciiString@@V1@@_STL@@W4ObjectID@@@_STL@@@2@U?$less@U?$pair@VAsciiString@@V1@@_STL@@@2@V?$allocator@U?$pair@$$CBU?$pair@VAsciiString@@V1@@_STL@@W4ObjectID@@@_STL@@@2@@_STL@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBU?$pair@VAsciiString@@V1@@_STL@@W4ObjectID@@@_STL@@@2@@Z")() throw(...);
extern "C" void __identifier("?_M_erase@?$_Rb_tree@HU?$pair@$$CBHUGen_t_0033d240_p8cd@@@_STL@@U?$_Select1st@U?$pair@$$CBHUGen_t_0033d240_p8cd@@@_STL@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHUGen_t_0033d240_p8cd@@@_STL@@@2@@_STL@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBHUGen_t_0033d240_p8cd@@@_STL@@@2@@Z")() throw(...);

typedef void (BfmeTree::*BfmeTreeErase)(BfmeTreeNode *);

static __forceinline void clearTree(BfmeTree *tree, void (*raw)(void))
{
	if (tree->m_count != 0)
	{
		union
		{
			void (*raw)(void);
			BfmeTreeErase typed;
		} erase;
		erase.raw = raw;
		(tree->*erase.typed)(tree->m_header->m_parent);
		tree->m_header->m_left = tree->m_header;
		tree->m_header->m_parent = 0;
		tree->m_header->m_right = tree->m_header;
		tree->m_count = 0;
	}
}

struct BfmeListHeader
{
	BfmeListHeader *m_next;
	BfmeListHeader *m_previous;
};

typedef _STL::pair<AsciiString, UnsignedInt> BfmePair;
typedef _STL::list<BfmePair> BfmeList;

namespace _STL
{
template <class Type, class Allocator>
class public_vector : public vector<Type, Allocator>
{
public:
	using vector<Type, Allocator>::begin;
	using vector<Type, Allocator>::end;
	using vector<Type, Allocator>::erase;
	using vector<Type, Allocator>::clear;
};
}

typedef _STL::public_vector<ScienceType, _STL::allocator<ScienceType> > ScienceVector;

class StringList
{
public:
	BfmeListHeader *m_header;
	void clear(void)
	{
		extern void j_0001900b(void);
		typedef void (StringList::*Call)(void);
		union
		{
			void (*raw)(void);
			Call typed;
		} call;
		call.raw = j_0001900b;
		(this->*call.typed)();
	}
};

class PairStringList
{
public:
	BfmeListHeader *m_header;
	void clear(void)
	{

		typedef void (PairStringList::*Call)(void);
		union
		{
			void (*raw)(void);
			Call typed;
		} call;
		call.raw = __identifier("?clear@?$_List_base@UGen_t_0033d0b0_p8cd@@V?$allocator@UGen_t_0033d0b0_p8cd@@@_STL@@@_STL@@QAEXXZ");
		(this->*call.typed)();
	}
};

struct BfmeValueRecord
{
	Int m_state;
	char m_beforeSecond[4];
	void *m_second;
	void *m_first;
	char *m_offset10;
};

struct BfmeTableValue
{
	BfmeValueRecord *begin(void) { return m_records; }
    Int Rva00342E40next(Int i) { return begin()[i].m_state; }

	char m_beforeRecords[0x38];
	BfmeValueRecord * volatile m_records;
	char m_beforeIndex[0x0c];
	Int m_index;
};

struct BfmeTableEntry
{
	char m_beforeValue[8];
	BfmeTableValue *m_value;
	char m_afterValue[12];
};

class BfmeTableERJ
{
public:
	Int getCount() const { return m_count; }
	BfmeTableEntry *at(Int index)
	{
		if (index >= 0 && index < m_count)
			return m_entries + index;
		return 0;
	}

	char m_beforeCount[0x28];
	Int m_count;
	BfmeTableEntry m_entries[1];
};

class SidesList;
extern SidesList *TheSidesList;

struct BfmeStringHold
{
	void *m_vtable;
	void *m_data;
	AsciiString *m_target;
};

struct BreezeInfo
{
	float m_direction;
	float m_directionX;
	float m_directionY;
	float m_intensity;
	float m_lean;
	float m_randomness;
	short m_breezePeriod;
	short m_breezeVersion;
};

class ScriptEngine
{
public:
	virtual void slot00(void) = 0;
	virtual void slot01(void) = 0;
	virtual void slot02(void) = 0;
	virtual void slot03(void) = 0;
	virtual void slot04(void) = 0;
	virtual void slot05(void) = 0;
	virtual void slot06(void) = 0;
	virtual void slot07(void) = 0;
	virtual void slot08(void) = 0;
	virtual void newMap(void);

private:
	char m_beforeSequentialScripts[8];
	char m_sequentialScripts[12];
	char m_beforeTrees[0x16040 - 0x1c];
	BfmeTree m_counterTree;
	BfmeTree m_flagTree;
	BfmeTree m_unitReferenceTree;
	BfmeTree m_teamReferenceTree;
	BfmeTree m_humanImpassableTree;
	char m_attackPriorityInfo[0x1000];
	Int m_numAttackInfo;
	Int m_endGameTimer;
	Int m_closeWindowTimer;
	AsciiString m_unidentifiedString;
	void *m_callingTeam;
	void *m_callingObject;
	void *m_conditionTeam;
	void *m_conditionObject;
	char m_namedObjects[12];
	Bool m_firstUpdate;
	char m_paddingFirstUpdate[3];
	void *m_currentPlayer;
	void *m_skirmishHumanPlayer;
	Int m_fade;
	Bool m_fadeActive;
	char m_paddingFadeActive[3];
	float m_minFade;
	float m_maxFade;
	float m_curFadeValue;
	Int m_curFadeFrame;
	Int m_fadeFramesIncrease;
	Int m_fadeFramesHold;
	Int m_fadeFramesDecrease;
	Int m_frameObjectCountChanged;
	Int m_unidentifiedDifficultyWord;
	BfmeTree m_objectCounts[32];
	StringList m_completedVideo;
	PairStringList m_testingSpeech;
	PairStringList m_testingAudio;
	StringList m_uiInteractions;
	StringList m_unidentifiedList;
	BfmeList m_triggeredSpecialPowers[32];
	BfmeList m_midwaySpecialPowers[32];
	BfmeList m_finishedSpecialPowers[32];
	BfmeList m_completedUpgrades[32];
	ScienceVector m_acquiredSciences[32];
	BfmeList m_toppleDirections;
	char m_namedReveals[12];
	BreezeInfo m_breezeInfo;
	Int m_gameDifficulty;
	Bool m_freezeByScript;
	char m_beforeAllObjectTypes[3];
	char m_allObjectTypeLists[12];
	Bool m_objectsShouldReceiveDifficultyBonus;
	Bool m_chooseVictimAlwaysUsesNormal;
	Bool m_shownMPLocalDefeatWindow;
	char m_paddingDebugFrame;
	Bool m_useLogicDebugFrame;
	char m_paddingProfiling;
	double m_numFrames;
	double m_totalUpdateTime;
	double m_maxUpdateTime;
	double m_curUpdateTime;
};

void ScriptEngine::newMap(void)
{
	clearTree(&m_counterTree, __identifier("?_M_erase@?$_Rb_tree@HU?$pair@$$CBHUGen_t_0033d150_p12cd@@@_STL@@U?$_Select1st@U?$pair@$$CBHUGen_t_0033d150_p12cd@@@_STL@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHUGen_t_0033d150_p12cd@@@_STL@@@2@@_STL@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBHUGen_t_0033d150_p12cd@@@_STL@@@2@@Z"));
	clearTree(&m_flagTree, __identifier("?_M_erase@?$_Rb_tree@HU?$pair@$$CBHUGen_t_0033d1a0_p8cd@@@_STL@@U?$_Select1st@U?$pair@$$CBHUGen_t_0033d1a0_p8cd@@@_STL@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHUGen_t_0033d1a0_p8cd@@@_STL@@@2@@_STL@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBHUGen_t_0033d1a0_p8cd@@@_STL@@@2@@Z"));
	clearTree(&m_unitReferenceTree, __identifier("?_M_erase@?$_Rb_tree@U?$pair@VAsciiString@@V1@@_STL@@U?$pair@$$CBU?$pair@VAsciiString@@V1@@_STL@@W4ObjectID@@@2@U?$_Select1st@U?$pair@$$CBU?$pair@VAsciiString@@V1@@_STL@@W4ObjectID@@@_STL@@@2@U?$less@U?$pair@VAsciiString@@V1@@_STL@@@2@V?$allocator@U?$pair@$$CBU?$pair@VAsciiString@@V1@@_STL@@W4ObjectID@@@_STL@@@2@@_STL@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBU?$pair@VAsciiString@@V1@@_STL@@W4ObjectID@@@_STL@@@2@@Z"));
	clearTree(&m_teamReferenceTree, __identifier("?_M_erase@?$_Rb_tree@HU?$pair@$$CBHUGen_t_0033d240_p8cd@@@_STL@@U?$_Select1st@U?$pair@$$CBHUGen_t_0033d240_p8cd@@@_STL@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHUGen_t_0033d240_p8cd@@@_STL@@@2@@_STL@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBHUGen_t_0033d240_p8cd@@@_STL@@@2@@Z"));

	m_numFrames = 0;
	m_endGameTimer = -1;
	m_totalUpdateTime = 0;
	m_closeWindowTimer = -1;
	m_maxUpdateTime = 0;

	m_completedVideo.clear();
	m_uiInteractions.clear();
	m_testingSpeech.clear();
	m_testingAudio.clear();
	m_unidentifiedList.clear();

	ScienceVector *acquired = m_acquiredSciences;
	BfmeList *special = m_midwaySpecialPowers;
	Int count = 32;
	do
	{
		special[-32].clear();
		special[0].clear();
		special[32].clear();
		acquired->clear();
		special[64].clear();
		++special;
		++acquired;
		--count;
	} while (count != 0);

	for (Int i = 0; i < ((BfmeTableERJ *)TheSidesList)->getCount(); ++i)
	{
		Player *player = ThePlayerList->getNthPlayer(i);
		m_currentPlayer = player;
        LatchRestore<AsciiString> restore(m_unidentifiedString, KEYNAME(player->getNameKey()));
        BfmeTableEntry *entry = ((BfmeTableERJ *)TheSidesList)->at(i);
        BfmeTableValue *value = entry->m_value;
        if (value != 0)
        {
            for (Int index = value->m_index; index != -1; )
            {
                callRva0033E490((Rva0033E490Owner *)this,
                    value->begin()[index].m_offset10 + 4,
                    &value->begin()[index].m_second);
                index = value->Rva00342E40next(index);
            }
        }

	}

	m_curFadeFrame = 0;
	m_maxFade = 0;
	m_fadeFramesIncrease = 0;
	m_fadeFramesHold = 0;
	m_fadeFramesDecrease = 0;
	m_curFadeValue = 0;
	m_firstUpdate = true;
	m_fade = 4;
	m_minFade = 1.0f;
}
