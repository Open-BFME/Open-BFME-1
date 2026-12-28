// cl: /Igame/Libraries/Source/WWVegas/WWLib
//
// Four destructors over a vector member and its neighbours.

//
// All four run their members in reverse declaration order with the state word
// counting down, and the vector's destructor is inline everywhere -- the
// size-dispatch release rather than a call -- so its position in the sequence
// says where it sits in the layout.
//
// The bases differ. One has two, a primary at zero and a secondary at +0x08,
// with the secondary folding in and the primary called out of line. Two have a
// single base whose destructor folds in, which is the second vftable store at
// the exit. The last has no base at all and no vftable anywhere, and its body
// is a call on this.

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("??8Xfer@@UAEAAV0@AAD@Z")() throw(...);
extern "C" void __identifier("??8Xfer@@UAEAAV0@AAE@Z")() throw(...);
extern "C" void __identifier("??8Xfer@@UAEAAV0@AAF@Z")() throw(...);
extern "C" void __identifier("??8Xfer@@UAEAAV0@AAG@Z")() throw(...);
extern "C" void __identifier("??8Xfer@@UAEAAV0@AAH@Z")() throw(...);
extern "C" void __identifier("??8Xfer@@UAEAAV0@AAI@Z")() throw(...);
extern "C" void __identifier("??8Xfer@@UAEAAV0@AAM@Z")() throw(...);
extern "C" void __identifier("??8Xfer@@UAEAAV0@AAUCoord3DBase@@@Z")() throw(...);
extern "C" void __identifier("??8Xfer@@UAEAAV0@AAUICoord2D@@@Z")() throw(...);
extern "C" void __identifier("??8Xfer@@UAEAAV0@AAUICoord3D@@@Z")() throw(...);
extern "C" void __identifier("??8Xfer@@UAEAAV0@AAUIRegion2D@@@Z")() throw(...);
extern "C" void __identifier("??8Xfer@@UAEAAV0@AAUIRegion3D@@@Z")() throw(...);
extern "C" void __identifier("??8Xfer@@UAEAAV0@AAURGBAColorInt@@@Z")() throw(...);
extern "C" void __identifier("??8Xfer@@UAEAAV0@AAURGBAColorReal@@@Z")() throw(...);
extern "C" void __identifier("??8Xfer@@UAEAAV0@AAURGBColor@@@Z")() throw(...);
extern "C" void __identifier("??8Xfer@@UAEAAV0@AAURealRange@@@Z")() throw(...);
extern "C" void __identifier("??8Xfer@@UAEAAV0@AAURegion2D@@@Z")() throw(...);
extern "C" void __identifier("??8Xfer@@UAEAAV0@AAURegion3D@@@Z")() throw(...);
extern "C" void __identifier("??8Xfer@@UAEAAV0@AAVAsciiString@@@Z")() throw(...);
extern "C" void __identifier("??8Xfer@@UAEAAV0@AAVCoord2D@@@Z")() throw(...);
extern "C" void __identifier("??8Xfer@@UAEAAV0@AAVSnapshot@@@Z")() throw(...);
extern "C" void __identifier("??8Xfer@@UAEAAV0@AAVUnicodeString@@@Z")() throw(...);
extern "C" void __identifier("??8Xfer@@UAEAAV0@AAVVersion@0@@Z")() throw(...);
extern "C" void __identifier("??8Xfer@@UAEAAV0@AA_J@Z")() throw(...);
extern "C" void __identifier("??8Xfer@@UAEAAV0@AA_N@Z")() throw(...);
extern "C" void __identifier("?IsCRC@Xfer@@UBE_NXZ")() throw(...);
extern "C" void __identifier("?IsLightCRC@Xfer@@UBE_NXZ")() throw(...);
extern "C" void __identifier("?IsLoading@Xfer@@UBE_NXZ")() throw(...);
extern "C" void __identifier("?IsStoring@Xfer@@UBE_NXZ")() throw(...);
extern "C" void __identifier("?Rva00360A20NoOp@@YAXXZ")() throw(...);
extern "C" void __identifier("?SkipBadBlock@Xfer@@UAEXAAVSnapshot@@I@Z")() throw(...);
extern "C" void __identifier("?XferEnum@Xfer@@UAEAAV1@PBDPAXI@Z")() throw(...);
extern "C" void __identifier("?XferEnum@XferSave@@UAEXPAXPBXI@Z")() throw(...);
extern "C" void __identifier("?XferRawBytes@Xfer@@UAEAAV1@PAXI@Z")() throw(...);
extern "C" void __identifier("?beginBlock@Rva009D8630BlockWriter@@UAEHPBD@Z")() throw(...);
extern "C" void __identifier("?bfmeAttach@Gen009D6E10@@QAEPAV1@PAVBfmePeer@@@Z")() throw(...);
extern "C" void __identifier("?endBlock@XferSave@@UAEXXZ")() throw(...);
extern "C" void __identifier("?get@Rva0006B390True@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?method@Rva009D6E00@@UAEXI@Z")() throw(...);
extern "C" void __identifier("?name@Rva00364470Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?rva009D7DE0@XferSave@@UAEAAV1@AAUXferReservedTag@@@Z")() throw(...);
extern "C" void __identifier("?xfer@BfmeLivingWorldPlayerArmyCollection@@QAEXPAVXfer@@@Z")() throw(...);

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

