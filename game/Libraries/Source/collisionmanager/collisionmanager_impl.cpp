// cl: /O2 /Ob2 /MD /EHs /DNDEBUG /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS
// stlport
#define _BFME_RETAIL_TREE_INSERT_LAYOUT

// Collision manager implementation. WorldBuilder VA 0x012860A0 names this file.
// 0x009A36F0 detaches the source and defers removal when the manager is busy.
// 0x009A3630 unlinks the record from its pair chains.
#include <string.h>
#include "../../../GameEngine/Source/Common/System/xfer.h"
#pragma intrinsic(memcpy,memset)

struct BfmeHolderZT
{
	BfmeHolderZT *m_bfmeFirst;		// 0x0
};

struct BfmeNodeZT
{
	unsigned char m_bfmeHead[0x2c];		// 0x00
	BfmeHolderZT *m_bfmeBefore;		// 0x2c
	BfmeNodeZT *m_bfmeAfter;		// 0x30
};

class BfmeListZT
{
public:
	void bfmeFreeZT(BfmeNodeZT *node);

private:
	unsigned char m_bfmeHead[0xadec];	// 0x0000
	BfmeNodeZT *m_bfmeSpare;		// 0xadec
	unsigned char m_bfmeGap[4];		// 0xadf0
	BfmeNodeZT *m_bfmeAt;			// 0xadf4
};

void BfmeListZT::bfmeFreeZT(BfmeNodeZT *node)
{
	if (m_bfmeAt == node)
		m_bfmeAt = m_bfmeAt->m_bfmeAfter;

	if (node->m_bfmeAfter != 0)
		node->m_bfmeAfter->m_bfmeBefore = node->m_bfmeBefore;

	node->m_bfmeBefore->m_bfmeFirst = (BfmeHolderZT *)node->m_bfmeAfter;
	node->m_bfmeBefore = 0;
	node->m_bfmeAfter = m_bfmeSpare;
	m_bfmeSpare = node;
}

// Retail 0x009A3200 frees every node through the global
// allocator at 0x00881EB0, which is the game's
// operator delete(void *) defined in game/Libraries/Source/WWVegas/WWLib/
// mem_ops.cpp, so the call is spelled with the real operator.

struct BfmeNodeVMN
{
	char m_bfmePad00[0x30];
	BfmeNodeVMN *m_bfme30;
};

class BfmeTableVMN
{
public:
	void bfmeClearVMN() throw();
	BfmeNodeVMN *m_bfme00[0x2b7b];
	BfmeNodeVMN *m_bfmeadec;
};

void BfmeTableVMN::bfmeClearVMN() throw()
{
	unsigned i;
	BfmeNodeVMN *p;

	for (i = 0; i < 0x2b7b; ++i)
	{
		p = m_bfme00[i];
		while (p != 0)
		{
			BfmeNodeVMN *n = p->m_bfme30;

			::operator delete(p);
			p = n;
		}
	}

	p = m_bfmeadec;
	while (p != 0)
	{
		BfmeNodeVMN *n = p->m_bfme30;

		::operator delete(p);
		p = n;
	}
}

// ?insert@Rva009A3770HashTable@@QAEPAURva009A3770Node@@PAU2@@Z
extern "C" void *__cdecl memcpy(void *d, const void *s, unsigned int n);

void *__cdecl operator new(unsigned int bytes);		// retail 0x00881F30

struct Rva009A3770Node
{
	unsigned char m_head[0x2c];
	void *m_backSlot;
	Rva009A3770Node *m_next;
};

class Rva009A3770HashTable
{
public:
	Rva009A3770Node *insert(Rva009A3770Node *src);

	Rva009A3770Node *m_buckets[0x493];
	Rva009A3770Node *m_freeList;
};

Rva009A3770Node *Rva009A3770HashTable::insert(Rva009A3770Node *src)
{
	Rva009A3770Node *node = m_freeList;

	if (node)
		m_freeList = node->m_next;
	else
		node = (Rva009A3770Node *)operator new(0x34);

	memcpy(node, src, 0x2c);

	unsigned int idx = ((*(unsigned int *)((char *)src + 8) << 16) + *(unsigned int *)((char *)src + 0xc)) % 0x493;

	Rva009A3770Node **slot = &m_buckets[idx];
	node->m_backSlot = slot;

	Rva009A3770Node *head = *slot;
	node->m_next = head;
	if (head)
		head->m_backSlot = &node->m_next;

	*slot = node;

	return node;
}

// retail calls 0x00881EB0, the matched operator delete row
#define bfmeFreeVDB(p) operator delete(p)

struct BfmeNodeVDB
{
	char m_bfmePad[0x30];
	BfmeNodeVDB *m_bfmeNext;
};

class BfmeThingVDB
{
public:
	void bfmeClearVDB() throw();
	BfmeNodeVDB *m_bfmeTable[0x493];
	BfmeNodeVDB *m_bfmeExtra;
};

void BfmeThingVDB::bfmeClearVDB() throw()
{
	for (unsigned i = 0; i < 0x493; ++i) {
		BfmeNodeVDB *p = m_bfmeTable[i];
		while (p) {
			BfmeNodeVDB *next = p->m_bfmeNext;
			bfmeFreeVDB(p);
			p = next;
		}
	}
	BfmeNodeVDB *p = m_bfmeExtra;
	while (p) {
		BfmeNodeVDB *next = p->m_bfmeNext;
		bfmeFreeVDB(p);
		p = next;
	}
}

class Rva009A36F0Thing
{
public:
	unsigned char m_pad0[4];
	int m_4;
	unsigned char m_pad8[8];
	void *m_10;
	Rva009A36F0Thing *m_14;
	unsigned char m_pad18[8];
	void *m_queueHead;
};

class Rva009A36F0Param
{
public:
	virtual void slot0();
	virtual void slot4();
	virtual void slot8();
	virtual void slotc();
	virtual void slot10();
	virtual void slot14();
	virtual void slot18(int);
	virtual Rva009A36F0Thing *slot1c();
};

#include "../../../GameEngine/Include/Common/ScalarTypes.h"

struct Rva009A3540OpaqueOwner;

// One end of a collision data's interval on one axis; each axis keeps its
// end points in a sorted doubly linked list (heads at CollisionManagerImpl
// +0x0c).
struct Rva009A3AD0Endpoint
{
	Rva009A3AD0Endpoint *m_prev;	// +0x00
	Rva009A3AD0Endpoint *m_next;	// +0x04
	class Rva009A45A0CollisionData *m_node;	// +0x08
	unsigned int m_isMax : 1;	// +0x0c
	Real value;	// +0x10

	bool isMin() const { return !m_isMax; }
};

struct Rva009A3AD0Interval
{
	Rva009A3AD0Endpoint m_min;
	Rva009A3AD0Endpoint m_max;
};

class Rva009A45A0CollisionData
{
public:
	~Rva009A45A0CollisionData();

	void *m_owner;	// +0x00
	void *m_source;	// +0x04
	void *m_rootPrev;	// +0x08
	Rva009A45A0CollisionData *m_rootNext;	// +0x0c
	void *m_dirtyPrev;	// +0x10
	Rva009A45A0CollisionData *m_dirtyNext;	// +0x14
	Rva009A45A0CollisionData **m_openPrev;	// +0x18
	Rva009A45A0CollisionData *m_openNext;	// +0x1c
	int m_rva009A3AD0_020;	// +0x20
	union
	{
		Rva009A3AD0Endpoint m_endpoints[6];	// +0x24
		Rva009A3AD0Interval m_intervals[3];
	};
};

