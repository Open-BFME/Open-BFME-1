// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
//
// ScriptConditions::evaluateSkirmishPlayerHasUnitsInArea, retail 0x0032C090, 700
// bytes: the scripting test "this player has units in that area".
//
// For every player of the parameter it walks the teams and their members and
// counts those inside the trigger area, leaving out four template kinds, the dead
// and one more kind. The answer is cached in the condition (custom data -1 or 1)
// until the script engine sees the object count change.
//
// Reference: Zero Hour ScriptConditions.cpp evaluateSkirmishPlayerHasUnitsInArea,
// and the BFME 2 body of that name in Open-BFME-2
// ScriptConditions_evaluateTeamStateIs.cpp. BFME 1 tests the cache inside the
// player loop. The class views follow ScriptConditionsRva0032ABC0.cpp.

#include "ascii_string.h"

extern void j_00022a70();

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

typedef int Int;
typedef unsigned int UnsignedInt;
typedef unsigned short UnsignedShort;
typedef bool Bool;

class Object;
class PolygonTrigger;

class BfmeObjectVirtualTail
{
public:
	unsigned char m_vt[4];
};

class BfmeObjectVbptrCarrier : public virtual BfmeObjectVirtualTail
{
public:
	unsigned char m_carrier[4];
};

class BfmeObjectVtbl
{
public:
	virtual void bfmeObjectSlot0();
};

class Overridable
{
public:
	virtual ~Overridable();
	const Overridable *getFinalOverride() const;

	Overridable *m_nextOverride;
};

template <class T>
class BfmeOverride
{
public:
	const T *operator->() const
	{
		const T *value = m_overridable;
		if (value && value->m_nextOverride)
			value = (const T *)value->m_nextOverride->getFinalOverride();
		return value;
	}

	const T *volatile m_overridable;
};

class BfmeObjectDlinkBase
{
public:
	Object *dlink_next_TeamMemberList() const;
	BfmeOverride<class ThingTemplate> m_template;
};

class BfmeObjectDlinkPad
{
public:
	unsigned char m_pad[0x60];
};

class ThingTemplate : public Overridable
{
public:
	unsigned char m_unmodelled_008[0xc0];
	UnsignedInt m_kindOf[6];

	Bool hasKind(UnsignedInt kind) const
	{
		UnsignedInt mask = 1u << (kind & 31);
		return (m_kindOf[kind >> 5] & mask) == mask;
	}
	Bool isKindOf(UnsignedInt kind) const
	{
		UnsignedInt word = m_kindOf[kind >> 5];
		return (word & (1u << (kind & 31))) != 0;
	}
};

class Object : public BfmeObjectVtbl, public BfmeObjectDlinkBase,
	public BfmeObjectDlinkPad, public BfmeObjectVbptrCarrier
{
public:
	const ThingTemplate *getTemplate() const
	{
		return m_template.operator->();
	}
	Bool isInside(const PolygonTrigger *pTrigger) const;

	unsigned char m_tail[0x344 - 0x70];
	unsigned char m_status344;
};

typedef Object *(Object::*GetNextFunc)() const;

template <class ObjectType>
class DLINK_ITERATOR
{
public:
	DLINK_ITERATOR(ObjectType *cur, GetNextFunc getNext)
		: m_cur(cur), m_getNext(getNext) { }

	Bool done() const { return m_cur == 0; }
	ObjectType *cur() const { return m_cur; }
	void advance()
	{
		if (m_cur)
			m_cur = (m_cur->*m_getNext)();
	}

private:
	ObjectType *m_cur;
	GetNextFunc m_getNext;
};

// Team instance-list advance is reached through the ILT at 0x00022A70
// (canonical owner ?j_00022a70@@YAXXZ; pinned provider
// ?_bfme_nextInInstanceList@Team@@QAEPAV1@XZ). Same union pattern as the
// sibling ScriptConditionsRva00326F40.cpp; the undefined member declaration
// above used to leave ?_bfme_nextInInstanceList@BfmeTeamInstanceLink@@QAEPAV1@XZ
// unresolved at link time.
class BfmeTeamInstanceLink
{
public:
};

class Team
{
public:
	Bool didEnterOrExit() const { return m_enteredOrExited; }
	DLINK_ITERATOR<Object> iterate_TeamMemberList() const
	{
		return DLINK_ITERATOR<Object>(m_firstMember,
			BfmeObjectDlinkBase::dlink_next_TeamMemberList);
	}

	unsigned char m_pad00[0x0c];
	Object *m_firstMember;
	unsigned char m_pad10[0x30 - 0x10];
	Bool m_enteredOrExited;
};

typedef BfmeTeamInstanceLink *(BfmeTeamInstanceLink::*BfmeGetNextTeamFunc)();
static __forceinline BfmeGetNextTeamFunc bfmeTeamInstanceNext()
{
	union { void (*fn)(); BfmeGetNextTeamFunc call; } u = { j_00022a70 };
	return u.call;
}

class BfmeTeamIterator
{
public:
	BfmeTeamIterator(Team *cur, BfmeGetNextTeamFunc getNext) : m_cur(cur), m_getNext(getNext) { }
	Bool done() const { return m_cur == 0; }
	Team *cur() const { return m_cur; }
	void advance()
	{
		if (m_cur)
			m_cur = (Team *)(((BfmeTeamInstanceLink *)m_cur)->*m_getNext)();
	}

private:
	Team *m_cur;
	BfmeGetNextTeamFunc m_getNext;
};

class TeamPrototype
{
public:
	unsigned char m_beforeInstances[0x274];
	Team *m_firstInstance;
	BfmeTeamIterator iterate_TeamInstanceList() const { return BfmeTeamIterator(m_firstInstance, bfmeTeamInstanceNext()); }
};

