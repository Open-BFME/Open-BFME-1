// cl: /O2 /Ob1

// The body has no matched caller, vtable slot, string literal, or witnessed
// class layout.  Keep the owner and member names address-derived until one of
// those sources identifies them.

class ShroudManager
{
public:
	class Data;
};

class ShroudManager::Data
{
public:
	char EverSeenByPlayer(int playerIndex);
};

class Team;

#include "../../Include/Common/Enums/Relationship.h"






class Player
{
public:
	Relationship getRelationship(const Team *) const;
};

class PlayerList
{
public:
	Player *getNthPlayer(int);
};

extern PlayerList *ThePlayerList;

enum KindOfType
{
	KINDOF_2 = 2,
	KINDOF_B2 = 0xB2
};

#define THING_TU_MEMBERS \
public: bool isKindOf(KindOfType) const;
#include "Thing/thing.h"
#undef THING_TU_MEMBERS

struct Rva001CA9C0
{
	char _0[0x1D8];
	Team *m_ptr01D8;
	char _1[0x34C - 0x1D8 - 4];
	ShroudManager::Data *m_ptr034C;

	bool rva001CA9C0(int);
};

bool Rva001CA9C0::rva001CA9C0(int n)
{
	if (m_ptr034C == 0)
		return false;

	int playerIndex = n;
	Player *p = ThePlayerList->getNthPlayer(playerIndex);
	Relationship relationship = p->getRelationship(m_ptr01D8);
	register Thing *o;
	const KindOfType hostKind = KINDOF_2;

	if (relationship == NEUTRAL)
	{
		o = (Thing *)((char *)this - 0x64);
		if (o->isKindOf(hostKind) && !o->isKindOf(KINDOF_B2))
			goto deny;
	}
	else
	{
		o = (Thing *)((char *)this - 0x64);
		if (o->isKindOf(hostKind) && m_ptr034C->EverSeenByPlayer(playerIndex) &&
			!o->isKindOf(KINDOF_B2))
			goto deny;
	}

	return true;

deny:
	return false;
}
