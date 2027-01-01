// cl: /O2 /Ob2 /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /Igame/GameEngine/Source/Common/System /Igame/GameEngine/Include /Igame/GameEngine/Include/Precompiled /Igame/Libraries/Source/WWVegas/WWLib
#include "PreRTS.h"
#include "../subsystem/SubsystemInterface.h"
#include "snapshot.h"
#include "../xfer/xfer.h"

struct Rva009A29A0Record;

struct Rva009A29A0Window
{
	virtual void slot0() = 0;
	virtual void slot1() = 0;
	virtual void slot2() = 0;
	virtual void slot3() = 0;
	virtual void *slot4() = 0;
	virtual void *slot5() = 0;
	virtual void apply(Rva009A29A0Record *) = 0;
	virtual void *isReady() = 0;
};

// The owner starts with the live record list, count and dirty list.
// Each list stores a back-pointer to the link that refers to this node.
struct Rva009A29A0Record
{
	struct Rva009A2240Endpoint
	{
		Rva009A2240Endpoint *m_prev;
		Rva009A2240Endpoint *m_next;
		Rva009A29A0Record *m_node;
		unsigned int m_rva009A2240_0c;
		float value;
	};

	struct Rva009A2240Owner
	{
		Rva009A29A0Record *m_root;
		unsigned int m_nodeCount;
		Rva009A29A0Record *m_dirty;
	};

	Rva009A29A0Record(Rva009A29A0Window *, void *);

	Rva009A2240Owner *m_owner;
	Rva009A29A0Window *m_source;
	Rva009A29A0Record **m_rootPrev;
	Rva009A29A0Record *m_rootNext;
	Rva009A29A0Record **m_dirtyPrev;
	Rva009A29A0Record *m_dirtyNext;
	Rva009A29A0Record **m_openPrev;
	Rva009A29A0Record *m_openNext;
	int m_rva009A3AD0_020;
	Rva009A2240Endpoint m_endpoints[6];
	void *m_rva009A2240_09c;
	void *m_cachedVersion;
};

typedef char Rva009A2240RecordSize[sizeof(Rva009A29A0Record) == 0xa4 ? 1 : -1];

Rva009A29A0Record::Rva009A29A0Record(
	Rva009A29A0Window *window, void *ownerArgument)
{
	Rva009A2240Owner *owner = (Rva009A2240Owner *)ownerArgument;
	m_source = window;
	m_owner = owner;
	m_rva009A3AD0_020 = 0;
	m_cachedVersion = 0;
	++owner->m_nodeCount;
	m_rootPrev = &owner->m_root;
	Rva009A29A0Record *head = owner->m_root;
	m_rootNext = head;
	if (head != 0)
		head->m_rootPrev = &m_rootNext;
	owner->m_root = this;
	Rva009A29A0Record **dirty = &owner->m_dirty;

	// The low bit distinguishes the two endpoints of each axis.
	m_endpoints[0].m_node = this;
	m_endpoints[0].m_rva009A2240_0c = 1;
	m_endpoints[0].value = 0;
	m_endpoints[0].m_prev = 0;
	m_endpoints[1].m_node = this;
	m_endpoints[1].m_rva009A2240_0c = 0;
	m_endpoints[1].value = 0;
	m_endpoints[1].m_prev = 0;
	m_endpoints[2].m_node = this;
	m_endpoints[2].m_rva009A2240_0c = 3;
	m_endpoints[2].value = 0;
	m_endpoints[2].m_prev = 0;
	m_endpoints[3].m_node = this;
	m_endpoints[3].m_rva009A2240_0c = 2;
	m_endpoints[3].value = 0;
	m_endpoints[3].m_prev = 0;
	m_endpoints[4].m_node = this;
	m_endpoints[4].m_rva009A2240_0c = 5;
	m_endpoints[4].value = 0;
	m_endpoints[4].m_prev = 0;
	m_endpoints[5].m_node = this;
	m_endpoints[5].m_rva009A2240_0c = 4;
	m_endpoints[5].value = 0;
	m_endpoints[5].m_prev = 0;

	m_dirtyPrev = dirty;
	head = *dirty;
	m_dirtyNext = head;
	if (head != 0)
		head->m_dirtyPrev = &m_dirtyNext;
	*dirty = this;
	m_rva009A2240_09c = m_source->slot4();
	m_cachedVersion = m_source->slot5();
}

class BfmeLinkXX;

class BfmeReachXX
{
public:
	BfmeLinkXX *m_bfmeBack;			// 0x00
	unsigned char m_bfmeBody[0xc];		// 0x04
	BfmeReachXX *m_bfmeOn;			// 0x10
};

class BfmeLinkXX
{
public:
	void bfmeDropXX(void);

private:
	unsigned char m_bfmeHead[0x10];		// 0x00
	BfmeReachXX *m_bfmeOn;			// 0x10
	BfmeLinkXX *m_bfmeBack;			// 0x14
};