struct PlayerTeamNode
{
	PlayerTeamNode *m_next;
	PlayerTeamNode *m_prev;
	TeamPrototype *m_data;
};

struct PlayerTeamList
{
	PlayerTeamNode *m_node;
	PlayerTeamNode *begin() const { return m_node->m_next; }
	PlayerTeamNode *end() const { return m_node; }
};

class Player
{
public:
	const PlayerTeamList *getPlayerTeams() const { return &m_playerTeamPrototypes; }

	unsigned char m_beforeTeams[0x288];
	PlayerTeamList m_playerTeamPrototypes;
};

class PlayerList
{
public:
	Player *getEachPlayerFromMask(UnsignedShort &maskToAdjust);
};
extern PlayerList *ThePlayerList;

class Parameter
{
public:
	enum { LESS_THAN = 0, LESS_EQUAL, EQUAL, GREATER_EQUAL, GREATER, NOT_EQUAL };

	unsigned char m_pad00[0x08];
	Int m_int;
	unsigned char m_pad0c[0x04];
	AsciiString m_string;
};

class Condition
{
public:
	Int getCustomData() const { return m_customData; }
	void setCustomData(Int data) { m_customData = data; }
	UnsignedInt getCustomFrame() const { return m_customFrame; }
	void setCustomFrame(UnsignedInt frame) { m_customFrame = frame; }

	unsigned char m_beforeCustomData[0x44];
	Int m_customData;
	UnsignedInt m_customFrame;
};

class ScriptEngine
{
public:
	virtual void slot00(); virtual void slot01(); virtual void slot02(); virtual void slot03();
	virtual void slot04(); virtual void slot05(); virtual void slot06(); virtual void slot07();
	virtual void slot08(); virtual void slot09(); virtual void slot10(); virtual void slot11();
	virtual void slot12(); virtual void slot13(); virtual void slot14(); virtual void slot15();
	virtual void slot16(); virtual void slot17(); virtual void slot18(); virtual void slot19();
	virtual void slot20(); virtual void slot21();
	virtual PolygonTrigger *getQualifiedTriggerAreaByName(AsciiString name);	// vtable+0x58

	UnsignedShort unidentified_0034DB40(Parameter *pParam);
	UnsignedInt getFrameObjectCountChanged() const { return m_frameObjectCountChanged; }
	UnsignedInt getFrameRva170DC() const { return m_frameRva170DC; }

	unsigned char m_beforeFrames[0x170d8 - 4];
	UnsignedInt m_frameObjectCountChanged;
	UnsignedInt m_frameRva170DC;
};
extern ScriptEngine *TheScriptEngine;

class ScriptConditions
{
protected:
	Bool evaluateSkirmishPlayerHasUnitsInArea(Condition *pCondition, Parameter *pSkirmishPlayerParm,
		Parameter *pTriggerParm);
};

Bool ScriptConditions::evaluateSkirmishPlayerHasUnitsInArea(Condition *pCondition,
	Parameter *pSkirmishPlayerParm, Parameter *pTriggerParm)
{
	AsciiString triggerName = pTriggerParm->m_string;
	PolygonTrigger *pTrig = TheScriptEngine->getQualifiedTriggerAreaByName(pTriggerParm->m_string);
	if (pTrig == 0)
		return false;

	UnsignedShort playerMask = TheScriptEngine->unidentified_0034DB40(pSkirmishPlayerParm);
	while (playerMask)
	{
		Player *pPlayer = ThePlayerList->getEachPlayerFromMask(playerMask);
		if (!pPlayer)
			continue;

		if (pCondition->getCustomData() != 0 &&
			TheScriptEngine->getFrameObjectCountChanged() <= pCondition->getCustomFrame() &&
			TheScriptEngine->getFrameRva170DC() <= pCondition->getCustomFrame())
		{
			// The object count has not changed since the answer was cached. The
			// repeated test against -1 decides retail's register choice.
			if (pCondition->getCustomData() == -1)
				continue;
			if (pCondition->getCustomData() != -1 && pCondition->getCustomData() == 1)
				return true;
		}

		// Retail reads TheScriptEngine again after the walk, also with no teams.
		_ReadWriteBarrier();
		Int count = 0;
		for (const PlayerTeamNode *it = pPlayer->getPlayerTeams()->begin();
			it != pPlayer->getPlayerTeams()->end(); it = it->m_next)
		{
			for (BfmeTeamIterator titer = it->m_data->iterate_TeamInstanceList(); !titer.done(); titer.advance())
			{
				Team *team = titer.cur();
				if (!team)
					continue;
				for (DLINK_ITERATOR<Object> iter = team->iterate_TeamMemberList(); !iter.done(); iter.advance())
				{
					Object *pObj = iter.cur();
					if (!pObj)
						continue;
					if ((pObj->getTemplate()->m_kindOf[2] & 0x01000000) || (pObj->getTemplate()->m_kindOf[4] & 0x00000020)
						|| (pObj->getTemplate()->m_kindOf[4] & 0x00800000) || (pObj->getTemplate()->m_kindOf[5] & 0x00002000))
						continue;
					if (!pObj->isInside(pTrig))
						continue;
					if ((pObj->m_status344 & 1) != 0 || (pObj->getTemplate()->m_kindOf[0] & 0x02000000))
						continue;
					count++;
				}
			}
		}

		pCondition->setCustomFrame(TheScriptEngine->getFrameObjectCountChanged());
		if (count > 0)
		{
			pCondition->setCustomData(1);
			return true;
		}
	}

	pCondition->setCustomData(-1);
	return false;
}
