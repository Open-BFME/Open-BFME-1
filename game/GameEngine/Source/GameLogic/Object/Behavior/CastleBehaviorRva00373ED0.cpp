// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport
//
// ?rva00373ED0@CastleBehavior@@QAEXXZ @ 0x00373ED0
//
// Hands a castle that can unpack to the player who holds the ground around it.
// Every object in the capture radius counts for its player: two points for a
// human and one for a computer player, times the object's command points, plus
// one more share for the first object. The best player gets the castle if all
// players present are allies; otherwise it goes back to the civilian player.
// Donor: BFME 2's CastleBehavior::rva00398E9A (open-bfme-2,
// CastleBehaviorRva00398E9A.cpp).

#define _STLP_NO_EXCEPTIONS 1
#define BFME_STLP_NODE_ALLOC 1
#define __PLACEMENT_VEC_NEW_INLINE
#include <vector>
#include <set>
#include <bitset>

#include "../../../../Include/Common/ScalarTypes.h"
#include "../../../../../Libraries/Include/Lib/Coord3D.h"

class Object;
class Team;

enum NameKeyType
{
	NAMEKEY_INVALID = 0
};

enum Relationship
{
	ENEMIES = 0,
	NEUTRAL,
	ALLIES
};

enum IterOrderType
{
	ITER_FASTEST = 0
};

class Player
{
public:
	Relationship getRelationship(const Team *team) const;
	Int getPlayerIndex() const { return m_playerIndex; }
	Int getPlayerType() const { return m_playerType; }
	Team *getDefaultTeam() const { return m_defaultTeam; }

private:
	unsigned char m_pad00[0x24];
	Int m_playerIndex;	// +0x24
	unsigned char m_pad28[0x2C - 0x28];
	Int m_playerType;	// +0x2C
	unsigned char m_pad30[0x230 - 0x30];
	Team *m_defaultTeam;	// +0x230
};

class PlayerList
{
public:
	Player *findPlayerWithNameKey(NameKeyType key);
	Player *getNthPlayer(Int index);
};
extern PlayerList *ThePlayerList;

class NameKeyGenerator
{
public:
	NameKeyType nameToKey(const char *name);
};
extern NameKeyGenerator *TheNameKeyGenerator;

class GameLogic
{
public:
	UnsignedInt getFrame() const { return m_frame; }

private:
	unsigned char m_pad00[0x3C];
	UnsignedInt m_frame;
};
extern GameLogic *TheGameLogic;

class Overridable
{
public:
	const Overridable *getFinalOverride() const;

	void *m_vtable;
	Overridable *m_nextOverride;
};

class ThingTemplate : public Overridable
{
public:
	Int getValue4B4() const { return m_value4B4; }

private:
	unsigned char m_pad08[0x4B4 - 0x08];
	Int m_value4B4;
};

// Two Object methods whose bodies are recorded under stand-in class names.
class BfmeRva9140Member
{
public:
	void finish();
};

class BfmeRva491F0Object
{
public:
	void activate();
};

template <int N> class CastleObjectSlots : public CastleObjectSlots<N - 1>
{
public:
	virtual void gap(char (*)[N]) = 0;
};
template <> class CastleObjectSlots<0>
{
};

class Object : public CastleObjectSlots<20>
{
public:
	virtual void setTeam(Team *team) = 0;	// +0x50

	Player *getControllingPlayer() const;
	void rva001C15F0();

	Team *getTeam() const { return m_team; }
	const Coord3D *getPosition() const { return &m_cachedPos; }
	const ThingTemplate *getTemplate() const
	{
		if (!m_template || !m_template->m_nextOverride)
			return m_template;
		return (const ThingTemplate *)m_template->m_nextOverride->getFinalOverride();
	}

	void changeTeam(Team *team)
	{
		setTeam(team);
		reinterpret_cast<BfmeRva9140Member *>(this)->finish();
		reinterpret_cast<BfmeRva491F0Object *>(this)->activate();
		rva001C15F0();
	}

private:
	ThingTemplate *m_template;
	unsigned char m_pad08[0x38 - 0x08];
	Coord3D m_cachedPos;	// +0x38
	unsigned char m_pad44[0x23C - 0x44];
	Team *m_team;	// +0x23C
};

struct VptrZeroBlock24
{
	UnsignedInt m_bits[6];
};
struct KindOfMaskType : public VptrZeroBlock24
{
};
extern "C" const KindOfMaskType __identifier("?KINDOFMASK_NONE@@3V?$BitFlags@$0MA@@@B");
#define KINDOFMASK_NONE __identifier("?KINDOFMASK_NONE@@3V?$BitFlags@$0MA@@@B")