extern "C" void * (__cdecl *_imp__memmove)(void *destination, const void *source,
	unsigned int bytes);
#define bfmeMemCopy _imp__memmove

inline int *bfmeCtorCopyRange(int *destination, const int *first,
	const int *last)
{
	if (first == last)
		return destination;

	int bytes = (const char *)last - (const char *)first;
	return (int *)((char *)bfmeMemCopy(destination, first, bytes) + bytes);
}

class BfmeVecMemberV
{
public:
	BfmeVecMemberV(void) : m_bfmeStart(0), m_bfmeFinish(0), m_bfmeEnd(0) {}

	~BfmeVecMemberV(void)
	{
		int *start = m_bfmeStart;

		if (start)
			bfmeRelease(start, sizeof(int) * (m_bfmeEnd - start));
	}

	void clear(void)
	{
		m_bfmeFinish = bfmeCtorCopyRange(m_bfmeStart, m_bfmeFinish,
			m_bfmeFinish);
	}

	int *m_bfmeStart;					// +0x00
	int *m_bfmeFinish;					// +0x04
	int *m_bfmeEnd;						// +0x08
};

// The primary base is the real SubsystemInterface, not a TU-local stand-in:
// retail's 0x009A1A40 body is its destructor, and the header's `AsciiString
// m_name` at +0x04 is the four bytes the old `int m_bfmeField` stood for.
typedef bool Bool;
#include "System/subsystem_interface.h"

// Retail cleanup C1AEA8 calls Snapshot::~Snapshot through ILT 00001C80.
// FuncInfo E0B28C proves this is the secondary base of parent 00378650.
#include "System/snapshot.h"

class Gen_00378650 : public SubsystemInterface, public Snapshot
{
public:
	Gen_00378650(void);
	virtual ~Gen_00378650(void);

private:
	BfmeVecMemberV m_bfmeVector;				// +0x0C
};

// GameEngine::init builds TheCaveSystem with this body.
// ??0Gen_00378650@@QAE@XZ
Gen_00378650::Gen_00378650(void)
{
}

// ??1Gen_00378650@@UAE@XZ
Gen_00378650::~Gen_00378650(void)
{
}

extern "C" void __identifier("??1?$vector@UGen00363750@@V?$allocator@UGen00363750@@@_STL@@@_STL@@QAE@XZ")() throw(...);
extern "C" void __identifier("?releaseBuffer@?$StringBase@D@@AAEXXZ")() throw(...);

class BfmeTailV
{
public:
	__forceinline ~BfmeTailV(void)
	{
		union { void (*symbol)(); void (BfmeTailV::*member)(); } call;
		call.symbol = &__identifier("?releaseBuffer@?$StringBase@D@@AAEXXZ");
		(this->*call.member)();
	}					// retail 0x00887940

private:
	int m_bfmeField;
};

class Gen_0081DC90
{
public:
	~Gen_0081DC90(void);

	void bfmeFinish(void);					// retail 0x0081DBE0

private:
	int m_bfmePadA[2];					// +0x00
	BfmeTailV m_bfmeA;					// +0x08
	BfmeTailV m_bfmeB;					// +0x0C
	int m_bfmePadB;						// +0x10
	BfmeVecMemberV m_bfmeVector;				// +0x14
};

// ??1Gen_0081DC90@@QAE@XZ
Gen_0081DC90::~Gen_0081DC90(void)
{
	bfmeFinish();
}

