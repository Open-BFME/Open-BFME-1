// ?reset@ScriptEngine@@UAEXXZ
// cl: /O2 /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWLib
// stlport
//
// ScriptEngine::reset, retail 0x00348430, 1924 bytes.
//
// The BFME ScriptEngine layout is not the Zero Hour header layout.  The
// offsets below are witnessed by the reset body and by the neighbouring
// ScriptEngine bodies; the names stay local where the binary does not prove a
// semantic replacement.

#include <algorithm>
#include <list>
#include <map>
#include <vector>

typedef int Int;
typedef unsigned int UnsignedInt;
typedef unsigned short UnsignedShort;
typedef bool Bool;
typedef float Real;

extern "C" float __cdecl sinf(float);
extern "C" float __cdecl cosf(float);

#include "ascii_string.h"
#include "unicode_string.h"

struct NamedReveal
{
	AsciiString m_name;
	AsciiString m_waypoint;
	Int m_word;
	AsciiString m_player;

	__forceinline ~NamedReveal() {}
};

// The four maps from +0x16040 to +0x16064 are cleared
// through the ledger's names for their tree erase.
struct Gen_t_0033d150_p12cd { void *m_payload[3]; };
struct Gen_t_0033d1a0_p8cd { void *m_payload[2]; };
struct Gen_t_0033d240_p8cd { void *m_payload[2]; };
// Object type name to count.
struct Gen_t_0033d290_k4 { AsciiString m_name; };
struct Gen_t_0033d290_p4pod { Int m_count; };
typedef std::map<int, Gen_t_0033d150_p12cd> CounterMap;
typedef std::map<int, Gen_t_0033d1a0_p8cd> FlagMap;
// A pair of names to the unit it refers to.
enum ObjectID;
typedef std::pair<AsciiString, AsciiString> UnitReferenceKey;
typedef std::map<UnitReferenceKey, ObjectID> UnitReferenceMap;
typedef std::map<int, Gen_t_0033d240_p8cd> TeamReferenceMap;
typedef std::map<Gen_t_0033d290_k4, Gen_t_0033d290_p4pod> ObjectTypeCount;

bool operator<(const AsciiString &, const AsciiString &);

namespace _STL {
#define DECLARE_TREE_ERASE(KEY, VALUE) \
	template <> void _Rb_tree<KEY, pair<const KEY, VALUE>, _Select1st<pair<const KEY, VALUE> >, less<KEY>, \
		allocator<pair<const KEY, VALUE> > >::_M_erase(_Rb_tree_node<pair<const KEY, VALUE> > *);
DECLARE_TREE_ERASE(int, Gen_t_0033d150_p12cd)
DECLARE_TREE_ERASE(int, Gen_t_0033d1a0_p8cd)
DECLARE_TREE_ERASE(UnitReferenceKey, ObjectID)
DECLARE_TREE_ERASE(int, Gen_t_0033d240_p8cd)
}

// The tree at +0x16070 is erased by the matched body at 0x00077340, whose row
// is Rva00077340Owner::erase. Its key and value types are unproven, so this is
// STLport's tree layout with that row as the erase.
struct Rva00077340Node;
class Rva00077340Owner
{
public:
	void erase(Rva00077340Node *node);
};

struct HumanImpassableHeader
{
	Int m_color;
	Rva00077340Node *m_root;
	HumanImpassableHeader *m_leftmost;
	HumanImpassableHeader *m_rightmost;
};

class HumanImpassableMap : public Rva00077340Owner
{
public:
	void clear(void)
	{
		if (m_nodeCount != 0) {
			erase(m_header->m_root);
			m_header->m_leftmost = m_header;
			m_header->m_root = 0;
			m_header->m_rightmost = m_header;
			m_nodeCount = 0;
		}
	}

private:
	HumanImpassableHeader *m_header;
	UnsignedInt m_nodeCount;
	Int m_keyCompare;
};