void BfmeLinkXX::bfmeDropXX(void)
{
	if (m_bfmeOn != 0)
	{
		if (m_bfmeBack != 0)
			m_bfmeBack->m_bfmeOn = m_bfmeOn;

		m_bfmeOn->m_bfmeBack = m_bfmeBack;
		m_bfmeOn = 0;
	}
}

struct Rva009A2350Node
{
	char pad[8];
	Rva009A2350Node *m_08;
	char pad2[4];
	void *m_10;
};

class Rva009A2350
{
	Rva009A2350Node *m_owner;
	char pad[0x0C];
	void *m_10;
	void *m_14;

public:
	void init();
};

void Rva009A2350::init()
{
	if (m_10)
		return;
	char *p = (char *)m_owner + 8;
	m_10 = p;
	void *q = *(void **)p;
	m_14 = q;
	if (q)
		((void **)q)[4] = &m_14;
	m_owner->m_08 = (Rva009A2350Node *)this;
}

// 0x009A2380: unreferenced, after int3 padding: hands the second word to the
// matched CollisionManagerImpl::UnRegisterObject (0x009A36F0) on the object in the first.
// Address-derived names.
class Rva009A36F0Param;
class CollisionManagerImpl
{
public:
	CollisionManagerImpl();
	~CollisionManagerImpl();
	void Update();
	void UnRegisterObject(Rva009A36F0Param *param);

private:
	unsigned char m_data[0xc070];
};

class Rva009A2380Link
{
	CollisionManagerImpl *m_owner;
	Rva009A36F0Param *m_param;

public:
	void run();
};

void Rva009A2380Link::run()
{
	m_owner->UnRegisterObject(m_param);
}

struct Rva009A2390PrimaryLink
{
	Rva009A2390PrimaryLink *m_next;
	unsigned int m_pad04;
	Rva009A2390PrimaryLink *m_prev;
};

struct Rva009A2390EmbeddedLink;

struct Rva009A2390Owner
{
	unsigned int m_pad00;
	unsigned int m_refCount;
	unsigned int m_pad08;
	Rva009A2390EmbeddedLink *m_heads[6];
};

struct Rva009A2390SecondaryLink
{
	Rva009A2390SecondaryLink *m_prev;
	Rva009A2390SecondaryLink *m_next;
	char m_pad08[8];
	Rva009A2390SecondaryLink *m_ownerNext;
};

struct Rva009A2390EmbeddedLink
{
	Rva009A2390EmbeddedLink *m_links[2];
	char m_pad08[0xc];
};

// The destructor at 0x009A2390 acts on a per-object record.
// The separate 0xc070 allocation in the manager holds the implementation.
class Rva009A45A0CollisionData
{
public:
	~Rva009A45A0CollisionData();

private:
	Rva009A2390Owner *m_owner;
	unsigned int m_pad04;
	Rva009A2390PrimaryLink *m_primaryPrev;
	Rva009A2390PrimaryLink *m_primaryNext;
	Rva009A2390SecondaryLink *m_secondaryPrev;
	Rva009A2390SecondaryLink *m_secondaryNext;
	char m_pad18[0xc];
	Rva009A2390EmbeddedLink m_embedded[6];
	void *m_rva009A2240_09c;
	void *m_cachedVersion;
};

Rva009A45A0CollisionData::~Rva009A45A0CollisionData()
{
	--m_owner->m_refCount;

	if (m_primaryNext != 0)
		m_primaryNext->m_prev = m_primaryPrev;
	m_primaryPrev->m_next = m_primaryNext;
	m_primaryPrev = 0;

	if (m_embedded[0].m_links[0] != 0)
	{
		unsigned int index = 0;
		Rva009A2390EmbeddedLink **next = &m_embedded[0].m_links[1];
		do
		{
			Rva009A2390EmbeddedLink *previous = next[-1];
			if (previous != 0)
				previous->m_links[1] = *next;
			else
				m_owner->m_heads[index >> 1] = *next;

			Rva009A2390EmbeddedLink *current = *next;
			if (current != 0)
				current->m_links[0] = next[-1];
			next[-1] = 0;
			*next = 0;
			++index;
			next = (Rva009A2390EmbeddedLink **)((char *)next + 0x14);
		}
		while (index < 6);
	}

	if (m_secondaryPrev != 0)
	{
		if (m_secondaryNext != 0)
			m_secondaryNext->m_ownerNext = m_secondaryPrev;
		m_secondaryPrev->m_prev = m_secondaryNext;
		m_secondaryPrev = 0;
	}
}

void Force_Rva009A45A0CollisionData_DeletingDestructor(
	Rva009A45A0CollisionData *value)
{
	delete value;
}

// UpdateSort calls 0x009A2420 twice to refresh all six endpoint values.
// The slot-5 result at +0xa0 controls the cached path.
#include "../../../GameEngine/Include/Common/ScalarTypes.h"

#include <math.h>