void __cdecl operator delete(void *block);

class Rva009A36F0Owner
{
public:
	void unlinkChain(Rva009A36F0Thing *thing);

private:
	unsigned char m_pad0[8];
	Rva009A36F0Thing *m_listHead;
	unsigned char m_padToFlag[0xae04 - 0xc];
	void *m_freeHead;
	unsigned char m_unreconstructed_ae08[4];
	void *m_cursor;
	unsigned char m_padToFlagAE10[0xc06d - 0xae10];
	unsigned char m_flag;
};

struct Rva009A3300Node
{
    char m_pad0[8];
    unsigned int m_key0;
    unsigned int m_key1;
    char m_pad10[0x1c];
};
// The temporary key is 0x2C bytes. Stored nodes append two link words.
struct Rva009A3300Link : Rva009A3300Node
{
	Rva009A3300Link **m_backlink;
	Rva009A3300Link *m_next;
};

class Rva009A3300HashTable
{
public:
    void remove(Rva009A3300Node *entry);
    // ?removeKey@Rva009A3300HashTable@@QAEXII@Z absent-from-retail
    __forceinline void removeKey(unsigned a, unsigned b)
    {
        Rva009A3300Node key;
        key.m_key0 = a;
        key.m_key1 = b;
        remove(&key);
    }
private:
	Rva009A3300Link *m_buckets[0x493];
	Rva009A3300Link *m_freeHead;
	void *m_spare;
	Rva009A3300Link *m_cursor;
};
struct PairNode3630
{
    struct Link { Link **backlink; Link *next; };
    char pad00[8];
    unsigned key0, key1, counter;
    Link first;
    unsigned pad1c;
    Link second;
    unsigned pad28;
    PairNode3630 **backlink;
    PairNode3630 *next;
};

// ?unlinkChain@Rva009A36F0Owner@@QAEXPAVRva009A36F0Thing@@@Z
// Open BFME 2: Code/GameEngine/Source/Common/Rva009A36F0Owner.cpp.
void Rva009A36F0Owner::unlinkChain(Rva009A36F0Thing *thing)
{
    while (thing->m_queueHead)
    {
        PairNode3630 *node = *(PairNode3630 **)((char *)thing->m_queueHead + 8);
        if (node->first.next)
            node->first.next->backlink = node->first.backlink;
        *node->first.backlink = node->first.next;
        PairNode3630::Link *next = node->second.next;
        node->first.backlink = 0;
        if (next)
            next->backlink = node->second.backlink;
        *node->second.backlink = node->second.next;
        node->second.backlink = 0;
        ((Rva009A3300HashTable *)((char *)this + 0xae10))->removeKey(node->key0, node->key1);
        PairNode3630 *cursor = (PairNode3630 *)m_cursor;
        if (cursor == node)
            m_cursor = cursor->next;
        if (node->next)
            node->next->backlink = node->backlink;
        *node->backlink = node->next;
        node->backlink = 0;
        node->next = (PairNode3630 *)m_freeHead;
        m_freeHead = node;
    }
}

// Callees of UpdateSort, by their ledger names.
class Rva009A2420CollisionNode
{
public:
	unsigned int getMovementScore(bool removeAndReInsert);
};

class BfmeLinkXX
{
public:
	void bfmeDropXX();
};

// ?recycleBuckets009A2A50@Rva009A2A50Table@@QAEXXZ
// Address-qualified identity: retail moves every node from each hash bucket
// to the table's spare-node chain.  The neighboring constructor and iterator
// independently establish the 0x2B7B bucket count and +0x30 next link.

struct Rva009A2A50Node
{
	unsigned char m_pad00[0x30];
	Rva009A2A50Node *m_next;
};

class Rva009A2A50Table
{
public:
	void recycleBuckets009A2A50();

private:
	Rva009A2A50Node *m_buckets[0x2B7B];
	Rva009A2A50Node *m_spare;
};

void Rva009A2A50Table::recycleBuckets009A2A50()
{
	for (unsigned int i = 0; i < 0x2B7B; ++i)
	{
		Rva009A2A50Node *node = m_buckets[i];
		while (node != 0)
		{
			Rva009A2A50Node *next = node->m_next;
			node->m_next = m_spare;
			m_spare = node;
			node = next;
		}
		m_buckets[i] = 0;
	}
}

struct Rva009A2B80Node
{
    char m_padding00[0x30];
    Rva009A2B80Node * volatile m_next;
};

class Rva009A2B80Owner
{
public:
    void clear();

private:
    Rva009A2B80Node *m_buckets[0x493];
    Rva009A2B80Node * volatile m_freeHead;
};

void Rva009A2B80Owner::clear()
{
    for (unsigned int i = 0; i < 0x493; ++i)
    {
        Rva009A2B80Node *node = m_buckets[i];
        while (node)
        {
            Rva009A2B80Node *next = node->m_next;
            node->m_next = m_freeHead;
            m_freeHead = node;
            node = next;
        }

        m_buckets[i] = 0;
    }
}

class Rva009A3540PairOwner
{
public:
	void rva009A3960(Rva009A3540OpaqueOwner *first, Rva009A3540OpaqueOwner *second);
	void removePair(Rva009A3540OpaqueOwner *a, Rva009A3540OpaqueOwner *b);
};

struct Rva009A2FE0Sub
{
	unsigned char m_pad0[4];
	unsigned m_bfme04;
	unsigned char m_pad8[8];
	unsigned m_bfme10;
};

struct Rva009A2FE0Node
{
	Rva009A2FE0Sub *m_bfme00;
	Rva009A2FE0Sub *m_bfme04;
	unsigned char m_pad8[8];
	unsigned m_bfme10;
	unsigned char m_pad14[0x18];
	Rva009A2FE0Node **m_backSlot;
	Rva009A2FE0Node *m_next;
};

template <int N>
struct Rva009A45A0Table
{
	Rva009A2FE0Node *m_buckets[N];
	Rva009A2FE0Node *m_active;
	int m_index;
	Rva009A2FE0Node *m_cur;

	Rva009A45A0Table()
	{
		m_index = 0;
		m_cur = 0;
		memset(m_buckets, 0, sizeof(m_buckets));
		m_active = 0;
	}
};

struct Rva009A45A0Tail
{
	unsigned int m_axisCount;
	bool m_rebuild;
	bool m_bfmeBusy;

	Rva009A45A0Tail()
	{
		m_rebuild = false;
		m_bfmeBusy = false;
		m_axisCount = 3;
	}
};

// Retail 0x009A4620, 127 bytes. The list nodes
// have the existing CollisionData destructor identity at 0x009A2390.
// The two embedded table clear bodies (0x009A3200 and 0x009A4290)
// only unlink nodes and call scalar operator delete at 0x00881EB0.
// Their non-throwing release contract lets normal member destruction
// reproduce the retail EH state without artificial state manipulation.

class Rva009A4620Param
{
public:
	unsigned char m_pad00[4];
	void *m_child;
};

class Rva009A4620VMNView : public Rva009A45A0Table<0x2B7B>
{
public:
	~Rva009A4620VMNView()
	{
		((BfmeTableVMN *)this)->bfmeClearVMN();
	}
};

