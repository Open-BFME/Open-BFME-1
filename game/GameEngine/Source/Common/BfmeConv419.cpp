// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame/GameEngine/Source/Common/System /Igame/GameEngine/Include /Igame/GameEngine/Include/Precompiled /Igame/Libraries/Source/WWVegas/WWLib
// stlport

#include "ascii_string.h"

extern "C" unsigned char bfmeVftASAa[];
extern "C" unsigned char __identifier("??_7Gen_0042B9F0@@6BBfmeDBaseA@@@")[];
#define bfmeVftASAb __identifier("??_7Gen_0042B9F0@@6BBfmeDBaseA@@@")
extern "C" unsigned char __identifier("??_7Gen_0042B9F0@@6BBfmeDBaseB@@@")[];
#define bfmeVftASAc __identifier("??_7Gen_0042B9F0@@6BBfmeDBaseB@@@")
extern "C" unsigned char bfmeVftFXList[];
#pragma comment(linker, "/alternatename:_bfmeVftFXList=??_7FXList@@6B@")

void *bfmeAllocNode(unsigned int bytes);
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

struct BfmeCtorNodeD
{
	BfmeCtorNodeD *m_bfmeNext;
	BfmeCtorNodeD *m_bfmePrev;
	int m_bfmeValue;
};

class BfmeCtorListD
{
public:
	BfmeCtorListD(void)
	{
		m_bfmeNode = 0;
		BfmeCtorNodeD *node = (BfmeCtorNodeD *)bfmeAllocNode(sizeof(BfmeCtorNodeD));
		node->m_bfmeNext = node;
		node->m_bfmePrev = node;
		m_bfmeNode = node;
	}

	~BfmeCtorListD(void);

	void bfmeClear(void)
	{
		BfmeCtorNodeD *node = m_bfmeNode->m_bfmeNext;
		while (node != m_bfmeNode)
		{
			BfmeCtorNodeD *current = node;
			node = node->m_bfmeNext;
			bfmeDeallocate(current, sizeof(BfmeCtorNodeD));
		}
		m_bfmeNode->m_bfmeNext = m_bfmeNode;
		m_bfmeNode->m_bfmePrev = m_bfmeNode;
	}

	BfmeCtorNodeD *m_bfmeNode;
};

class BfmeThingASABase
{
public:
	BfmeThingASABase(void)
	{
		m_bfmeVftA = bfmeVftFXList;
	}

	void *volatile m_bfmeVftA;
};

class BfmeThingASA : public BfmeThingASABase
{
public:
	BfmeThingASA(void *one);
	void bfmeBaseASA(void *one);
	BfmeThingASA *bfmeInitASA(void *one);
	BfmeCtorListD m_bfmeListA;
	unsigned char m_bfmeFlag8;
	AsciiString m_bfmeName;
	unsigned char m_bfmeFlag10;
	volatile int m_bfmeZero14;
	BfmeCtorListD m_bfmeListB;
	int m_bfmeLimit;
	int m_bfmePeriod;
	void *volatile m_bfmeVftB;
	volatile int m_bfmeZero;
};

BfmeThingASA::BfmeThingASA(void *one)
	: m_bfmeName(*(const AsciiString *)one),
	  m_bfmeFlag10(0)
{
	m_bfmeFlag8 = 0;
	m_bfmeZero14 = 0;
	m_bfmeLimit = 0x1e;
	m_bfmePeriod = 0x3c;
	m_bfmeListB.bfmeClear();
}

BfmeThingASA *BfmeThingASA::bfmeInitASA(void *one)
{
	bfmeBaseASA(one);
	m_bfmeVftB = bfmeVftASAa;
	m_bfmeZero = 0;
	m_bfmeVftA = bfmeVftASAb;
	m_bfmeVftB = bfmeVftASAc;
	return this;
}
