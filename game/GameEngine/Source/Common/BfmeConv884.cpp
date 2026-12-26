struct BfmeSubESA
{
	unsigned char m_bfmeHead[0x24];
	int m_playerIndex;
};

class Player;

// The ledger names bfmeGoESB's parameter BfmeObjESA, so the body-facing
// stand-in keeps that spelling; the call these bodies make is retail's real
// Object::getControllingPlayer (0x001BE3F0, pinned), named on the retail type
// through a no-op pointer cast.
class Object
{
public:
	Player *getControllingPlayer() const;
};

class BfmeObjESA
{
};

class PartitionFilterSamePlayer
{
public:
	virtual bool Allow(const Object &object) const;
	void *m_next;
	void *m_player;
};

bool PartitionFilterSamePlayer::Allow(const Object &object) const
{
	return m_player == object.getControllingPlayer();
}

class PlayerList
{
public:
	unsigned short getPlayersWithRelationship(int playerIndex,
		int whichPlayerTypes, bool exact);
};

// Both bodies read retail's global at 0x012ED748, which is PlayerList.cpp's
// `PlayerList *ThePlayerList` (mangled ?ThePlayerList@@3PAVPlayerList@@A), so
// both references carry that one name. BfmeGlobESC is this TU's local view of
// the pointee; cast at each use.

extern PlayerList *ThePlayerList;

struct BfmeThingESCa
{
	int bfmeGoESCa();
	unsigned char m_bfmeHead[8];
	BfmeObjESA *m_bfmeP;
};

int BfmeThingESCa::bfmeGoESCa()
{
	BfmeSubESA *s = (BfmeSubESA *)((Object *)m_bfmeP)->getControllingPlayer();
	if (!s)
		return -1;
	return ((PlayerList *)ThePlayerList)->getPlayersWithRelationship(
		s->m_playerIndex, 4, false);
}

struct BfmeThingESCb
{
	int bfmeGoESCb();
	unsigned char m_bfmeHead[8];
	BfmeObjESA *m_bfmeP;
};

int BfmeThingESCb::bfmeGoESCb()
{
	BfmeSubESA *s = (BfmeSubESA *)((Object *)m_bfmeP)->getControllingPlayer();
	if (!s)
		return -1;
	return ((PlayerList *)ThePlayerList)->getPlayersWithRelationship(
		s->m_playerIndex, 4, false);
}
