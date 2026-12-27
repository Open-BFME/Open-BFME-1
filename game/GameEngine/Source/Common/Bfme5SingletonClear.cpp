// The stand-in callee has no body of its own: the ledger pins the name to the
// address its call was byte-matched against, so the call must reach the body
// defined there.  A TU-local alias onto the row at that address (its ?j_ ILT
// stub where the address holds one, which is the spelling retail's REL32
// encodes) adds no code; tools/alias_guard.py judges each pair `ok`.
// A vector clear that hands every element to a singleton before emptying, and
// one that swaps its vector aside first.
//
// The singleton pointer is loaded once ahead of the loop and reloaded after
// each call, so the test at the top of the loop is a real source guard rather
// than a hoisted one: the callee can replace it. The span is recomputed on
// every pass, which makes it the condition of a for loop, and the unsigned
// compares make the index unsigned.
//
// In the second, the two inlined halves of the swap have to go through a
// helper taking references. Written as three statements in the body of the
// swap they come out in a different order: MSVC pulls the second pair's load
// of the other vector ahead of the first pair's second store.

// Retail calls the CRT memmove import (IAT slot VA 0x0135945C), as the
// matched STLport copy helpers do.
extern "C" __declspec(dllimport) void *__cdecl memmove(void *destination, const void *source, unsigned int bytes);

class BfmeItemH
{
public:
	int m_bfmePad[2];					// +0x00
	int m_bfmeHandle;					// +0x08
};

// The singleton at 0x012F706C is retail's ?g_bfmeGameCW@@3PAVBfmeGameCW@@A
// (dir32_addresses.csv); only the member bfmeRemove is pinned under the local
// view's name, so the global carries its real type and the view is applied at
// the call.
class BfmeGameCW;

extern "C" void __identifier("?bfmeDrop@BfmeSinkAM@@QAEXH@Z")() throw(...);
class BfmeSingletonH
{
public:
	__forceinline void bfmeRemove(int handle)
	{
		union { void (*symbol)(); void (BfmeSingletonH::*member)(int); } call;
		call.symbol = &__identifier("?bfmeDrop@BfmeSinkAM@@QAEXH@Z");
		(this->*call.member)(handle);
	} // retail thunk 0x00010FFA -> 0x003C6D40
};

// Retail 0x012F706C is ?TheLivingWorldManager@@3PAVLivingWorldManager@@A (data_rows.csv,
// LivingWorld/LivingWorldManager.cpp); g_bfmeGameCW was only a pin.
class LivingWorldManager;
extern LivingWorldManager *TheLivingWorldManager;
#define g_bfmeGameCW ( *(BfmeGameCW **)&TheLivingWorldManager )

inline BfmeItemH **bfmeCopyItems(BfmeItemH **destination, BfmeItemH **first, BfmeItemH **last)
{
	if (first == last)
		return destination;

	int bytes = (char *)last - (char *)first;

	return (BfmeItemH **)((char *)memmove(destination, first, bytes) + bytes);
}

class BfmeVecH
{
public:
	unsigned int bfmeSize(void) const
	{
		return (unsigned int)(m_bfmeFinish - m_bfmeStart);
	}

	BfmeItemH *bfmeAt(unsigned int index) const
	{
		return m_bfmeStart[index];
	}

	void bfmeErase(BfmeItemH **first, BfmeItemH **last)
	{
		m_bfmeFinish = bfmeCopyItems(first, last, m_bfmeFinish);
	}

	void bfmeClear(void)
	{
		bfmeErase(m_bfmeStart, m_bfmeFinish);
	}

	BfmeItemH **m_bfmeStart;				// +0x00
	BfmeItemH **m_bfmeFinish;				// +0x04
	BfmeItemH **m_bfmeEnd;					// +0x08
};

class Gen_003C0DB0
{
public:
	void bfmeClear(void);

private:
	int m_bfmeHead[14];					// +0x00
	BfmeVecH m_bfmeVector;					// +0x38
};