class Rva009A4620VDBView : public Rva009A45A0Table<0x493>
{
public:
	~Rva009A4620VDBView()
	{
		((BfmeThingVDB *)this)->bfmeClearVDB();
	}
};

// CollisionManagerImpl::UpdateSort, retail 0x009A3AD0 (1244 bytes); EA
// evidence names it (chain+direct) and WorldBuilder places it in this file.
// Each dirty data refreshes its coordinates; a moved one leaves its three
// sorted axis lists and is re-inserted by value, opening overlap pairs with
// every data whose interval it crosses, or pushed to the list fronts while a
// rebuild is pending. A small total move re-sorts the lists by insertion,
// adding and removing overlap pairs as end points cross; otherwise every pair
// is dropped, the lists are merge-sorted (0x009A2750) and swept again.
// Ported from Open-BFME-2's matched copy (0x00759600), which is byte-identical
// and was itself finished from this repo's banked draft.
//
// 0x009A2750 is the bottom-up merge sort of the three axis endpoint lists;
// UpdateSort calls it after the reinsertion pass. The body is ported from
// Open-BFME-2's matched twin at 0x007586F0 (collisionmanager_impl.cpp) and
// compiles to the full 460-byte BFME1 body with no relocations. The two
// left-run count reads go through the volatile accessor because that is what
// reproduces VC7.1's register cost; it is a codegen choice, not evidence that
// the original field was declared volatile.

class CollisionManagerImpl
{
public:
	CollisionManagerImpl();
	~CollisionManagerImpl();
	void rva009A4740();
	Rva009A2FE0Node *nextNode();
	Rva009A2FE0Node *nextNode2();
	void Update();
	void UnRegisterObject(Rva009A36F0Param *param);
	void UpdateSort();
	void rva009A2750();

	Rva009A45A0CollisionData *m_root;	// +0x00
	unsigned int m_nodeCount;	// +0x04
	Rva009A45A0CollisionData *m_dirty;	// +0x08
	Rva009A3AD0Endpoint *m_axisHeads[3];	// +0x0c
	Rva009A4620VMNView m_table;
	Rva009A4620VDBView m_table2;
	Rva009A45A0Tail m_tail;	// +0xc068

	__forceinline void addOverlap(Rva009A45A0CollisionData *a, Rva009A45A0CollisionData *b)
	{
		((Rva009A3540PairOwner *)this)->rva009A3960(
			(Rva009A3540OpaqueOwner *)a, (Rva009A3540OpaqueOwner *)b);
	}

	__forceinline void insertSorted(Rva009A45A0CollisionData *node, Rva009A3AD0Interval *axis, Rva009A3AD0Endpoint **head)
	{
		Rva009A3AD0Endpoint *cur = *head;
		Rva009A3AD0Endpoint *prev = 0;
		Rva009A45A0CollisionData *open = 0;
		Real value = axis->m_max.value;
		while (cur != 0 && !(cur->value > value))
		{
			if (cur->isMin())
			{
				cur->m_node->m_openPrev = &open;
				cur->m_node->m_openNext = open;
				if (cur->m_node->m_openNext != 0)
					cur->m_node->m_openNext->m_openPrev = &cur->m_node->m_openNext;
				open = cur->m_node;
			}
			else
			{
				if (cur->m_node->m_openNext != 0)
					cur->m_node->m_openNext->m_openPrev = cur->m_node->m_openPrev;
				*cur->m_node->m_openPrev = cur->m_node->m_openNext;
				cur->m_node->m_openPrev = 0;
			}
			prev = cur;
			cur = cur->m_next;
		}

		axis->m_max.m_prev = prev;
		axis->m_max.m_next = cur;
		if (prev != 0)
			prev->m_next = &axis->m_max;
		else
			*head = &axis->m_max;
		if (cur != 0)
			axis->m_max.m_next->m_prev = &axis->m_max;
		prev = &axis->m_max;

		if (cur != 0)
		{
			while (open != 0)
			{
				addOverlap(open, node);
				Rva009A45A0CollisionData *closed = open;
				if (closed->m_openNext != 0)
					closed->m_openNext->m_openPrev = closed->m_openPrev;
				*closed->m_openPrev = closed->m_openNext;
				closed->m_openPrev = 0;
			}
			value = axis->m_min.value;
			do
			{
				if (!(cur->value < value))
					break;
				if (cur->isMin())
					addOverlap(cur->m_node, node);
				prev = cur;
				cur = cur->m_next;
			}
			while (cur != 0);
		}

		axis->m_min.m_prev = prev;
		axis->m_min.m_next = cur;
		prev->m_next = &axis->m_min;
		if (cur != 0)
			axis->m_min.m_next->m_prev = &axis->m_min;
	}

	__forceinline void pushFront(Rva009A3AD0Endpoint *endpoint, Rva009A3AD0Endpoint **head)
	{
		endpoint->m_prev = 0;
		endpoint->m_next = *head;
		if (endpoint->m_next != 0)
			endpoint->m_next->m_prev = endpoint;
		*head = endpoint;
	}
};

void CollisionManagerImpl::UnRegisterObject(Rva009A36F0Param *param)
{
	if (param == 0)
		return;

	Rva009A36F0Thing *thing = param->slot1c();
	if (thing == 0)
		return;

	param->slot18(0);

	if (m_tail.m_bfmeBusy)
	{
		if (thing->m_10 == 0)
		{
			Rva009A36F0Thing **slot = (Rva009A36F0Thing **)&m_dirty;

			thing->m_10 = slot;

			Rva009A36F0Thing *head = *slot;
			thing->m_14 = head;
			if (head != 0)
				head->m_10 = &thing->m_14;

			*slot = thing;
		}

		thing->m_4 = 0;
		return;
	}

	((Rva009A36F0Owner *)this)->unlinkChain(thing);
	// The qualified destructor call (p->T::~T(), not p->~T()) is what keeps the
	// call direct: the unqualified spelling makes MSVC 7.1 route through the
	// scalar-deleting destructor ??_GT@@QAEPAXI@Z, which retail does not call here.
	((Rva009A45A0CollisionData *)thing)->Rva009A45A0CollisionData::~Rva009A45A0CollisionData();
	operator delete(thing);
}