// A cleanup object that holds nothing. Retail inlines NamedReveal's destructor
// into reset; the compiler only does that in a function that has a cleanup
// object of its own.
struct ScopedStringRelease
{
	AsciiString *m_releasedName;

	__forceinline ScopedStringRelease(AsciiString *name) : m_releasedName(name) {}
	__forceinline ~ScopedStringRelease()
	{
		if (m_releasedName)
			m_releasedName->~AsciiString();
	}
};

// The 0x10-byte attack priority record at +0x1607C.
class BfmeOwnedStringState
{
public:
	void resetOwnedObject();

private:
	void *m_infoTable;
	AsciiString m_name;
	Int m_defaultPriority;
	void *m_priorityMap;
};

// SequentialScript's first virtual slot is its scalar-deleting destructor;
// the next link is witnessed at +0x28 by the reset loop.
class SequentialScript
{
public:
	virtual void deleteInstance(Int destroy) = 0;

	char m_beforeNext[0x24];
	SequentialScript *m_nextScriptInSequence;
};

class ObjectTypes
{
public:
	virtual ~ObjectTypes();

	void deleteInstance(void)
	{
		delete this;
	}
};

// The reset dispatches use the fourth vtable slot after the two subsystem
// base slots, i.e. vtable +0x10.  Only that ABI is needed here.
class ScriptActionsInterface
{
public:
	virtual void slot00(void) = 0;
	virtual void slot04(void) = 0;
	virtual void slot08(void) = 0;
	virtual void slot0c(void) = 0;
	virtual void reset(void) = 0;
};

class ScriptConditionsInterface
{
public:
	virtual void slot00(void) = 0;
	virtual void slot04(void) = 0;
	virtual void slot08(void) = 0;
	virtual void slot0c(void) = 0;
	virtual void reset(void) = 0;
};

class GameEngine
{
public:
	virtual void slot00(void) = 0;
	virtual void slot04(void) = 0;
	virtual void slot08(void) = 0;
	virtual void slot0c(void) = 0;
	virtual void slot10(void) = 0;
	virtual void slot14(void) = 0;
	virtual void slot18(void) = 0;
	virtual void slot1c(void) = 0;
	virtual void slot20(void) = 0;
	virtual void slot24(void) = 0;
	virtual void slot28(void) = 0;
	virtual void setFramesPerSecondLimit(Int fps) = 0;
};

class GlobalData
{
public:
	char m_beforeFps[0x24];
	Int m_framesPerSecondLimit;
};

class BfmeInGameUI_setInputEnabled
{
public:
	void setInputEnabled(Bool enabled);
};

class BfmeMouse_setVisibility
{
public:
	void setVisibility(Bool visible);
};

// Direct singleton addresses are used here because the evidence names the
// storage addresses, while their TU-local pointee types differ across the
// already-landed BFME shims.
extern GameEngine *TheGameEngine;
extern GlobalData *TheWritableGlobalData;
class InGameUI;
class Mouse;
extern InGameUI *TheInGameUI;
extern Mouse *TheMouse;
extern ScriptActionsInterface *TheScriptActions;
extern ScriptConditionsInterface *TheScriptConditions;

struct NamedObject
{
	AsciiString m_name;
	void *m_object;
};

struct AsciiStringObjectIDPair
{
	AsciiString m_name;
	UnsignedInt m_objectID;
};
typedef std::list<AsciiString> ListAsciiString;
typedef std::list<AsciiStringObjectIDPair> ListAsciiStringObjectID;

struct AsciiStringCoord3DPair
{
	AsciiString m_name;
	Real m_x;
	Real m_y;
	Real m_z;
};

typedef std::list<AsciiStringCoord3DPair> ListAsciiStringCoord3D;

struct BreezeInfo
{
	Real m_direction;
	Real m_directionX;
	Real m_directionY;
	Real m_intensity;
	Real m_lean;
	Real m_randomness;
	UnsignedShort m_breezePeriod;
	UnsignedShort m_breezeVersion;
};