extern "C" void __identifier("?erase@?$vector@VLivingWorldPlayerArmy@@V?$allocator@VLivingWorldPlayerArmy@@@_STL@@@_STL@@QAEPAVLivingWorldPlayerArmy@@PAV3@0@Z")() throw(...);
class Gen00046B00
{
public:
	__forceinline void handle(int a, int b)
	{
		union { void (*symbol)(); void (Gen00046B00::*member)(int, int); } call;
		call.symbol = &__identifier("?erase@?$vector@VLivingWorldPlayerArmy@@V?$allocator@VLivingWorldPlayerArmy@@@_STL@@@_STL@@QAEPAVLivingWorldPlayerArmy@@PAV3@0@Z");
		(this->*call.member)(a, b);
	}
};

class BfmeMidA
{
public:
	BfmeMidA(void) : m_bfmeStart(0), m_bfmeFinish(0), m_bfmeEnd(0) {}
	__forceinline ~BfmeMidA(void)
	{
		union { void (*symbol)(); void (BfmeMidA::*member)(); } call;
		call.symbol = &__identifier("??1?$vector@UGen00363750@@V?$allocator@UGen00363750@@@_STL@@@_STL@@QAE@XZ");
		(this->*call.member)();
	}					// retail 0x00035D8C

	void erase(void)
	{
		Gen00046B00 &sub = *(Gen00046B00 *)this;
		sub.handle((int)m_bfmeStart, (int)m_bfmeFinish);
	}

	int *m_bfmeStart;					// +0x00
	int *m_bfmeFinish;					// +0x04
	int *m_bfmeEnd;					// +0x08
};

class BfmeBaseR_003643C0
{
public:
	virtual ~BfmeBaseR_003643C0(void) {}
	BFME_TABLE_BASE
	virtual void table2Slot01() = 0;
	virtual void table2Slot02() = 0;
	virtual void table2Slot03() = 0;
};

class Gen_003643C0 : public BfmeBaseR_003643C0
{
public:
	virtual ~Gen_003643C0(void);

private:
	BfmeTailV m_bfmeA;					// +0x04
	int m_bfmePad[4];					// +0x08
	BfmeMidA m_bfmeB;					// +0x18
	BfmeVecMemberV m_bfmeVector;				// +0x24
public:
	BFME_TABLE_SLOT( table2Slot01, BfmeBaseR_003643C0, "?Rva00360A20NoOp@@YAXXZ" )
	BFME_TABLE_SLOT( table2Slot02, BfmeBaseR_003643C0, "?name@Rva00364470Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( table2Slot03, BfmeBaseR_003643C0, "?xfer@BfmeLivingWorldPlayerArmyCollection@@QAEXPAVXfer@@@Z" )
};

// The constructor at 0x00366B90 initializes the same object whose destructor
// is above. Its first member uses the retail AsciiString literal constructor,
// and its two following members are vector headers. The owning class name is
// not proven, so the constructor keeps its retail address-derived name.
class BFMERetailAsciiString
{
public:
	BFMERetailAsciiString(const char *text);
	~BFMERetailAsciiString(void);
	void releaseBuffer(void);