void CollisionManagerImpl::UpdateSort()
{
	unsigned int totalScore = 0;
	Rva009A45A0CollisionData *node = m_dirty;
	while (node != 0)
	{
		unsigned int score = ((Rva009A2420CollisionNode *)node)->getMovementScore(true);
		if (score == 0)
		{
			node = node->m_dirtyNext;
			continue;
		}
		totalScore += score;
		((Rva009A36F0Owner *)this)->unlinkChain((Rva009A36F0Thing *)node);
		Rva009A45A0CollisionData *next = node->m_dirtyNext;
		if (node->m_source != 0)
		{
			if (node->m_endpoints[0].m_prev != 0)
			{
				unsigned int index = 0;
				do
				{
					Rva009A3AD0Endpoint *endpoint = &node->m_endpoints[index];
					if (endpoint->m_prev != 0)
						endpoint->m_prev->m_next = endpoint->m_next;
					else
						m_axisHeads[index >> 1] = endpoint->m_next;
					if (endpoint->m_next != 0)
						endpoint->m_next->m_prev = endpoint->m_prev;
					endpoint->m_prev = 0;
					endpoint->m_next = 0;
					++index;
				}
				while (index < 6);
			}

			unsigned int k = 0;
			do
			{
				if (k < m_tail.m_axisCount && !m_tail.m_rebuild)
					insertSorted(node, &node->m_intervals[k], &m_axisHeads[k]);
				else
				{
					pushFront(&node->m_intervals[k].m_min, &m_axisHeads[k]);
					pushFront(&node->m_intervals[k].m_max, &m_axisHeads[k]);
				}
				++k;
			}
			while (k < 3);

			((BfmeLinkXX *)node)->bfmeDropXX();
		}
		else
		{
			delete node;
		}
		node = next;
	}

	while (m_dirty != 0)
	{
		totalScore += ((Rva009A2420CollisionNode *)m_dirty)->getMovementScore(false);
		((BfmeLinkXX *)m_dirty)->bfmeDropXX();
	}

	if (m_root == 0)
		return;

	if (totalScore * 100 <= m_nodeCount * 100 && !m_tail.m_rebuild)
	{
		for (unsigned int k = 0; k < m_tail.m_axisCount; ++k)
		{
			Rva009A3AD0Endpoint **head = &m_axisHeads[k];
			Rva009A3AD0Endpoint *cur = (*head)->m_next;
			while (cur != 0)
			{
				if (cur->m_prev->value <= cur->value)
				{
					cur = cur->m_next;
					continue;
				}
				Rva009A3AD0Endpoint *pos = cur;
				while (pos->m_prev != 0 && pos->m_prev->value > cur->value)
				{
					Rva009A3AD0Endpoint *before = pos->m_prev;
					if (before->m_isMax && cur->isMin())
						addOverlap(before->m_node, cur->m_node);
					else if (before->isMin() && cur->m_isMax)
						((Rva009A3540PairOwner *)this)->removePair(
							(Rva009A3540OpaqueOwner *)before->m_node,
							(Rva009A3540OpaqueOwner *)cur->m_node);
					pos = pos->m_prev;
				}

				Rva009A3AD0Endpoint *next = cur->m_next;
				if (cur->m_prev != 0)
					cur->m_prev->m_next = cur->m_next;
				else
					*head = cur->m_next;
				if (cur->m_next != 0)
					cur->m_next->m_prev = cur->m_prev;
				cur->m_prev = 0;
				cur->m_next = 0;

				cur->m_prev = pos->m_prev;
				cur->m_next = pos;
				pos->m_prev = cur;
				if (cur->m_prev != 0)
					cur->m_prev->m_next = cur;
				else
					*head = cur;
				cur = next;
			}
		}
		return;
	}

	m_tail.m_rebuild = false;
	((Rva009A2A50Table *)((char *)this + 0x18))->recycleBuckets009A2A50();
	((Rva009A2B80Owner *)((char *)this + 0xAE10))->clear();
	for (Rva009A45A0CollisionData *root = m_root; root != 0; root = root->m_rootNext)
		root->m_rva009A3AD0_020 = 0;
	rva009A2750();

	for (unsigned int k = 0; k < m_tail.m_axisCount; ++k)
	{
		Rva009A45A0CollisionData *open = 0;
		for (Rva009A3AD0Endpoint *cur = m_axisHeads[k]; cur != 0; cur = cur->m_next)
		{
			if (cur->isMin())
			{
				for (Rva009A45A0CollisionData *other = open; other != 0; other = other->m_openNext)
					addOverlap(other, cur->m_node);
				cur->m_node->m_openPrev = &open;
				cur->m_node->m_openNext = open;
				if (cur->m_node->m_openNext != 0)
					cur->m_node->m_openNext->m_openPrev = &cur->m_node->m_openNext;
				open = cur->m_node;
			}
			else
			{
				if (cur->m_node->m_openNext != 0)
					cur->m_node->m_openNext->m_openPrev = cur->m_node->m_openPrev;
				*cur->m_node->m_openPrev = cur->m_node->m_openNext;
				cur->m_node->m_openPrev = 0;
			}
		}
	}
}

// Bottom-up merge sort of one axis's endpoint list. The BFME 1 body at
// 0x009A2750 (460 bytes) and the BFME 2 twin at 0x007586F0 are identical; the
// donor's UpdateSort caller and WorldBuilder's 0x01802EC0 copy establish the
// purpose and layout, while the original method name stays unknown. The two
// left-run count reads use the volatile-qualified accessor to reproduce VC7.1
// register costs; this is a codegen choice, not evidence that the field was
// declared volatile.
struct SortList
{
	Rva009A3AD0Endpoint *head;
	Rva009A3AD0Endpoint *tail;
	unsigned int count;
	unsigned int getCount() const volatile { return count; }
};
typedef Rva009A3AD0Endpoint Endpoint;

void CollisionManagerImpl::rva009A2750()
{
	for (unsigned int k = 0; k < m_tail.m_axisCount; k++)
	{
		SortList lists[4];
		lists[1].count = 0;
		lists[0].count = 0;
		lists[0].head = 0;
		int i = 0;
		Endpoint *cur = m_axisHeads[k];
		while (cur)
		{
			Endpoint *next = cur->m_next;
			cur->m_next = lists[i].head;
			lists[i].head = cur;
			lists[i].count++;
			i ^= 1;
			cur = next;
		}
		int src = 0;
		unsigned int runLen = 1;
		while (lists[src + 1].count != 0)
		{
			SortList *A = &lists[src];
			SortList *B = &lists[src + 1];

			int out = src ^ 2;
			lists[out + 1].count = 0;
			lists[out].count = 0;
			while (A->getCount() != 0)
			{
				unsigned int b = runLen;
				unsigned int a = runLen;
				SortList *o = &lists[out];
				for (;;)
				{
					SortList *from;
					if (a != 0 && A->getCount() != 0)
					{
						if (b != 0 && B->count != 0 && A->head->value > B->head->value)
						{
							from = B;
							b--;
						}
						else
						{
							from = A;
							a--;
						}
					}
					else if (b != 0 && B->count != 0)
					{
						from = B;
						b--;
					}
					else
						break;
					from->count--;
					Endpoint *e = from->head;
					from->head = e->m_next;
					if (o->count == 0)
					{
						o->head = e;
						o->tail = e;
					}
					else
					{
						o->tail->m_next = e;
						o->tail = e;
					}
					o->count++;
				}
				out ^= 1;
			}
			runLen <<= 1;
			src ^= 2;
		}
		if (lists[src].count > 1)
			lists[src].tail->m_next = 0;
		m_axisHeads[k] = lists[src].head;
		m_axisHeads[k]->m_prev = 0;
		for (Endpoint *p = m_axisHeads[k]; p->m_next != 0; p = p->m_next)
			p->m_next->m_prev = p;
	}
}

// Structural BFME recovery, retail 0x009A2960 (29 bytes).

class Rva009A2960
{
public:
	void markState();
	void markState3();

private:
	unsigned char m_unmodelled_000[0xC068];
	unsigned m_state;
	unsigned char m_flag;
};

void Rva009A2960::markState()
{
	if (m_state != 2)
	{
		m_state = 2;
		m_flag = 1;
	}
}

void Rva009A2960::markState3()
{
	if (m_state != 3)
	{
		m_state = 3;
		m_flag = 1;
	}
}

