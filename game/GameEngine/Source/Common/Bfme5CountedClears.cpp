// The stand-in callee has no body of its own: the ledger pins the name to the
// address its call was byte-matched against, so the call must reach the body
// defined there.  A TU-local alias onto the row at that address (its ?j_ ILT
// stub where the address holds one, which is the spelling retail's REL32
// encodes) adds no code; tools/alias_guard.py judges each pair `ok`.
#pragma comment(linker, "/alternatename:??1BfmeElemN@@QAE@XZ=?j_000295ff@@YAXXZ")
// Two counted clears: the span is recomputed on every pass, so it is the
// condition of a for loop, and the unsigned compares make the index unsigned
// even though the shift that divides the pointer difference is signed.
//
// The first sets two fields after emptying, both duplicated into the two
// paths. The second releases the string it derives from first and deletes its
// elements by hand -- destructor call and free are separate, so that element
// type's destructor is not virtual.

extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(long volatile *value);
// Retail calls the CRT memmove import (IAT slot VA 0x0135945C), as the
// matched STLport copy helpers do.
extern "C" __declspec(dllimport) void *__cdecl memmove(void *destination, const void *source, unsigned int bytes);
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

class BfmeOwnedM
{
public:
	virtual ~BfmeOwnedM(void);				// slot +0x00
};

inline BfmeOwnedM **bfmeCopyOwned(BfmeOwnedM **destination, BfmeOwnedM **first, BfmeOwnedM **last)
{
	if (first == last)
		return destination;

	int bytes = (char *)last - (char *)first;

	return (BfmeOwnedM **)((char *)memmove(destination, first, bytes) + bytes);
}

class BfmeVecM
{
public:
	unsigned int bfmeSize(void) const
	{
		return (unsigned int)(m_bfmeFinish - m_bfmeStart);
	}

	BfmeOwnedM *bfmeAt(unsigned int index) const
	{
		return m_bfmeStart[index];
	}

	void bfmeErase(BfmeOwnedM **first, BfmeOwnedM **last)
	{
		m_bfmeFinish = bfmeCopyOwned(first, last, m_bfmeFinish);
	}

	void bfmeClear(void)
	{
		bfmeErase(m_bfmeStart, m_bfmeFinish);
	}

	BfmeOwnedM **m_bfmeStart;				// +0x00
	BfmeOwnedM **m_bfmeFinish;				// +0x04
	BfmeOwnedM **m_bfmeEnd;					// +0x08
};

class Gen_001B98B0
{
public:
	void bfmeClear(void);

private:
	int m_bfmeHead;						// +0x00
	BfmeVecM m_bfmeVector;					// +0x04
	int m_bfmeCount;					// +0x10
	bool m_bfmeFlag;					// +0x14
};

// ?bfmeClear@Gen_001B98B0@@QAEXXZ
void Gen_001B98B0::bfmeClear(void)
{
	for (unsigned int index = 0; index < m_bfmeVector.bfmeSize(); ++index)
		delete m_bfmeVector.bfmeAt(index);

	m_bfmeVector.bfmeClear();

	m_bfmeCount = 0;
	m_bfmeFlag = false;
}

class BfmeElemN
{
public:
	~BfmeElemN(void);					// retail thunk 0x000295FF -> 0x0060AA70
};

void __cdecl operator delete(void *block);			// retail 0x00881EB0

inline BfmeElemN **bfmeCopyElems(BfmeElemN **destination, BfmeElemN **first, BfmeElemN **last)
{
	if (first == last)
		return destination;

	int bytes = (char *)last - (char *)first;

	return (BfmeElemN **)((char *)memmove(destination, first, bytes) + bytes);
}

class BfmeVecN
{
public:
	~BfmeVecN(void)
	{
		if (m_bfmeStart)
		{
			unsigned int bytes = sizeof(BfmeElemN *) * (m_bfmeEnd - m_bfmeStart);

			if (bytes > 0x80)
				operator delete(m_bfmeStart);
			else
				bfmeDeallocate(m_bfmeStart, bytes);
		}
	}

	unsigned int bfmeSize(void) const
	{
		return (unsigned int)(m_bfmeFinish - m_bfmeStart);
	}

	BfmeElemN *bfmeAt(unsigned int index) const
	{
		return m_bfmeStart[index];
	}

	void bfmeErase(BfmeElemN **first, BfmeElemN **last)
	{
		m_bfmeFinish = bfmeCopyElems(first, last, m_bfmeFinish);
	}

	void bfmeClear(void)
	{
		bfmeErase(m_bfmeStart, m_bfmeFinish);
	}

	BfmeElemN **m_bfmeStart;				// +0x00
	BfmeElemN **m_bfmeFinish;				// +0x04
	BfmeElemN **m_bfmeEnd;					// +0x08
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/AsciiString.h
class AsciiString
{
protected:
	~AsciiString(void) { releaseBuffer(); }
	void releaseBuffer(void);				// retail 0x00887940

private:
	void *m_bfmeData;					// +0x00
};

class BfmeRefN
{
public:
	virtual ~BfmeRefN(void);

	void bfmeRelease(void)
	{
		if (InterlockedDecrement(&m_bfmeRefCount) <= 0)
			delete this;
	}

private:
	long m_bfmeRefCount;
};

class BfmeRefHandleN
{
public:
	~BfmeRefHandleN(void)
	{
		if (m_bfmeRef)
			m_bfmeRef->bfmeRelease();
	}

private:
	BfmeRefN *m_bfmeRef;
};

class Gen_0060B470 : public AsciiString
{
public:
	~Gen_0060B470(void);
	void bfmeClear(void);

private:
	BfmeRefHandleN m_bfmeRefA;				// +0x04
	BfmeRefHandleN m_bfmeRefB;				// +0x08
	BfmeVecN m_bfmeVector;					// +0x0C
};

// ??1Gen_0060B470@@QAE@XZ
Gen_0060B470::~Gen_0060B470(void)
{
	bfmeClear();
}

// ?bfmeClear@Gen_0060B470@@QAEXXZ
void Gen_0060B470::bfmeClear(void)
{
	releaseBuffer();

	for (unsigned int index = 0; index < m_bfmeVector.bfmeSize(); ++index)
	{
		BfmeElemN *element = m_bfmeVector.bfmeAt(index);

		if (element)
		{
			element->~BfmeElemN();

			operator delete(element);
		}
	}

	m_bfmeVector.bfmeClear();
}