class Rva009A2420CollisionSource
{
public:
	// Slots 0 and 1 each fill a caller-provided Real[3]; nothing in the bytes
	// says which is current and which is previous.
	virtual void slot00(Real *value) = 0;
	virtual void slot01(Real *value) = 0;
	virtual void v02() = 0;
	virtual void v03() = 0;
	virtual void v04() = 0;
	// Slot 5 (+0x14) returns an int compared against the cached int at +0xA0.
	virtual int slot05() = 0;
};

// The 50.0f literal compiles to the pool constant __real@42480000 that
// dir32_addresses.csv records at 0x0107FAA8.
#define Rva009A2420MoveThreshold (50.0f)

class Rva009A2420CollisionNode
{
public:
	unsigned int getMovementScore(bool allowCache);

private:
	unsigned char m_beforeSource[4];
	Rva009A2420CollisionSource *m_source;
	unsigned char m_beforeFlag[0x1c];
	void *m_flag;
	unsigned char m_beforeValue34[0xc];
	Real m_value34;
	unsigned char m_beforeValue48[0x10];
	Real m_value48;
	unsigned char m_beforeValue5c[0x10];
	Real m_value5c;
	unsigned char m_beforeValue70[0x10];
	Real m_value70;
	unsigned char m_beforeValue84[0x10];
	Real m_value84;
	unsigned char m_beforeValue98[0x10];
	Real m_value98;
	unsigned char m_beforeCachedVersion[4];
	int m_cachedVersion;
};

unsigned int Rva009A2420CollisionNode::getMovementScore(bool allowCache)
{
	if (m_source == 0)
		return 1;

	int version = m_source->slot05();
	if (version != m_cachedVersion)
		m_cachedVersion = version;
	else if (m_flag != 0 && allowCache)
		return 0;

	Real current[3];
	Real previous[3];
	m_source->slot00(current);
	m_source->slot01(previous);

	unsigned int score = 1;
	Real deltaX = (Real)fabs(m_value34 - previous[0]);
	Real deltaY = (Real)fabs(m_value5c - previous[1]);
	Real distance;
	if (deltaX > deltaY)
		distance = deltaX;
	else
		distance = deltaY;
	if (distance > Rva009A2420MoveThreshold)
	{
		score = 11 - (int)((distance - Rva009A2420MoveThreshold) * -0.01f);
		if (score > 10000)
			score = 10000;
	}

	m_value48 = current[0];
	m_value34 = previous[0];
	m_value70 = current[1];
	m_value5c = previous[1];
	m_value98 = current[2];
	m_value84 = previous[2];
	return score;
}

// The manager holds the implementation at +0x0C. Each forwarding method
// passes its argument, if any, through the same tail jump as the game.
class Rva009A2960
{
public:
	void markState();
	void markState3();
};

class Rva009A29A0WindowManager
{
public:
	void set(Rva009A29A0Window *window);
};

class BfmeFlagTarget;

class BfmeSinkC
{
public:
	void bfmeAccept(BfmeFlagTarget *target);
};

class CollisionManager : public SubsystemInterface, public Snapshot
{
public:
	CollisionManager();
	virtual ~CollisionManager();
	virtual void init();
	virtual void reset();
	virtual void update();
	virtual void LoadPostProcess();
	virtual const char *GetSnapshotName();
	virtual void DoXfer(Xfer &xfer);
	void rva009A2570();
	void rva009A2580();
	void rva009A2590(void *collidable);
	void rva009A25A0(Rva009A36F0Param *param);

private:
	CollisionManagerImpl *m_data;
};

typedef char CheckCollisionManagerSize[sizeof(CollisionManager) == 0x10 ? 1 : -1];

CollisionManager::CollisionManager()
{
	m_data = new CollisionManagerImpl;
}

CollisionManager::~CollisionManager()
{
	delete m_data;
}

void CollisionManager::init()
{
}

void CollisionManager::reset()
{
}

void CollisionManager::LoadPostProcess()
{
}

const char *CollisionManager::GetSnapshotName()
{
	return "CollisionManager";
}

void CollisionManager::DoXfer(Xfer &xfer)
{
	Xfer::Version version;
	version.data[0] = 1;
	version.data[1] = 1;
	xfer == version;
	reinterpret_cast<BfmeSinkC *>(m_data)->bfmeAccept(
		reinterpret_cast<BfmeFlagTarget *>(&xfer));
}

void CollisionManager::update()
{
	m_data->Update();
}

void CollisionManager::rva009A2570()
{
	((Rva009A2960 *)m_data)->markState();
}

void CollisionManager::rva009A2580()
{
	((Rva009A2960 *)m_data)->markState3();
}

void CollisionManager::rva009A2590(void *collidable)
{
	((Rva009A29A0WindowManager *)m_data)->set((Rva009A29A0Window *)collidable);
}

void CollisionManager::rva009A25A0(Rva009A36F0Param *param)
{
	m_data->UnRegisterObject(param);
}