class KindOfMask
{
public:
	KindOfMask(Int a) { m_bits.set(a); }
	__forceinline KindOfMask(Int a, Int b, Int c, Int d)
	{
		m_bits.set(a);
		m_bits.set(b);
		m_bits.set(c);
		m_bits.set(d);
	}
	operator const VptrZeroBlock24 &() const
	{
		return *reinterpret_cast<const VptrZeroBlock24 *>(this);
	}

private:
	_STL::bitset<192> m_bits;
};

class PartitionFilter
{
public:
	PartitionFilter() : m_next(0) {}
	virtual ~PartitionFilter() {}
	virtual bool Allow(const Object &object) const = 0;
	virtual unsigned int AllowPlayer() const;
	PartitionFilter *link(PartitionFilter *next);

	PartitionFilter *m_next;
};

class Rva0025ED50RootFilter : public PartitionFilter
{
public:
	Rva0025ED50RootFilter() {}
	virtual ~Rva0025ED50RootFilter() {}
	virtual bool Allow(const Object &) const;
};

// The two mask filters' constructors have to be in sight: they tell the
// compiler that the mask's address is not kept, so its stack slot is reused.
class Rva00251980VptrZeroBlockObject : public PartitionFilter
{
public:
	__declspec(noinline) Rva00251980VptrZeroBlockObject(const VptrZeroBlock24 &mask)
		: m_block(mask) {}
	virtual ~Rva00251980VptrZeroBlockObject() {}
	virtual bool Allow(const Object &) const;

	VptrZeroBlock24 m_block;
};

class Rva00160BE0VptrZeroBlockObject : public PartitionFilter
{
public:
	__declspec(noinline) Rva00160BE0VptrZeroBlockObject(
		const VptrZeroBlock24 &first, const VptrZeroBlock24 &second)
		: m_first(first), m_second(second) {}
	virtual ~Rva00160BE0VptrZeroBlockObject() {}
	virtual bool Allow(const Object &) const;

	VptrZeroBlock24 m_first;
	VptrZeroBlock24 m_second;
};

struct Rva00373ED0Entry
{
	Object *object;
	UnsignedInt unknown04;
};

struct Rva00373ED0ResultData
{
	_STL::vector<Rva00373ED0Entry> entries;
	Rva00373ED0Entry *current;
	Int references;
};

struct BfmeWideResult
{
	Rva00373ED0ResultData *value;

	BfmeWideResult();
	BfmeWideResult(const BfmeWideResult &);
	~BfmeWideResult()
	{
		if (--value->references == 0)
			delete value;
	}

	Object *next()
	{
		if (value->current == value->entries.end())
			return 0;
		return (value->current++)->object;
	}
};

class PartitionManager
{
public:
	BfmeWideResult iterate(const Coord3D *center, Real range, IterOrderType order,
		PartitionFilter *filter, Bool flag);
};
extern PartitionManager *ThePartitionManager;

// The players seen so far. The ledger holds the set's insert, constructor and
// destructor under three different element names of the same size.
struct Rva003709C0Target;
struct Gen_t_0036ea80_k4
{
	int value;
};

typedef _STL::_Rb_tree<Rva003709C0Target *, Rva003709C0Target *,
	_STL::_Identity<Rva003709C0Target *>, _STL::less<Rva003709C0Target *>,
	_STL::allocator<Rva003709C0Target *> > PlayerTree;
typedef _STL::_Rb_tree<Gen_t_0036ea80_k4, Gen_t_0036ea80_k4,
	_STL::_Identity<Gen_t_0036ea80_k4>, _STL::less<Gen_t_0036ea80_k4>,
	_STL::allocator<Gen_t_0036ea80_k4> > PlayerTreeDtorView;

namespace _STL
{
template <> PlayerTreeDtorView::~_Rb_tree();
template <> _STL::pair<PlayerTree::iterator, bool> PlayerTree::insert_unique(
	Rva003709C0Target *const &);
}

extern void j_0000fc45();

class PlayersSeen
{
public:
	typedef PlayerTree::iterator iterator;

	PlayersSeen() { construct(); }
	~PlayersSeen() { reinterpret_cast<PlayerTreeDtorView *>(m_storage)->~_Rb_tree(); }