	void *m_data;
};

class BfmeCtorString : public BFMERetailAsciiString
{
public:
	BfmeCtorString(const char *text) : BFMERetailAsciiString(text) {}
};

class Gen_00366B90 : public BfmeBaseR_003643C0
{
public:
	Gen_00366B90(void);

private:
	BfmeCtorString m_bfmeA;					// +0x04
	int m_bfmePad08;					// +0x08
	int m_bfmePad0C;					// +0x0C
	bool m_bfmeFlag;					// +0x10
	int m_bfmeColour;					// +0x14
	BfmeMidA m_bfmeB;					// +0x18
	BfmeVecMemberV m_bfmeVector;				// +0x24
public:
	BFME_TABLE_SLOT( table2Slot01, BfmeBaseR_003643C0, "?Rva00360A20NoOp@@YAXXZ" )
	BFME_TABLE_SLOT( table2Slot02, BfmeBaseR_003643C0, "?name@Rva00364470Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( table2Slot03, BfmeBaseR_003643C0, "?xfer@BfmeLivingWorldPlayerArmyCollection@@QAEXPAVXfer@@@Z" )
};

extern const char g_Rva0107301CEmptyString[];

// ??0Gen_00366B90@@QAE@XZ
Gen_00366B90::Gen_00366B90(void)
	: m_bfmeA(g_Rva0107301CEmptyString)
	, m_bfmeFlag(false)
	, m_bfmeB()
	, m_bfmeVector()
{
	m_bfmeColour = 0xFF000000;
	m_bfmePad08 = 0;
	m_bfmePad0C = 0;
	m_bfmeB.erase();
	m_bfmeVector.clear();
}

// Two hash tables keyed by int. Their destructors are matched under these names
// (gen_small/tgrid_131.cpp); the mapped types are only known by address.
struct Gen_t_009d82d0_p12cd;
struct Gen_t_009d7a70_p12cd;
namespace _STL
{
template <class T1, class T2> struct pair;
template <class T> struct hash;
template <class T> struct equal_to;
template <class T> struct _Select1st;
template <class T> class allocator;
template <class V, class K, class HF, class ExK, class EqK, class A>
class hashtable
{
public:
	~hashtable();

private:
	int m_bfmeField;
};
}
typedef _STL::pair<const int, Gen_t_009d82d0_p12cd> BfmePairMidB;
typedef _STL::pair<const int, Gen_t_009d7a70_p12cd> BfmePairMidC;
typedef _STL::hashtable<BfmePairMidB, int, _STL::hash<int>, _STL::_Select1st<BfmePairMidB>, _STL::equal_to<int>, _STL::allocator<BfmePairMidB> > BfmeMidB;
typedef _STL::hashtable<BfmePairMidC, int, _STL::hash<int>, _STL::_Select1st<BfmePairMidC>, _STL::equal_to<int>, _STL::allocator<BfmePairMidC> > BfmeMidC;

class BfmeBaseR_009D83D0
{
public:
	virtual ~BfmeBaseR_009D83D0(void) {}
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, BfmeBaseR_009D83D0, "?IsLoading@Xfer@@UBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot02, BfmeBaseR_009D83D0, "?IsStoring@Xfer@@UBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot03, BfmeBaseR_009D83D0, "?IsCRC@Xfer@@UBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot04, BfmeBaseR_009D83D0, "?IsLightCRC@Xfer@@UBE_NXZ" )
	virtual void tableSlot05() = 0;
	virtual void tableSlot06() = 0;
	virtual void tableSlot07() = 0;
	BFME_TABLE_SLOT( tableSlot08, BfmeBaseR_009D83D0, "?SkipBadBlock@Xfer@@UAEXAAVSnapshot@@I@Z" )
	BFME_TABLE_SLOT( tableSlot09, BfmeBaseR_009D83D0, "?XferRawBytes@Xfer@@UAEAAV1@PAXI@Z" )
	BFME_TABLE_SLOT( tableSlot10, BfmeBaseR_009D83D0, "??8Xfer@@UAEAAV0@AAVVersion@0@@Z" )
	virtual void tableSlot11() = 0;
	BFME_TABLE_SLOT( tableSlot12, BfmeBaseR_009D83D0, "??8Xfer@@UAEAAV0@AAVSnapshot@@@Z" )
	BFME_TABLE_SLOT( tableSlot13, BfmeBaseR_009D83D0, "??8Xfer@@UAEAAV0@AAURGBAColorInt@@@Z" )
	BFME_TABLE_SLOT( tableSlot14, BfmeBaseR_009D83D0, "??8Xfer@@UAEAAV0@AAURGBAColorReal@@@Z" )
	BFME_TABLE_SLOT( tableSlot15, BfmeBaseR_009D83D0, "??8Xfer@@UAEAAV0@AAURGBColor@@@Z" )
	BFME_TABLE_SLOT( tableSlot16, BfmeBaseR_009D83D0, "??8Xfer@@UAEAAV0@AAURealRange@@@Z" )
	BFME_TABLE_SLOT( tableSlot17, BfmeBaseR_009D83D0, "??8Xfer@@UAEAAV0@AAUIRegion2D@@@Z" )
	BFME_TABLE_SLOT( tableSlot18, BfmeBaseR_009D83D0, "??8Xfer@@UAEAAV0@AAURegion2D@@@Z" )
	BFME_TABLE_SLOT( tableSlot19, BfmeBaseR_009D83D0, "??8Xfer@@UAEAAV0@AAUICoord2D@@@Z" )
	BFME_TABLE_SLOT( tableSlot20, BfmeBaseR_009D83D0, "??8Xfer@@UAEAAV0@AAVCoord2D@@@Z" )
	BFME_TABLE_SLOT( tableSlot21, BfmeBaseR_009D83D0, "??8Xfer@@UAEAAV0@AAUIRegion3D@@@Z" )
	BFME_TABLE_SLOT( tableSlot22, BfmeBaseR_009D83D0, "??8Xfer@@UAEAAV0@AAURegion3D@@@Z" )
	BFME_TABLE_SLOT( tableSlot23, BfmeBaseR_009D83D0, "??8Xfer@@UAEAAV0@AAUICoord3D@@@Z" )
	BFME_TABLE_SLOT( tableSlot24, BfmeBaseR_009D83D0, "??8Xfer@@UAEAAV0@AAUCoord3DBase@@@Z" )
	BFME_TABLE_SLOT( tableSlot25, BfmeBaseR_009D83D0, "??8Xfer@@UAEAAV0@AAVUnicodeString@@@Z" )
	BFME_TABLE_SLOT( tableSlot26, BfmeBaseR_009D83D0, "??8Xfer@@UAEAAV0@AAVAsciiString@@@Z" )
	BFME_TABLE_SLOT( tableSlot27, BfmeBaseR_009D83D0, "??8Xfer@@UAEAAV0@AAM@Z" )
	BFME_TABLE_SLOT( tableSlot28, BfmeBaseR_009D83D0, "??8Xfer@@UAEAAV0@AA_J@Z" )
	BFME_TABLE_SLOT( tableSlot29, BfmeBaseR_009D83D0, "??8Xfer@@UAEAAV0@AAI@Z" )
	BFME_TABLE_SLOT( tableSlot30, BfmeBaseR_009D83D0, "??8Xfer@@UAEAAV0@AAH@Z" )
	BFME_TABLE_SLOT( tableSlot31, BfmeBaseR_009D83D0, "??8Xfer@@UAEAAV0@AAG@Z" )
	BFME_TABLE_SLOT( tableSlot32, BfmeBaseR_009D83D0, "??8Xfer@@UAEAAV0@AAF@Z" )
	BFME_TABLE_SLOT( tableSlot33, BfmeBaseR_009D83D0, "??8Xfer@@UAEAAV0@AAE@Z" )
	BFME_TABLE_SLOT( tableSlot34, BfmeBaseR_009D83D0, "??8Xfer@@UAEAAV0@AAD@Z" )
	BFME_TABLE_SLOT( tableSlot35, BfmeBaseR_009D83D0, "??8Xfer@@UAEAAV0@AA_N@Z" )
	BFME_TABLE_SLOT( tableSlot36, BfmeBaseR_009D83D0, "?XferEnum@Xfer@@UAEAAV1@PBDPAXI@Z" )
	virtual void tableSlot37() = 0;
};

class Gen_009D83D0 : public BfmeBaseR_009D83D0
{
public:
	virtual ~Gen_009D83D0(void);

private:
	int m_bfmePad[2];					// +0x04
	BfmeVecMemberV m_bfmeVector;				// +0x0C
	BfmeMidB m_bfmeB;					// +0x18
	int m_bfmeGap[4];					// +0x1C
	BfmeMidC m_bfmeC;					// +0x2C
public:
	BFME_TABLE_SLOT( tableSlot02, BfmeBaseR_009D83D0, "?get@Rva0006B390True@@QBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot05, BfmeBaseR_009D83D0, "?beginBlock@Rva009D8630BlockWriter@@UAEHPBD@Z" )
	BFME_TABLE_SLOT( tableSlot06, BfmeBaseR_009D83D0, "?endBlock@XferSave@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot07, BfmeBaseR_009D83D0, "?method@Rva009D6E00@@UAEXI@Z" )
	BFME_TABLE_SLOT( tableSlot11, BfmeBaseR_009D83D0, "?rva009D7DE0@XferSave@@UAEAAV1@AAUXferReservedTag@@@Z" )
	BFME_TABLE_SLOT( tableSlot12, BfmeBaseR_009D83D0, "?bfmeAttach@Gen009D6E10@@QAEPAV1@PAVBfmePeer@@@Z" )
	BFME_TABLE_SLOT( tableSlot37, BfmeBaseR_009D83D0, "?XferEnum@XferSave@@UAEXPAXPBXI@Z" )
};

// ??1Gen_003643C0@@UAE@XZ
Gen_003643C0::~Gen_003643C0(void)
{
}

// ??1Gen_009D83D0@@UAE@XZ
Gen_009D83D0::~Gen_009D83D0(void)
{
}

void DeleteGen009D83D0(Gen_009D83D0 *value)
{
	delete value;
}
