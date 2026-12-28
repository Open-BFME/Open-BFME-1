// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("??_GRva0090D090@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva0090C5F0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva0090C600Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?bfmeAdvanceStages@BfmeFlagStageSequence@@QAEIXZ")() throw(...);
extern "C" void __identifier("?bfmeGo1024E@BfmeE1024@@QAEXXZ")() throw(...);
extern "C" void __identifier("?bfmeGo911E@BfmeThing911E@@QAEXXZ")() throw(...);
extern "C" void __identifier("?bfmeGo937B@BfmeThing937B@@QAEXXZ")() throw(...);
extern "C" void __identifier("?body@Rva0044F360Body@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?bytes@Rva0090C5C0TextureBytes@@QBEIXZ")() throw(...);
extern "C" void __identifier("?invoke@Rva0090C610@@QAEXI@Z")() throw(...);
extern "C" void __identifier("?m@Gen_0044f300@@QAEIXZ")() throw(...);
extern "C" void __identifier("?method@Rva009EB8A0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?ready@Rva009EB940Receiver@@QAE_NXZ")() throw(...);
extern "C" void __identifier("?rva0090c570@Rva0090C570Outer@@QAEXXZ")() throw(...);
extern "C" void __identifier("?value@Rva0044F310False@@QAE_NXZ")() throw(...);

extern "C" unsigned char bfmeVftSJ[];

#include "wwstring.h"

class GenBase009EB7D0
{
public:
	GenBase009EB7D0();
	virtual ~GenBase009EB7D0();
	virtual void handle();

	unsigned int m_flags;
	unsigned int m_zero08;
	unsigned int m_zero0c;
	unsigned int m_zero10;
	BFME_TABLE_BASE
	virtual void tableSlot02() = 0;
	virtual void tableSlot03() = 0;
	virtual void tableSlot04() = 0;
	virtual void tableSlot05() = 0;
	virtual void tableSlot06() = 0;
	virtual void tableSlot07() = 0;
	virtual void tableSlot08() = 0;
	virtual void tableSlot09() = 0;
	virtual void tableSlot10() = 0;
	virtual void tableSlot11() = 0;
	virtual void tableSlot12() = 0;
	virtual void tableSlot13() = 0;
	virtual void tableSlot14() = 0;
	virtual void tableSlot15() = 0;
	virtual void tableSlot16() = 0;
};

class Gen_00920A20
{
public:
	Gen_00920A20(int mode);

	int m_bfmeA;
	int m_bfmeB;
	int m_bfmeC;
	int m_bfmeD;
	int m_bfmeE;
};

extern "C" void __identifier("?bfmeMakeGR@BfmeHostGR@@QAEXXZ")() throw(...);
class BfmeThingSJ : public GenBase009EB7D0
{
public:
	__declspec(noinline) void bfmeBaseSJ(int what);
	BfmeThingSJ(int what);
	virtual void handle()
	{
		union { void (*symbol)(); void (BfmeThingSJ::*member)(); } call;
		call.symbol = &__identifier("?bfmeMakeGR@BfmeHostGR@@QAEXXZ");
		(this->*call.member)();
	}
	BfmeThingSJ *bfmeDropSJ(int what);
	int m_bfme14;
	StringClass m_bfmeName;
	Gen_00920A20 m_bfmeData;
	int m_bfme30;
	int m_bfme34;
	int m_bfme38;
	BFME_TABLE_SLOT( tableSlot02, GenBase009EB7D0, "?rva0090c570@Rva0090C570Outer@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot03, GenBase009EB7D0, "?bfmeGo937B@BfmeThing937B@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot04, GenBase009EB7D0, "?body@Rva0044F360Body@@QAEXH@Z" )
	BFME_TABLE_SLOT( tableSlot05, GenBase009EB7D0, "?Rva0090C5F0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot06, GenBase009EB7D0, "?Rva0090C600Noop@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot07, GenBase009EB7D0, "?bfmeGo911E@BfmeThing911E@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot08, GenBase009EB7D0, "?bfmeAdvanceStages@BfmeFlagStageSequence@@QAEIXZ" )
	BFME_TABLE_SLOT( tableSlot09, GenBase009EB7D0, "??_GRva0090D090@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( tableSlot10, GenBase009EB7D0, "?ready@Rva009EB940Receiver@@QAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot11, GenBase009EB7D0, "?method@Rva009EB8A0@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot12, GenBase009EB7D0, "?bfmeGo1024E@BfmeE1024@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot13, GenBase009EB7D0, "?m@Gen_0044f300@@QAEIXZ" )
	BFME_TABLE_SLOT( tableSlot14, GenBase009EB7D0, "?bytes@Rva0090C5C0TextureBytes@@QBEIXZ" )
	BFME_TABLE_SLOT( tableSlot15, GenBase009EB7D0, "?invoke@Rva0090C610@@QAEXI@Z" )
	BFME_TABLE_SLOT( tableSlot16, GenBase009EB7D0, "?value@Rva0044F310False@@QAE_NXZ" )
};

// ?bfmeBaseSJ@BfmeThingSJ@@QAEXH@Z
BfmeThingSJ::BfmeThingSJ(int what)
	: GenBase009EB7D0(),
	  m_bfme14(0),
	  m_bfmeName((const char *)(unsigned int)what, false),
	  m_bfmeData(0),
	  m_bfme30(0),
	  m_bfme34(0),
	  m_bfme38(0)
{
}

BfmeThingSJ *BfmeThingSJ::bfmeDropSJ(int what)
{
	bfmeBaseSJ(0);
	*(void **)this = bfmeVftSJ;
	return this;
}