	iterator begin() { return tree()->begin(); }
	iterator end() { return tree()->end(); }
	void insert(Player *const &player)
	{
		tree()->insert_unique(reinterpret_cast<Rva003709C0Target *const &>(player));
	}

private:
	// The recorded constructor belongs to a tree of int; call its thunk as a member.
	void construct()
	{
		union
		{
			void (*thunk)();
			void (PlayersSeen::*member)();
		} call;
		call.thunk = j_0000fc45;
		(this->*call.member)();
	}
	PlayerTree *tree() { return reinterpret_cast<PlayerTree *>(m_storage); }

	unsigned char m_storage[sizeof(PlayerTree)];
};

class Rva0036E420Castle
{
public:
	Bool canUnpack(Bool checkTimer);
};

struct CastleBehaviorModuleData
{
	unsigned char prefix[0x34];
	Real m_captureRadius;	// +0x34
};

class CastleBehavior
{
public:
	void rva00373ED0();
	Bool isPlayerAllowedToCapture(Player *player, Bool mode);

private:
	// Retail passes 2 for the flag.
	Bool isAllowedToCapture(Player *player, Int mode)
	{
		typedef Bool (CastleBehavior::*View)(Player *, Int);
		return (this->*reinterpret_cast<View>(&CastleBehavior::isPlayerAllowedToCapture))(player, mode);
	}

	void *m_vtable;
	const CastleBehaviorModuleData *m_moduleData;
	Object *m_object;
};

// Retail finishes each coordinate before it reads the next.
static __forceinline void copyInOrder(Coord3D &to, const Coord3D &from)
{
	volatile Coord3D &out = to;
	const volatile Coord3D &in = from;
	out.x = in.x;
	out.y = in.y;
	out.z = in.z;
}

void CastleBehavior::rva00373ED0()
{
	if (!reinterpret_cast<Rva0036E420Castle *>(this)->canUnpack(false))
		return;

	Object *castle = m_object;
	if (!castle)
		return;

	Player *civilian = ThePlayerList->findPlayerWithNameKey(
		TheNameKeyGenerator->nameToKey("PlyrCivilian"));

	const CastleBehaviorModuleData *data = m_moduleData;
	if (data->m_captureRadius <= 0.0f)
		return;

	Coord3D position;
	copyInOrder(position, *castle->getPosition());

	KindOfMask accepted(8, 9, 10, 11);
	BfmeWideResult objects = ThePartitionManager->iterate(&position,
		data->m_captureRadius, ITER_FASTEST,
		Rva00160BE0VptrZeroBlockObject(KindOfMask(126), KINDOFMASK_NONE).link(
			Rva00251980VptrZeroBlockObject(accepted).link(&Rva0025ED50RootFilter())),
		false);

	_STL::vector<Int> scores((_STL::vector<Int>::size_type)32, -1);
	PlayersSeen seen;
	Bool contested = false;

	Object *candidate;
	while ((candidate = objects.next()) != 0)
	{
		Player *player = candidate->getControllingPlayer();
		Player *seenPlayer = player;
		if (player == civilian)
			continue;

		for (PlayersSeen::iterator it = seen.begin(); it != seen.end(); ++it)
		{
			Player *other = reinterpret_cast<Player *>(*it);
			if (player->getRelationship(other->getDefaultTeam()) != ALLIES)
			{
				contested = true;
				break;
			}
		}
		seen.insert(seenPlayer);

		Int weight = (player->getPlayerType() == 0) + 1;
		Int index = player->getPlayerIndex();
		if (scores[index] < 0)
			scores[index] = weight;
		scores[index] += weight;
		scores[index] += candidate->getTemplate()->getValue4B4() * weight;
	}

	Int bestScore = -1;
	Int bestIndex = -1;
	for (Int i = 0; i < 32; ++i)
	{
		if (scores[i] > bestScore)
		{
			bestIndex = i;
			bestScore = scores[i];
		}
	}

	Player *winner = 0;
	if (bestIndex != -1)
		winner = ThePlayerList->getNthPlayer(bestIndex);

	if (winner && !contested)
	{
		Team *team = winner->getDefaultTeam();
		if (team != castle->getTeam() && isAllowedToCapture(winner, 2))
			castle->changeTeam(team);
	}
	else if (TheGameLogic->getFrame() > 5 && civilian &&
		civilian != castle->getControllingPlayer())
	{
		Team *team = civilian->getDefaultTeam();
		if (team)
			castle->changeTeam(team);
	}
}