enum RvaScriptScience { RvaScriptScienceZero = 0 };

class ScriptEngine
{
public:
	virtual void slot00(void) = 0;
	virtual void slot04(void) = 0;
	virtual void slot08(void) = 0;
	virtual void slot0c(void) = 0;
	virtual void reset(void);

private:
	char m_beforeSequentialScripts[8];
	std::vector<SequentialScript *> m_sequentialScripts;
	char m_beforeTrees[0x16040 - 0x18];
	CounterMap m_counterTree;
	FlagMap m_flagTree;
	UnitReferenceMap m_unitReferenceTree;
	TeamReferenceMap m_teamReferenceTree;
	HumanImpassableMap m_humanImpassableTree;
	BfmeOwnedStringState m_attackPriorityInfo[256];
	Int m_numAttackInfo;
	Int m_endGameTimer;
	Int m_closeWindowTimer;
	AsciiString m_unidentifiedString;
	void *m_callingTeam;
	void *m_callingObject;
	void *m_conditionTeam;
	void *m_conditionObject;
	std::vector<NamedObject> m_namedObjects;
	Bool m_firstUpdate;
	void *m_currentPlayer;
	void *m_skirmishHumanPlayer;
	Int m_fade;
	Bool m_fadeActive;
	Real m_minFade;
	Real m_maxFade;
	Real m_curFadeValue;
	Int m_curFadeFrame;
	Int m_fadeFramesIncrease;
	Int m_fadeFramesHold;
	Int m_fadeFramesDecrease;
	Int m_frameObjectCountChanged;
	Int m_unidentifiedDifficultyWord;
	ObjectTypeCount m_objectCounts[32];
	ListAsciiString m_completedVideo;
	std::list<AsciiStringObjectIDPair> m_testingSpeech;
	std::list<AsciiStringObjectIDPair> m_testingAudio;
	ListAsciiString m_uiInteractions;
	ListAsciiString m_unidentifiedList;
	ListAsciiStringObjectID m_triggeredSpecialPowers[32];
	ListAsciiStringObjectID m_midwaySpecialPowers[32];
	ListAsciiStringObjectID m_finishedSpecialPowers[32];
	ListAsciiStringObjectID m_completedUpgrades[32];
	std::vector<RvaScriptScience> m_acquiredSciences[32];
	ListAsciiStringCoord3D m_toppleDirections;
	std::vector<NamedReveal> m_namedReveals;
	BreezeInfo m_breezeInfo;
	Int m_gameDifficulty;
	Bool m_freezeByScript;
	char m_beforeAllObjectTypes[3];
	std::vector<ObjectTypes *> m_allObjectTypeLists;
	Bool m_objectsShouldReceiveDifficultyBonus;
	Bool m_ChooseVictimAlwaysUsesNormal;
	Bool m_shownMPLocalDefeatWindow;

	__forceinline std::vector<SequentialScript *>::iterator cleanupSequentialScript(
		std::vector<SequentialScript *>::iterator it,
		Bool cleanDanglers)
	{
		SequentialScript *seqScript = *it;
		if (!seqScript)
			return m_sequentialScripts.erase(it);

		if (cleanDanglers) {
			while (seqScript) {
				SequentialScript *scriptToDelete = seqScript;
				seqScript = seqScript->m_nextScriptInSequence;
				scriptToDelete->deleteInstance(1);
			}
			*it = 0;
		}

		if (*it == 0)
			return m_sequentialScripts.erase(it);

		return it + 1;
	}

	__forceinline void removeObjectTypes(ObjectTypes *typesToRemove)
	{
		if (!typesToRemove)
			return;

		std::vector<ObjectTypes *>::iterator it = std::find(
			m_allObjectTypeLists.begin(), m_allObjectTypeLists.end(),
			typesToRemove);
		if (it == m_allObjectTypeLists.end())
			return;

		typesToRemove->deleteInstance();
		m_allObjectTypeLists.erase(it);
	}
};