// ?bfmeClear@Gen_003C0DB0@@QAEXXZ
void Gen_003C0DB0::bfmeClear(void)
{
	for (unsigned int index = 0; index < m_bfmeVector.bfmeSize(); ++index)
	{
		if (g_bfmeGameCW)
			reinterpret_cast<BfmeSingletonH *>(g_bfmeGameCW)->bfmeRemove(
				m_bfmeVector.bfmeAt(index)->m_bfmeHandle);
	}

	m_bfmeVector.bfmeClear();
}

class BfmeOwnedI
{
public:
	virtual ~BfmeOwnedI(void);				// slot +0x00
};

extern "C" void __identifier("??$swap@V?$_STLP_alloc_proxy@PAU?$_List_node@UGen_t_003be750_p12cd@@@_STL@@U12@V?$allocator@U?$_List_node@UGen_t_003be750_p12cd@@@_STL@@@2@@_STL@@@_STL@@YAXAAV?$_STLP_alloc_proxy@PAU?$_List_node@UGen_t_003be750_p12cd@@@_STL@@U12@V?$allocator@U?$_List_node@UGen_t_003be750_p12cd@@@_STL@@@2@@0@0@Z")() throw(...);
static __forceinline void __cdecl bfmeSwapEnds(BfmeOwnedI ***left, BfmeOwnedI ***right)
{
    typedef void (__cdecl *Function)(BfmeOwnedI ***, BfmeOwnedI ***);
    reinterpret_cast<Function>(&__identifier("??$swap@V?$_STLP_alloc_proxy@PAU?$_List_node@UGen_t_003be750_p12cd@@@_STL@@U12@V?$allocator@U?$_List_node@UGen_t_003be750_p12cd@@@_STL@@@2@@_STL@@@_STL@@YAXAAV?$_STLP_alloc_proxy@PAU?$_List_node@UGen_t_003be750_p12cd@@@_STL@@U12@V?$allocator@U?$_List_node@UGen_t_003be750_p12cd@@@_STL@@@2@@0@0@Z"))(left, right);
}// retail thunk 0x00032FE7 -> 0x00432FE7

inline BfmeOwnedI **bfmeCopyOwned(BfmeOwnedI **destination, BfmeOwnedI **first, BfmeOwnedI **last)
{
	if (first == last)
		return destination;

	int bytes = (char *)last - (char *)first;

	return (BfmeOwnedI **)((char *)memmove(destination, first, bytes) + bytes);
}

inline void bfmeSwapSlot(BfmeOwnedI **&left, BfmeOwnedI **&right)
{
	BfmeOwnedI **slot = left;

	left = right;
	right = slot;
}

class BfmeVecI
{
public:
	void bfmeSwap(BfmeVecI *other)
	{
		bfmeSwapSlot(m_bfmeStart, other->m_bfmeStart);
		bfmeSwapSlot(m_bfmeFinish, other->m_bfmeFinish);

		bfmeSwapEnds(&m_bfmeEnd, &other->m_bfmeEnd);
	}

	void bfmeErase(BfmeOwnedI **first, BfmeOwnedI **last)
	{
		m_bfmeFinish = bfmeCopyOwned(first, last, m_bfmeFinish);
	}

	void bfmeClear(void)
	{
		bfmeErase(m_bfmeStart, m_bfmeFinish);
	}

	BfmeOwnedI **m_bfmeStart;				// +0x00
	BfmeOwnedI **m_bfmeFinish;				// +0x04
	BfmeOwnedI **m_bfmeEnd;					// +0x08
};

class Gen_003C1190
{
public:
	void bfmeClear(void);

private:
	int m_bfmeHead[20];					// +0x00
	BfmeVecI m_bfmeSpare;					// +0x50
	BfmeVecI m_bfmeVector;					// +0x5C
};

// ?bfmeClear@Gen_003C1190@@QAEXXZ
void Gen_003C1190::bfmeClear(void)
{
	m_bfmeSpare.bfmeSwap(&m_bfmeVector);

	BfmeOwnedI **it = m_bfmeVector.m_bfmeStart;
	BfmeOwnedI **last = m_bfmeVector.m_bfmeFinish;

	while (it != last)
	{
		delete *it;

		last = m_bfmeVector.m_bfmeFinish;

		++it;
	}

	m_bfmeVector.bfmeClear();
}
