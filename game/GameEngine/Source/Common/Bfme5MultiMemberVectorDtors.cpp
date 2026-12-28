#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?Rva001B7480Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?name@Rva001B7490Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?xfer@LocomotorSet@@MAEXPAVXfer@@@Z")() throw(...);

extern "C" void __identifier("?releaseBuffer@?$StringBase@D@@AAEXXZ")() throw(...);
// Two destructors over several members, one of them a vector.
//
// Members go in reverse declaration order and the state word counts down as
// each is destroyed, byte-wide once only the low byte changes. The vector's
// destructor is inline, so it shows up as the size-dispatch release rather
// than a call, wherever it happens to fall in that sequence.
//
// One of the two has a base whose destructor folds in -- the second vftable
// store at the exit -- and a one-statement body ahead of the members; the
// other has no base at all and an empty body, so its vptr is stored once on
// entry and never again.

namespace _STL
{
// retail 0x0082E5F0 is STLport's private node-pool entry; reach it under its real name.
template <bool __threads, int __inst> class __node_alloc;
static void nodePoolDeallocate(void *block, unsigned int bytes);
template <bool __threads, int __inst>
class __node_alloc
{
	friend void nodePoolDeallocate(void *, unsigned int);
	static void __cdecl _M_deallocate(void *__p, unsigned int __n);
};
static inline void nodePoolDeallocate(void *block, unsigned int bytes) { __node_alloc<true, 0>::_M_deallocate(block, bytes); }
}
static inline void bfmeDeallocate(void *block, unsigned int bytes) { _STL::nodePoolDeallocate(block, bytes); }

inline void bfmeRelease(void *block, unsigned int bytes)
{
	if (bytes > 0x80)
		::operator delete(block);
	else
		bfmeDeallocate(block, bytes);
}

class BfmeVecMemberW
{
public:
	~BfmeVecMemberW(void)
	{
		int *start = m_bfmeStart;

		if (start)
			bfmeRelease(start, sizeof(int) * (m_bfmeEnd - start));
	}

private:
	int *m_bfmeStart;					// +0x00
	int *m_bfmeFinish;					// +0x04
	int *m_bfmeEnd;						// +0x08
};

class BfmeTailW
{
public:
	__forceinline ~BfmeTailW() { union { void (*raw)(); void (BfmeTailW::*call)(); } u; u.raw = __identifier("?releaseBuffer@?$StringBase@D@@AAEXXZ"); (this->*u.call)(); }					// retail 0x00887940

private:
	int m_bfmeField;
};

class BfmeBaseW
{
public:
	virtual ~BfmeBaseW(void) {}
	BFME_TABLE_BASE
	virtual void tableSlot01() = 0;
	virtual void tableSlot02() = 0;
	virtual void tableSlot03() = 0;
};

class Gen_001BA9E0 : public BfmeBaseW
{
public:
	virtual ~Gen_001BA9E0(void);

	void bfmeFinish(void);					// retail 0x00023ECA

private:
	BfmeVecMemberW m_bfmeVector;				// +0x04
	int m_bfmePad[2];					// +0x10
	BfmeTailW m_bfmeA;					// +0x18
	BfmeTailW m_bfmeB;					// +0x1C
public:
	BFME_TABLE_SLOT( tableSlot01, BfmeBaseW, "?Rva001B7480Noop@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot02, BfmeBaseW, "?name@Rva001B7490Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( tableSlot03, BfmeBaseW, "?xfer@LocomotorSet@@MAEXPAVXfer@@@Z" )
};

// ??1Gen_001BA9E0@@UAE@XZ
Gen_001BA9E0::~Gen_001BA9E0(void)
{
	bfmeFinish();
}

class BfmeOtherX
{
public:
	~BfmeOtherX(void);					// retail 0x00024D8E

private:
	int m_bfmeField;
};

class TerrainType
{
public:
	virtual ~TerrainType(void);

private:
	BfmeTailW m_bfmeA;					// +0x04
	BfmeTailW m_bfmeB;					// +0x08
	int m_bfmeGap;						// +0x0C
	BfmeVecMemberW m_bfmeVector;				// +0x10
	int m_bfmePad[2];					// +0x1C
	BfmeOtherX m_bfmeD;					// +0x24
};

// ??1TerrainType@@UAE@XZ
TerrainType::~TerrainType(void)
{
}