struct Rva009A2A20Table {
	int m_slots[0x2b7b];
	int m_count;
	int m_first;
	int m_last;
	Rva009A2A20Table();
	void restartAt9A2A90();
};
Rva009A2A20Table::Rva009A2A20Table()
{
	m_first = 0;
	m_last = 0;
	memset(m_slots, 0, sizeof(m_slots));
	m_count = 0;
}

void Rva009A2A20Table::restartAt9A2A90()
{
	int current = m_slots[0];
	m_first = 0;
	m_last = current;
}

// ?nextNode@Rva009A2AB0Iter@@QAEPAURva009A2AB0Node@@XZ
struct Rva009A2AB0Node { char m_pad[0x30]; Rva009A2AB0Node* m_next; };
struct Rva009A2AB0Iter {
	Rva009A2AB0Node* m_buckets[0x2B7C];
	int m_index;
	Rva009A2AB0Node* m_cur;
	Rva009A2AB0Node* nextNode();
};
Rva009A2AB0Node* Rva009A2AB0Iter::nextNode()
{
	while (!m_cur) {
		int i = m_index + 1;
		if (i == 0x2B7B)
			return 0;
		m_index = i;
		m_cur = m_buckets[i];
	}
	Rva009A2AB0Node* n = m_cur;
	m_cur = n->m_next;
	return n;
}

struct Rva009A2B50Table {
	int m_slots[0x493];
	int m_count;
	int m_first;
	int m_last;
	Rva009A2B50Table();
	void restartAt9A2BC0();
};
Rva009A2B50Table::Rva009A2B50Table()
{
	m_first = 0;
	m_last = 0;
	memset(m_slots, 0, sizeof(m_slots));
	m_count = 0;
}

void Rva009A2B50Table::restartAt9A2BC0()
{
	int current = m_slots[0];
	m_first = 0;
	m_last = current;
}

// ?nextNode@Rva009A2BE0Iter@@QAEPAURva009A2BE0Node@@XZ
struct Rva009A2BE0Node { char m_pad[0x30]; Rva009A2BE0Node* m_next; };
struct Rva009A2BE0Iter {
	Rva009A2BE0Node* m_buckets[0x494];
	int m_index;
	Rva009A2BE0Node* m_cur;
	Rva009A2BE0Node* nextNode();
};
Rva009A2BE0Node* Rva009A2BE0Iter::nextNode()
{
	while (!m_cur) {
		int i = m_index + 1;
		if (i == 0x493)
			return 0;
		m_index = i;
		m_cur = m_buckets[i];
	}
	Rva009A2BE0Node* n = m_cur;
	m_cur = n->m_next;
	return n;
}

// ?releaseNode@Rva009A2C30Table@@QAEXPAURva009A2C30Node@@@Z
struct Rva009A2C30Node { char m_pad[0x2c]; Rva009A2C30Node** m_prevLink; Rva009A2C30Node* m_next; };
struct Rva009A2C30Table {
	char m_pad[0x124c];
	Rva009A2C30Node* m_free;
	int m_1250;
	Rva009A2C30Node* m_cur;
	void releaseNode(Rva009A2C30Node* n);
};
void Rva009A2C30Table::releaseNode(Rva009A2C30Node* node)
{
	Rva009A2C30Node* cur = m_cur;
	if (cur == node)
		m_cur = cur->m_next;
	if (node->m_next)
		node->m_next->m_prevLink = node->m_prevLink;
	*node->m_prevLink = node->m_next;
	node->m_prevLink = 0;
	node->m_next = m_free;
	m_free = node;
}

//
// Retail 0x009A2CD0 / 0x009A4090 are byte-identical stdcall list-teardown
// walks: while the head is non-null, fetch the next link at +0x30, free the
// head through operator delete (0x00881EB0), and advance. The void __stdcall
// spelling is what emits the `ret 4` tail (the cdecl/free-function form
// emits a bare `ret`); the while-loop spelling is what emits retail's
// `test esi,esi / mov eax,esi / jne +0x10` latch instead of an early-out.
// IDENTITY IS NOT RECOVERED: the node layout keeps its address token and
// both twins land under distinct opaque owners (one-identity rule).
void __cdecl operator delete(void *) throw();

struct Rva009A2CD0Node
{
	char m_pad[0x30];
	void *m_next;
};

class Rva009A2CD0Owner
{
public:
	static void __stdcall Rva009A2CD0Walk(void *head);
};

void __stdcall Rva009A2CD0Owner::Rva009A2CD0Walk(void *head)
{
	void *cur = head;
	while (cur != 0)
	{
		void *next = ((Rva009A2CD0Node *)cur)->m_next;
		operator delete(cur);
		cur = next;
	}
}

struct Rva009A4090Node
{
	char m_pad[0x30];
	void *m_next;
};

class Rva009A4090Owner
{
public:
	static void __stdcall Rva009A4090Walk(void *head);
};

void __stdcall Rva009A4090Owner::Rva009A4090Walk(void *head)
{
	void *cur = head;
	while (cur != 0)
	{
		void *next = ((Rva009A4090Node *)cur)->m_next;
		operator delete(cur);
		cur = next;
	}
}

// ?find@Rva009A3250Table@@QAEPAURva009A3250Node@@PAURva009A3250Key@@@Z
// Address-derived hash-bucket lookup: hash = ((key->m_8 << 16) + key->m_c) %
// 0x2B7B, walk the chain at bucket[hash] via m_30, matching on (m_8, m_c).
struct Rva009A3250Node
{
	unsigned char m_pad0[8];
	unsigned m_8;
	unsigned m_c;
	unsigned char m_pad10[0x30 - 0x10];
	Rva009A3250Node* m_30;
};

struct Rva009A3250Key
{
	unsigned char m_pad0[8];
	unsigned m_8;
	unsigned m_c;
};

struct Rva009A3250Table
{
	Rva009A3250Node* m_buckets[0x2b7b];

	Rva009A3250Node* find(Rva009A3250Key* key);
};

Rva009A3250Node* Rva009A3250Table::find(Rva009A3250Key* key)
{
	unsigned h = ((key->m_8 << 16) + key->m_c) % 0x2b7b;

	Rva009A3250Node* node = m_buckets[h];
	while (node)
	{
		if (node->m_8 == key->m_8 && node->m_c == key->m_c)
			return node;
		node = node->m_30;
	}
	return 0;
}

// ?insertNode@Rva009A3290Owner@@QAEPAXPBX@Z
#pragma intrinsic(memcpy)

struct Rva009A3290Node
{
	int m_data[11];
	void **m_back;
	Rva009A3290Node *m_next;
};

struct Rva009A3290Owner
{
	Rva009A3290Node *m_buckets[0x2B7B];
	Rva009A3290Node *m_freeHead;

	void *insertNode( const void *src );
};

void *Rva009A3290Owner::insertNode( const void *src )
{
	Rva009A3290Node *node;
	if( m_freeHead )
	{
		node = m_freeHead;
		m_freeHead = node->m_next;
	}
	else
	{
		node = (Rva009A3290Node *)operator new( 0x34 );
	}
	memcpy( node, src, 0x2C );
	unsigned int h = ( *(const unsigned int *)( (const char *)src + 8 ) << 16 )
		+ *(const unsigned int *)( (const char *)src + 0xC );
	unsigned int index = h % 0x2B7B;
	Rva009A3290Node **bucket = &m_buckets[ index ];
	node->m_back = (void **)bucket;
	Rva009A3290Node *old = *bucket;
	node->m_next = old;
	if( old )
		old->m_back = (void **)&node->m_next;
	*bucket = node;
	return node;
}

