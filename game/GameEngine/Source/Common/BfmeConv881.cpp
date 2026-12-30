// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB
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
extern "C" void __identifier("?SkipBadBlock@Xfer@@UAEXAAVSnapshot@@I@Z")() throw(...);
extern "C" void __identifier("?XferEnum@Xfer@@UAEAAV1@PBDPAXI@Z")() throw(...);
extern "C" void __identifier("?XferEnum@XferSave@@UAEXPAXPBXI@Z")() throw(...);
extern "C" void __identifier("?XferRawBytes@Xfer@@UAEAAV1@PAXI@Z")() throw(...);
extern "C" void __identifier("?beginBlock@Rva009D8630BlockWriter@@UAEHPBD@Z")() throw(...);
extern "C" void __identifier("?bfmeAttach@Gen009D6E10@@QAEPAV1@PAVBfmePeer@@@Z")() throw(...);
extern "C" void __identifier("?endBlock@XferSave@@UAEXXZ")() throw(...);
extern "C" void __identifier("?get@Rva0006B390True@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?method@Rva009D6E00@@UAEXI@Z")() throw(...);
extern "C" void __identifier("?rva009D7DE0@XferSave@@UAEAAV1@AAUXferReservedTag@@@Z")() throw(...);

// The stand-in callee has no body of its own: the ledger pins the name to the
// address its call was byte-matched against, so the call must reach the body
// defined there.  A TU-local alias onto the row at that address (its ?j_ ILT
// stub where the address holds one, which is the spelling retail's REL32
// encodes) adds no code; tools/alias_guard.py judges each pair `ok`.
#pragma comment(linker, "/alternatename:?bfmeCallEOD@BfmeThingEOD@@QAEXPAX@Z=??0?$StringBase@D@@AAE@ABV0@@Z")
#pragma comment(linker, "/alternatename:?bfmeInitEOE@@YGXPAUBfmeThingEOE@@HHP6AXXZ1@Z=??_L@YGXPAXIHP6EX0@Z1@Z")
#pragma comment(linker, "/alternatename:_bfmeCbEOEa=??0Rva000C0B00@@QAE@XZ")
#pragma comment(linker, "/alternatename:_bfmeCbEOEb=?invoke@Rva000782A0@@QAEXXZ")
// stlport

#include <string.h>
#include <hash_map>
#include <vector>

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

struct Gen_t_009d80b0_p12cd
{
	int words[3];
	Gen_t_009d80b0_p12cd(void);
	Gen_t_009d80b0_p12cd(const Gen_t_009d80b0_p12cd &);
	~Gen_t_009d80b0_p12cd(void);
	Gen_t_009d80b0_p12cd &operator=(const Gen_t_009d80b0_p12cd &);
};

struct Gen_t_009d8120_p12cd
{
	int words[3];
	Gen_t_009d8120_p12cd(void);
	Gen_t_009d8120_p12cd(const Gen_t_009d8120_p12cd &);
	~Gen_t_009d8120_p12cd(void);
	Gen_t_009d8120_p12cd &operator=(const Gen_t_009d8120_p12cd &);
};

typedef _STL::pair<const int, Gen_t_009d80b0_p12cd> BfmeHashPairA009D83D0;
typedef _STL::hash_map<int, Gen_t_009d80b0_p12cd, _STL::hash<int>,
	_STL::equal_to<int>, _STL::allocator<BfmeHashPairA009D83D0> >
	BfmeHashMapA009D83D0;
typedef _STL::pair<const int, Gen_t_009d8120_p12cd> BfmeHashPairB009D83D0;
typedef _STL::hash_map<int, Gen_t_009d8120_p12cd, _STL::hash<int>,
	_STL::equal_to<int>, _STL::allocator<BfmeHashPairB009D83D0> >
	BfmeHashMapB009D83D0;