void rva0034f950ReleaseBfmeTable();

// ?reset@ScriptEngine@@UAEXXZ
void ScriptEngine::reset(void)
{
	if (TheGameEngine && TheWritableGlobalData)
		TheGameEngine->setFramesPerSecondLimit(
			TheWritableGlobalData->m_framesPerSecondLimit);

	if (TheInGameUI)
		((BfmeInGameUI_setInputEnabled *)TheInGameUI)->setInputEnabled(true);
	if (TheMouse)
		((BfmeMouse_setVisibility *)TheMouse)->setVisibility(true);
	if (TheScriptActions)
		TheScriptActions->reset();
	if (TheScriptConditions)
		TheScriptConditions->reset();

	m_numAttackInfo = 1;
	m_endGameTimer = -1;
	m_closeWindowTimer = -1;
	m_firstUpdate = true;
	m_callingTeam = 0;
	m_callingObject = 0;
	m_conditionTeam = 0;
	m_conditionObject = 0;
	m_currentPlayer = 0;
	m_skirmishHumanPlayer = 0;
	m_frameObjectCountChanged = 0;
	m_unidentifiedDifficultyWord = 0;
	m_fade = 0;
	m_curFadeFrame = 0;
	m_minFade = 1.0f;
	m_maxFade = 0.0f;
	m_fadeFramesIncrease = 0;
	m_fadeFramesHold = 0;
	m_fadeFramesDecrease = 0;
	m_curFadeValue = 0.0f;
	m_fadeActive = false;
	m_shownMPLocalDefeatWindow = false;

	m_counterTree.clear();
	m_flagTree.clear();
	m_unitReferenceTree.clear();
	m_teamReferenceTree.clear();
	m_humanImpassableTree.clear();

	const Real pi = 3.14159265358979323846f;
	m_breezeInfo.m_direction = pi / 3.0f;
	m_breezeInfo.m_directionX = sinf(m_breezeInfo.m_direction);
	m_breezeInfo.m_directionY = cosf(m_breezeInfo.m_direction);
	m_breezeInfo.m_intensity = 0.07f * pi / 8.0f;
	m_breezeInfo.m_lean = pi / 200.0f;
	m_breezeInfo.m_breezePeriod = 10 * 5;
	m_breezeInfo.m_randomness = 0.2f;
	m_breezeInfo.m_breezeVersion = 0;

	m_freezeByScript = false;
	m_gameDifficulty = 1;
	m_objectsShouldReceiveDifficultyBonus = true;
	m_ChooseVictimAlwaysUsesNormal = false;

	while (!m_sequentialScripts.empty())
		cleanupSequentialScript(m_sequentialScripts.begin(), true);

	for (std::vector<ObjectTypes *>::iterator it =
		m_allObjectTypeLists.begin(); it != m_allObjectTypeLists.end();
		it = m_allObjectTypeLists.begin()) {
		if (*it)
			removeObjectTypes(*it);
		else
			m_allObjectTypeLists.erase(it);
	}

	{
		ScopedStringRelease none(0);
	}
	m_namedReveals.clear();
	m_namedObjects.clear();

	m_completedVideo.clear();
	m_uiInteractions.clear();
	m_testingSpeech.clear();
	m_testingAudio.clear();
	m_unidentifiedList.clear();

	for (Int i = 0; i < 32; ++i) {
		m_triggeredSpecialPowers[i].clear();
		m_midwaySpecialPowers[i].clear();
		m_finishedSpecialPowers[i].clear();
		m_acquiredSciences[i].clear();
		m_completedUpgrades[i].clear();
	}

	rva0034f950ReleaseBfmeTable();

	for (Int i = 0; i < 256; ++i)
		m_attackPriorityInfo[i].resetOwnedObject();

	for (Int i = 0; i < 32; ++i)
		m_objectCounts[i].clear();

	m_toppleDirections.clear();
}