// Address-derived identity: a two-key decrement/removal operation. The owning
// class is unknown; the verified layout is represented by explicit offsets.
// rva009A3960 is the matching two-key add (Open-BFME-2 0x00759490, a
// byte-identical body there; WorldBuilder places both in collisionmanager_impl).

void *__cdecl operator new(unsigned int bytes);

struct Rva009A3540PairNode
{
    struct Link
    {
        Link **backlink;
        Link *next;

    };

    unsigned char pad00[8];
    unsigned int key0;
    unsigned int key1;
    unsigned int counter;
    Link link14;
    unsigned int pad1c;
    Link link20;
    unsigned char pad28[8];
    Rva009A3540PairNode *next;
};

struct Rva009A3540OpaqueOwner
{
    unsigned char pad00[0x18];
    Rva009A3540PairNode *buckets[0x2b7b];
};

void Rva009A3540PairOwner::removePair(Rva009A3540OpaqueOwner *a,
                                      Rva009A3540OpaqueOwner *b)
{
    unsigned int aGroup = *(unsigned int *)((char *)a + 0xa0);
    if (aGroup != 0 &&
        aGroup == *(unsigned int *)((char *)b + 0xa0))
        return;

    if (*(unsigned int *)((char *)a + 0x9c) >
        *(unsigned int *)((char *)b + 0x9c))
    {
        Rva009A3540OpaqueOwner *swap = a;
        a = b;
        b = swap;
    }
    unsigned int aId = *(unsigned int *)((char *)a + 0x9c);
    unsigned int bId = *(unsigned int *)((char *)b + 0x9c);

    unsigned int hash = (aId << 16) + bId;
    unsigned int bucket = hash % 0x2b7b;
    Rva009A3540PairNode *node = ((Rva009A3540PairNode **)((char *)this + 0x18))[bucket];
    while (node != 0 && (node->key0 != aId || node->key1 != bId))
        node = *(Rva009A3540PairNode **)((char *)node + 0x30);
    if (node == 0)
        return;

    if (node->counter == *(unsigned int *)((char *)this + 0xc068))
    {
        unsigned char keyRecord[44];
        *(unsigned int *)(keyRecord + 8) = aId;
        *(unsigned int *)(keyRecord + 0xc) = bId;
        ((Rva009A3300HashTable *)((char *)this + 0xae10))->remove(
            (Rva009A3300Node *)keyRecord);
    }

    --node->counter;
    if (node->counter != 0)
        return;

    if (node->link14.next)
        node->link14.next->backlink = node->link14.backlink;
    *node->link14.backlink = node->link14.next;
    // Capture the second link before clearing the first, as in retail.
    Rva009A3540PairNode::Link *next = node->link20.next;
    node->link14.backlink = 0;
    if (next)
        next->backlink = node->link20.backlink;
    *node->link20.backlink = node->link20.next;
    node->link20.backlink = 0;
    ((BfmeListZT *)((char *)this + 0x18))->bfmeFreeZT((BfmeNodeZT *)node);
}

// Retail 0x009A3960 (363 bytes): find the pair node for (a, b) or take one
// from the free list at +0xae04 (operator new(0x34) when empty), link it into
// its bucket and onto both owners' lists at +0x20; an existing node's counter
// is bumped and, on reaching the limit at +0xc068, the pair is queued in the
// table at +0xae10. The no-op conditionals are the shape that reproduces
// retail's register choice (as in Open-BFME-2's matched copy).
void Rva009A3540PairOwner::rva009A3960(Rva009A3540OpaqueOwner *a,
                                       Rva009A3540OpaqueOwner *b)
{
    unsigned int aGroup = (1 ? (*(unsigned int *)((char *)a + 0xa0))
                             : (*(unsigned int *)((char *)a + 0xa0)));
    if (aGroup != 0 &&
        aGroup == *(unsigned int *)((char *)b + 0xa0))
        return;

    if (*(unsigned int *)((char *)a + 0x9c) >
        *(unsigned int *)((char *)b + 0x9c))
    {
        Rva009A3540OpaqueOwner *swap = a;
        a = b;
        b = swap;
    }

    unsigned int aId = *(unsigned int *)((char *)a + 0x9c);
    unsigned int bId = *(unsigned int *)((char *)b + 0x9c);
    unsigned int bucket = ((aId << 16) + bId) % 0x2b7b;

    unsigned char buf[44];
    *(unsigned int *)(buf + 8) = aId;
    *(unsigned int *)(buf + 0xc) = bId;
    Rva009A3540PairNode *node =
        ((Rva009A3540PairNode **)((char *)this + 0x18))[(bucket ? bucket : bucket)];
    while (node != 0 && (node->key0 != aId || node->key1 != bId))
        node = *(Rva009A3540PairNode **)((char *)node + 0x30);
    if (node == 0)
    {
        *(unsigned int *)(buf + 0x10) = 1;
        *(Rva009A3540OpaqueOwner **)buf = a;
        *(Rva009A3540OpaqueOwner **)(buf + 4) = b;

        Rva009A3540PairNode *fresh = *(Rva009A3540PairNode **)((char *)this + 0xae04);
        if (fresh != 0)
            *(Rva009A3540PairNode **)((char *)this + 0xae04) =
                *(Rva009A3540PairNode **)((char *)fresh + 0x30);
        else
            fresh = (Rva009A3540PairNode *)operator new(0x34);

        memcpy(fresh, buf, 0x2c);

        Rva009A3540PairNode **slot =
            &((Rva009A3540PairNode **)((char *)this + 0x18))[(bucket ? bucket : bucket)];
        *(Rva009A3540PairNode ***)((char *)fresh + 0x2c) = slot;

        Rva009A3540PairNode *old = *slot;
        fresh->next = old;
        if (old != 0)
            *(Rva009A3540PairNode ***)((char *)old + 0x2c) = &fresh->next;
        *slot = fresh;

        Rva009A3540PairNode::Link **headA =
            (Rva009A3540PairNode::Link **)((char *)a + 0x20);
        fresh->link14.backlink = headA;
        Rva009A3540PairNode::Link *oldA = *headA;
        fresh->link14.next = oldA;
        if (oldA != 0)
            oldA->backlink = &fresh->link14.next;
        *headA = &fresh->link14;

        Rva009A3540PairNode::Link **headB =
            (Rva009A3540PairNode::Link **)((char *)b + 0x20);
        fresh->link20.backlink = headB;
        Rva009A3540PairNode::Link *oldB = *headB;
        fresh->link20.next = oldB;
        if (oldB != 0)
            oldB->backlink = &fresh->link20.next;
        *headB = &fresh->link20;

        *(Rva009A3540PairNode **)((char *)fresh + 0x28) = fresh;
        fresh->pad1c = (unsigned int)fresh;
        return;
    }

    unsigned int count = ++node->counter;
    if (count != *(unsigned int *)((char *)this + 0xc068))
        return;

    *(unsigned int *)(buf + 0x10) = 0;
    *(unsigned int *)(buf + 0xc) = bId;
    *(Rva009A3540OpaqueOwner **)buf = a;
    *(Rva009A3540OpaqueOwner **)(buf + 4) = b;
    *(unsigned int *)(buf + 8) = aId;
    ((Rva009A3770HashTable *)((char *)this + 0xae10))->insert((Rva009A3770Node *)buf);
}