class Gen_009D83D0 : public BfmeBaseR_009D83D0
{
public:
	Gen_009D83D0(void);
	// Out of line: the retail body (0x009D83D0) is Bfme5VectorMemberDtors.cpp's.
	virtual ~Gen_009D83D0(void);

private:
	int m_bfmePad;
	unsigned char m_bfmeFlag;
	unsigned char m_bfmePadTail[3];
	_STL::vector<int> m_bfmeVector;
	BfmeHashMapA009D83D0 m_bfmeB;
	BfmeHashMapB009D83D0 m_bfmeC;
public:
	BFME_TABLE_SLOT( tableSlot02, BfmeBaseR_009D83D0, "?get@Rva0006B390True@@QBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot05, BfmeBaseR_009D83D0, "?beginBlock@Rva009D8630BlockWriter@@UAEHPBD@Z" )
	BFME_TABLE_SLOT( tableSlot06, BfmeBaseR_009D83D0, "?endBlock@XferSave@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot07, BfmeBaseR_009D83D0, "?method@Rva009D6E00@@UAEXI@Z" )
	BFME_TABLE_SLOT( tableSlot11, BfmeBaseR_009D83D0, "?rva009D7DE0@XferSave@@UAEAAV1@AAUXferReservedTag@@@Z" )
	BFME_TABLE_SLOT( tableSlot12, BfmeBaseR_009D83D0, "?bfmeAttach@Gen009D6E10@@QAEPAV1@PAVBfmePeer@@@Z" )
	BFME_TABLE_SLOT( tableSlot37, BfmeBaseR_009D83D0, "?XferEnum@XferSave@@UAEXPAXPBXI@Z" )
};

Gen_009D83D0::Gen_009D83D0(void)
	: m_bfmePad(0), m_bfmeFlag(false), m_bfmeVector()
{
}

extern "C" unsigned char __identifier("??_7BFMECRCWriter@@6B@")[];
#define bfmeVftEOA __identifier("??_7BFMECRCWriter@@6B@")

struct BfmeThingEOA
{
	BfmeThingEOA *bfmeCtorEOA(char flag);
	void bfmeBaseEOA();
	void *volatile m_bfmeVft;
	unsigned char m_bfmeHead[0x3c];
	char volatile m_bfmeFlag;
	unsigned char m_bfmePad[3];
	int volatile m_bfmeK;
};

BfmeThingEOA *BfmeThingEOA::bfmeCtorEOA(char flag)
{
	reinterpret_cast<Gen_009D83D0 *>(this)->Gen_009D83D0::Gen_009D83D0();
	m_bfmeFlag = flag;
	m_bfmeVft = bfmeVftEOA;
	m_bfmeK = 0;
	return this;
}

float __cdecl normalizeAngle(float angle);

class BfmeRetBWF
{
};


// Matched in game/Libraries/Source/geometry/Geometry.cpp (0x0087E0D0); this view
// forwards to it.
struct Coord3D;
class GeometryInfo
{
public:
	bool rva0087E0D0(const Coord3D *pos, float angle, Coord3D *out);
};

class BfmeCalcBWF
{
public:
	bool bfmeCalcBWF(BfmeRetBWF *one, float value, BfmeRetBWF *two) { return ((GeometryInfo *)this)->rva0087E0D0((const Coord3D *)one, value, (Coord3D *)two); }
};

struct BfmeOwnerBWF
{
	unsigned char m_bfmeHead[0x60];
	BfmeCalcBWF m_bfmeSub;
};

class ClientSubsystem
{
public:
#define BFME_CLIENT_SLOT(n) virtual void slot##n();
	BFME_CLIENT_SLOT(00) BFME_CLIENT_SLOT(01) BFME_CLIENT_SLOT(02)
	BFME_CLIENT_SLOT(03) BFME_CLIENT_SLOT(04) BFME_CLIENT_SLOT(05)
	BFME_CLIENT_SLOT(06) BFME_CLIENT_SLOT(07) BFME_CLIENT_SLOT(08)
	BFME_CLIENT_SLOT(09) BFME_CLIENT_SLOT(10) BFME_CLIENT_SLOT(11)
	BFME_CLIENT_SLOT(12) BFME_CLIENT_SLOT(13) BFME_CLIENT_SLOT(14)
	BFME_CLIENT_SLOT(15) BFME_CLIENT_SLOT(16) BFME_CLIENT_SLOT(17)
	BFME_CLIENT_SLOT(18) BFME_CLIENT_SLOT(19) BFME_CLIENT_SLOT(20)
	BFME_CLIENT_SLOT(21) BFME_CLIENT_SLOT(22) BFME_CLIENT_SLOT(23)
	BFME_CLIENT_SLOT(24) BFME_CLIENT_SLOT(25) BFME_CLIENT_SLOT(26)
	BFME_CLIENT_SLOT(27) BFME_CLIENT_SLOT(28) BFME_CLIENT_SLOT(29)
	BFME_CLIENT_SLOT(30) BFME_CLIENT_SLOT(31) BFME_CLIENT_SLOT(32)
	BFME_CLIENT_SLOT(33) BFME_CLIENT_SLOT(34) BFME_CLIENT_SLOT(35)
	BFME_CLIENT_SLOT(36) BFME_CLIENT_SLOT(37) BFME_CLIENT_SLOT(38)
	BFME_CLIENT_SLOT(39) BFME_CLIENT_SLOT(40) BFME_CLIENT_SLOT(41)
	BFME_CLIENT_SLOT(42) BFME_CLIENT_SLOT(43) BFME_CLIENT_SLOT(44)
	virtual void updateAudioEvent(unsigned int handle, BfmeRetBWF *event);
#undef BFME_CLIENT_SLOT
};

class AudioManager;

extern AudioManager *TheAudio;

extern "C" void __identifier("?gen00087C30@Gen00087C30_00088480@@QAEXXZ")() throw(...);
class BfmeThingCEF
{
public:
	__forceinline void bfmeOneCEF()
	{
		union { void (*symbol)(); void (BfmeThingCEF::*member)(); } call;
		call.symbol = &__identifier("?gen00087C30@Gen00087C30_00088480@@QAEXXZ");
		(this->*call.member)();
	}
};

struct BfmeThingEOC
{
	void bfmeGoEOC(void *a);
	void bfmeAfterEOC();
	unsigned char m_bfmeHead[8];
	BfmeRetBWF m_bfmeOne;
	unsigned char m_bfmeGap[0xf];
	BfmeOwnerBWF *m_bfmeOwner;
	union
	{
		float m_bfmeF;
		int m_bfmeArg;
	};
	unsigned char m_bfmeGap2[0x28];
	BfmeRetBWF m_bfmeTwo;
	unsigned char m_bfmeGap3[0xb];
	unsigned int m_bfmeHandleA;
	unsigned int m_bfmeHandleB;
};

void BfmeThingEOC::bfmeGoEOC(void *a)
{
	float angle;
	memcpy(&angle, &a, sizeof(angle));
	m_bfmeF = normalizeAngle(angle);
	bfmeAfterEOC();
}

void BfmeThingEOC::bfmeAfterEOC()
{
	BfmeThingEOC *self = this;
	if ((ClientSubsystem *)TheAudio == 0)
	{
		return;
	}

	if (self->m_bfmeHandleA < 5)
	{
		if (self->m_bfmeHandleB < 5)
		{
			return;
		}
	}

	BfmeRetBWF *event;
	if (self->m_bfmeOwner != 0)
	{
		event = &self->m_bfmeTwo;
		self->m_bfmeOwner->m_bfmeSub.bfmeCalcBWF(&self->m_bfmeOne, self->m_bfmeF, event);
	}
	else
	{
		event = &self->m_bfmeOne;
	}
	if (event != 0)
	{
		((ClientSubsystem *)TheAudio)->updateAudioEvent(self->m_bfmeHandleA, event);
		((ClientSubsystem *)TheAudio)->updateAudioEvent(self->m_bfmeHandleB, event);
	}
	else
		reinterpret_cast<BfmeThingCEF *>(self)->bfmeOneCEF();
}

struct BfmeThingEOD
{
	BfmeThingEOD *bfmeGoEOD(void *a, void *b);
	void bfmeCallEOD(void *a);
	unsigned char m_bfmeHead[4];
	void *m_bfmeP;
};

BfmeThingEOD *BfmeThingEOD::bfmeGoEOD(void *a, void *b)
{
	bfmeCallEOD(a);
	m_bfmeP = b;
	return this;
}

extern "C" void bfmeCbEOEa();
extern "C" void bfmeCbEOEb();

struct BfmeThingEOE
{
	BfmeThingEOE *bfmeCtorEOE();
};

void __stdcall bfmeInitEOE(BfmeThingEOE *o, int a, int b, void (*ca)(), void (*cb)());

BfmeThingEOE *BfmeThingEOE::bfmeCtorEOE()
{
	bfmeInitEOE(this, 0x14, 8, bfmeCbEOEa, bfmeCbEOEb);
	return this;
}

struct BfmeQueueEOF
{
	unsigned char m_bfmeHead[4];
	void **m_bfmeEnd;
	unsigned char m_bfmePad[4];
	void **volatile m_bfmeCur;
};

struct BfmeThingEOF
{
	void *bfmeGoEOF();
	BfmeQueueEOF *m_bfmeQ;
};

void *BfmeThingEOF::bfmeGoEOF()
{
	BfmeQueueEOF *q = m_bfmeQ;
	if (q->m_bfmeCur == q->m_bfmeEnd)
		return 0;
	void **cur = q->m_bfmeCur;
	void *v = *cur;
	q->m_bfmeCur = cur + 2;
	return v;
}

extern "C" void __identifier("?friend_getFinalOverride@Overridable@@QAEPAV1@XZ")() throw(...);
struct BfmeNodeEOG
{
	__forceinline BfmeNodeEOG *bfmeUpdEOG()
	{
		union { void (*symbol)(); BfmeNodeEOG * (BfmeNodeEOG::*member)(); } call;
		call.symbol = &__identifier("?friend_getFinalOverride@Overridable@@QAEPAV1@XZ");
		return (this->*call.member)();
	}
	unsigned char m_bfmeHead[4];
	BfmeNodeEOG *m_bfmeQ;
	unsigned char m_bfmePad[0x108];
	float m_bfmeF;
};

struct BfmeThingEOG
{
	float bfmeGoEOG();
	unsigned char m_bfmeHead[4];
	BfmeNodeEOG *m_bfmeP;
	unsigned char m_bfmePad[0x108];
	float m_bfmeF;
};

float BfmeThingEOG::bfmeGoEOG()
{
	BfmeNodeEOG *p = m_bfmeP;
	if (p)
	{
		BfmeNodeEOG *q = p->m_bfmeQ;
		if (q)
			p = q->bfmeUpdEOG();
		return p->m_bfmeF;
	}
	return m_bfmeF;
}