// The retail body conditionally frees its receiver without changing fields.
class Rva009A3860Owner
{
public:
	Rva009A3860Owner *destroyAt9A3860(unsigned int flags);
};

Rva009A3860Owner *Rva009A3860Owner::destroyAt9A3860(unsigned int flags)
{
	if (flags & 1)
		::operator delete(this);
	return this;
}

// The owning tree is unknown, so the comparator keeps this address token.
#include <map>

class State;

typedef _STL::pair<const unsigned int, State *> Rva009A38E0Value;

struct Rva009A38E0Less
{
	bool operator()(const unsigned int &left, const unsigned int &right) const
	{
		return left < right;
	}
};

typedef _STL::_Rb_tree<unsigned int, Rva009A38E0Value,
	_STL::_Select1st<Rva009A38E0Value>, Rva009A38E0Less,
	_STL::allocator<Rva009A38E0Value> > Rva009A38E0Tree;

template Rva009A38E0Tree::iterator
Rva009A38E0Tree::find<unsigned int>(const unsigned int &);

class Rva009A3FF0Tree : public Rva009A38E0Tree
{
public:
	iterator findAt9A3FF0(const unsigned int &id);
};

Rva009A3FF0Tree::iterator Rva009A3FF0Tree::findAt9A3FF0(const unsigned int &id)
{
	return find(id);
}

// Retail RVA009A3880 is 35 bytes through RET4 at +0x20, bounded by INT3.
// The first call, RVA009A3440, takes an ignored reference and one dword,
// stores the dword at this+0, returns this in EAX, and ends in RET8.
// Neither address proves an allocator/node template specialization.
// Keep address-derived ABI views; native allocator<Rva009A3880Node>
// supplies the separately named retail pool allocation of 0x18 bytes.
// An explicit empty constructor preserves the uninitialized empty-object
// temporary; aggregate value initialization would add a zero-byte store.
#include <memory>
struct Rva009A3880Allocator { Rva009A3880Allocator() {} };
class Rva009A3440Proxy {
protected:
    unsigned m_value;
public:
    // Retail keeps this constructor out of line at 0x009A3440.
    __declspec(noinline) Rva009A3440Proxy(const Rva009A3880Allocator &, unsigned value) { m_value = value; }
};
struct Rva009A3880Node { unsigned char bytes[0x18]; };
class Rva009A3880Owner : public Rva009A3440Proxy {
public:
    Rva009A3880Owner(const Rva009A3880Allocator &);
};
Rva009A3880Owner::Rva009A3880Owner(const Rva009A3880Allocator &)
    : Rva009A3440Proxy(Rva009A3880Allocator(), 0)
{
    m_value = (unsigned)_STL::allocator<Rva009A3880Node>().allocate(1);
}

#include "../../Include/Lib/Coord3D.h"

struct Rva009A30B0Object;

// Virtual interface at the contact data's +4 source pointer. Slot roles follow
// the donor's ABI evidence: primaryObject is slot 0x0C; the test at 0x20 and
// the response at 0x24 are three-argument callbacks (RET 12). The location and
// normal belong to the outer callback, not to the getter.
struct Rva009A30B0Source
{
	virtual void slot00() = 0;
	virtual void slot04() = 0;
	virtual void slot08() = 0;
	virtual Rva009A30B0Object *primaryObject() const = 0;
	virtual void slot10() = 0;
	virtual void slot14() = 0;
	virtual void slot18() = 0;
	virtual void slot1C() = 0;
	virtual bool test(const Rva009A30B0Object *, const Coord3D &, const Coord3D &) const = 0;
	virtual void respond(Rva009A30B0Object *, const Coord3D &, const Coord3D &) = 0;
};

struct Rva009A30B0Data
{
	void *m_owner;				// +0x00
	Rva009A30B0Source *m_source;		// +0x04
	unsigned char m_pad8[8];
	unsigned m_bfme10;
};

struct Rva009A30B0Node
{
	Rva009A30B0Data *first;			// +0x00
	Rva009A30B0Data *second;		// +0x04
	unsigned int key0;			// +0x08
	unsigned int key1;			// +0x0C
	unsigned int state;			// +0x10
	Coord3D point;				// +0x14
	Coord3D normal;				// +0x20
	Rva009A30B0Node **back;			// +0x2C
	Rva009A30B0Node *next;			// +0x30
};

struct Rva009A30B0ReverseNormal
{
	Coord3D value;
	Rva009A30B0ReverseNormal(const Coord3D &normal)
	{
		value.x = normal.x;
		value.y = normal.y;
		value.z = normal.z;
		value.x = -value.x;
		value.y = -value.y;
		value.z = -value.z;
	}
	operator const Coord3D &() const { return value; }
};

class BfmeThingCGD
{
public:
	void bfmeOneCGD();
	void bfmeTwoCGD();
	void *m_bfmeFirst;
	unsigned char m_bfmeGap[0xae10 - 4];
	Rva009A30B0Node *m_buckets[0x493];
	Rva009A30B0Node *m_active;
	int m_index;
	Rva009A30B0Node *m_cur;
	unsigned char m_bfmeGap1[0xc06d - 0xc068];
	bool m_bfmeBusy;
};

// Walk the 0x493-slot table at this+0xAE10 from the cursor at this+0xC064 and
// move every node whose two sub-objects are both flagged at sub+0x04 out of its
// bucket chain and onto the second list at this+0xC05C. Identity is proven by
// the matched caller CollisionManagerImpl::Update (0x009A4A30, call at +0x0F); see
// targets/game/reverse/identity_evidence/009a2fe0-bfmeOneCGD.md.
void BfmeThingCGD::bfmeOneCGD()
{
	Rva009A30B0Node *nil = 0;
	Rva009A30B0Node **curp = &m_cur;

	m_index = 0;
	m_cur = m_buckets[0];
	for (;;)
	{
		while (m_cur == nil)
		{
			int i = m_index + 1;

			if (i == 0x493)
				return;
			m_index = i;
			m_cur = m_buckets[i];
		}

		Rva009A30B0Node *n = m_cur;

		m_cur = m_cur->next;
		if (n == nil)
			return;

		if (n->first->m_bfme10 == 0 && n->second->m_bfme10 == 0)
			continue;

		if (n->first->m_source == 0 || n->second->m_source == 0)
		{
			if (*curp == n)
				*curp = (*curp)->next;
			if (n->next != nil)
				n->next->back = n->back;
			*n->back = n->next;
			n->back = (Rva009A30B0Node **)nil;
			n->next = m_active;
			m_active = n;
		}
		else
		{
			n->state = 0;
		}
	}
}

void CollisionManagerImpl::Update()
{
	if (m_root != 0)
	{
		m_tail.m_bfmeBusy = true;
		((BfmeThingCGD *)this)->bfmeOneCGD();
		UpdateSort();
		((BfmeThingCGD *)this)->bfmeTwoCGD();
		m_tail.m_bfmeBusy = false;
	}
}

void BfmeThingCGD::bfmeTwoCGD()
{
	m_index = 0;
	m_cur = m_buckets[0];
	for (;;)
	{
		while (m_cur == 0)
		{
			int i = m_index + 1;
			if (i == 0x493)
				return;
			m_index = i;
			m_cur = m_buckets[i];
		}
		Rva009A30B0Node *node = m_cur;
		m_cur = m_cur->next;
		if (node == 0)
			return;
		if (node->first->m_source == 0 || node->second->m_source == 0)
			continue;
		if (node->state == 0)
			node->state = node->first->m_source->test(
				node->second->m_source->primaryObject(), node->point, node->normal) ? 1 : 2;
		if (node->state == 2)
			continue;
		node->first->m_source->respond(
			node->second->m_source->primaryObject(), node->point, node->normal);
		if (node->first->m_source == 0 || node->second->m_source == 0)
			continue;
		node->second->m_source->respond(node->first->m_source->primaryObject(),
			node->point, Rva009A30B0ReverseNormal(node->normal));
	}
}

typedef char CheckCollisionManagerImplSize[sizeof(CollisionManagerImpl) == 0xC070 ? 1 : -1];

CollisionManagerImpl::CollisionManagerImpl() : m_root(0), m_nodeCount(0), m_dirty(0)
{
	m_axisHeads[0] = 0;
	m_axisHeads[1] = 0;
	m_axisHeads[2] = 0;
}

CollisionManagerImpl::~CollisionManagerImpl()
{
	while (m_root != 0)
	{
		Rva009A4620Param *param = (Rva009A4620Param *)m_root;
		if (param->m_child != 0)
			UnRegisterObject((Rva009A36F0Param *)param->m_child);

		Rva009A45A0CollisionData *root = m_root;
		if (root != 0)
			delete root;
	}
}

// WorldBuilder logs collisionmanager_stat when counting the two tables.
typedef _STL::map<Rva009A2FE0Sub *, unsigned int> Rva0075A1A0Counts;

// ?CollisionManagerImpl::nextNode absent-from-retail (inlined into rva009A4740, no standalone retail body)
inline Rva009A2FE0Node *CollisionManagerImpl::nextNode()
{
	while (m_table2.m_cur == 0)
	{
		int i = m_table2.m_index + 1;

		if (i == 0x493)
			return 0;
		m_table2.m_index = i;
		m_table2.m_cur = m_table2.m_buckets[i];
	}
	Rva009A2FE0Node *n = m_table2.m_cur;
	m_table2.m_cur = m_table2.m_cur->m_next;
	return n;
}

// ?CollisionManagerImpl::nextNode2 absent-from-retail (inlined into rva009A4740; no standalone retail body)
inline Rva009A2FE0Node *CollisionManagerImpl::nextNode2()
{
	while (m_table.m_cur == 0)
	{
		int i = m_table.m_index + 1;

		if (i == 0x2b7b)
			return 0;
		m_table.m_index = i;
		m_table.m_cur = m_table.m_buckets[i];
	}
	Rva009A2FE0Node *n = m_table.m_cur;
	m_table.m_cur = m_table.m_cur->m_next;
	return n;
}

static inline void rva009A4740Count(Rva0075A1A0Counts &counts, Rva009A2FE0Sub *const &key)
{
	Rva0075A1A0Counts::iterator it = counts.find(key);
	if (it == counts.end())
		counts[key] = 1;
	else
		++(*it).second;
}

static inline unsigned int rva009A4740Max(Rva0075A1A0Counts &counts)
{
	unsigned int most = 0;
	for (Rva0075A1A0Counts::iterator it = counts.begin(); it != counts.end(); ++it)
		if ((*it).second > most)
			most = (*it).second;
	return most;
}

void CollisionManagerImpl::rva009A4740()
{
	Rva0075A1A0Counts counts;
	Rva009A2FE0Node *n;

	m_table2.m_index = 0;
	m_table2.m_cur = m_table2.m_buckets[0];
	while ((n = nextNode()) != 0)
	{
		rva009A4740Count(counts, n->m_bfme00);
		rva009A4740Count(counts, n->m_bfme04);
	}
	{
		unsigned int most = 0;
		for (Rva0075A1A0Counts::iterator it = counts.begin(); it != counts.end(); ++it)
			if ((*it).second > most)
				most = (*it).second;
	}
	counts.clear();

	m_table.m_index = 0;
	m_table.m_cur = m_table.m_buckets[0];
	while ((n = nextNode2()) != 0)
	{
		rva009A4740Count(counts, n->m_bfme00);
		rva009A4740Count(counts, n->m_bfme04);
	}
	rva009A4740Max(counts);
}

class BfmeFlagTarget;

class BfmeSinkC
{
public:
	void bfmeAccept(BfmeFlagTarget *target);
};

// The implementation writes its own version through the same Xfer slot.
__declspec(noinline) void BfmeSinkC::bfmeAccept(BfmeFlagTarget *target)
{
	Xfer::Version version;
	version.data[0] = 1;
	version.data[1] = 1;
	*reinterpret_cast<Xfer *>(target) == version;
}

inline void Rva009A3300HashTable::remove(Rva009A3300Node *entry)
{
	unsigned int key0 = entry->m_key0;
	unsigned int key1 = entry->m_key1;
	unsigned int hash = (key0 << 16) + key1;
	Rva009A3300Link *node = m_buckets[hash % 0x493];

	while (node != 0 &&
		(node->m_key0 != key0 || node->m_key1 != key1))
		node = node->m_next;
	if (node == 0)
		return;

	Rva009A3300Link *cursor = m_cursor;
	if (cursor == node)
		m_cursor = cursor->m_next;
	if (node->m_next != 0)
		node->m_next->m_backlink = node->m_backlink;
	*node->m_backlink = node->m_next;
	node->m_backlink = 0;
	node->m_next = m_freeHead;
	m_freeHead = node;
}

// Retail 0x009A2F40:30B and 0x009A2F60:12B; separate entries with INT3 padding.
// The former generated 44B extent fused these two bodies and two padding bytes.
class Rva009A2F40
{
public:
 unsigned int m_00, m_04;
 int m_a, m_b; // Existing banked names; retail offsets +0x08 and +0x0C.
 unsigned char method(const Rva009A2F40 *other);
 unsigned int method_009A2F60() const;
};
unsigned char Rva009A2F40::method(const Rva009A2F40 *other)
{
 if (m_a == other->m_a && m_b == other->m_b) return 1;
 return 0;
}
unsigned int Rva009A2F40::method_009A2F60() const
{
 return ((unsigned int)m_a << 16) + (unsigned int)m_b;
}

// Retail 0x009A2F70:30B and 0x009A2F90:12B; separate entries with INT3 padding.
// The former generated 44B extent fused these two bodies and two padding bytes.
class Rva009A2F70
{
public:
 unsigned int m_00, m_04;
 int m_a, m_b; // Existing banked names; retail offsets +0x08 and +0x0C.
 unsigned char method(const Rva009A2F70 *other);
 unsigned int method_009A2F90() const;
};
unsigned char Rva009A2F70::method(const Rva009A2F70 *other)
{
 if (m_a == other->m_a && m_b == other->m_b) return 1;
 return 0;
}
unsigned int Rva009A2F70::method_009A2F90() const
{
 return ((unsigned int)m_a << 16) + (unsigned int)m_b;
}
