// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib

// Open-BFME5: W3DDisplayStringBase's destructor, retail 0x004100B0, 93 bytes.
// The body carried only a machine byte-dump row; the symbols.csv pin names it.
//
// The class's own vtable goes down and no base vtable comes back, so it has no
// polymorphic base -- it introduces the table itself. Then two things happen to
// the UnicodeString at +0x04: the destructor body clears it, and after the word
// at +0x08 is zeroed the member's own destructor runs. Both land on the same
// body, which the ledger carries under clear, releaseBuffer and the destructor
// alike; the unwind slot is what separates them, standing at 0 while the member
// is still alive and dropping to -1 for its destruction.

#include "unicode_string.h"

inline UnicodeString::~UnicodeString()
{
	((StringBase<unsigned short> *)this)->releaseBuffer();
}

#include "../../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?setText@Rva004101B0TextWidget@@QAEXVUnicodeString@@@Z" )() throw( ... );
extern "C" void __identifier( "?getText@DisplayString@@UAE?AVUnicodeString@@XZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva00410060@@QBEIXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00410050NoOp@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?reset@DisplayString@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?setAudioEventInfo@AudioEventRTS@@QBEXPBUAudioEventInfo@@@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00410030@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?body@Rva00410040Body@@QAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?removeLastChar@DisplayString@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeAppendChar@Bfme5TextWidget@@QAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeAppend@Bfme5TextWidget@@QAEXABUBfme5WideString@@@Z" )() throw( ... );

class W3DDisplayStringBase
{
public:
	virtual ~W3DDisplayStringBase();

private:
	UnicodeString m_bfmeText;				// +0x04
	int m_bfme08;						// +0x08
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( w3DDisplayStringBaseSlot01, W3DDisplayStringBase, "?setText@Rva004101B0TextWidget@@QAEXVUnicodeString@@@Z" )
	BFME_TABLE_SLOT( w3DDisplayStringBaseSlot02, W3DDisplayStringBase, "?getText@DisplayString@@UAE?AVUnicodeString@@XZ" )
	BFME_TABLE_SLOT( w3DDisplayStringBaseSlot03, W3DDisplayStringBase, "?get@Rva00410060@@QBEIXZ" )
	BFME_TABLE_SLOT( w3DDisplayStringBaseSlot04, W3DDisplayStringBase, "?Rva00410050NoOp@@YAXXZ" )
	BFME_TABLE_SLOT( w3DDisplayStringBaseSlot05, W3DDisplayStringBase, "?reset@DisplayString@@UAEXXZ" )
	BFME_TABLE_SLOT( w3DDisplayStringBaseSlot06, W3DDisplayStringBase, "?setAudioEventInfo@AudioEventRTS@@QBEXPBUAudioEventInfo@@@Z" )
	BFME_TABLE_SLOT( w3DDisplayStringBaseSlot07, W3DDisplayStringBase, "?m@Gen_00410030@@QAEHXZ" )
	virtual void w3DDisplayStringBaseSlot08() = 0;
	virtual void w3DDisplayStringBaseSlot09() = 0;
	virtual void w3DDisplayStringBaseSlot10() = 0;
	virtual void w3DDisplayStringBaseSlot11() = 0;
	virtual void w3DDisplayStringBaseSlot12() = 0;
	virtual void w3DDisplayStringBaseSlot13() = 0;
	virtual void w3DDisplayStringBaseSlot14() = 0;
	virtual void w3DDisplayStringBaseSlot15() = 0;
	virtual void w3DDisplayStringBaseSlot16() = 0;
	virtual void w3DDisplayStringBaseSlot17() = 0;
	virtual void w3DDisplayStringBaseSlot18() = 0;
	virtual void w3DDisplayStringBaseSlot19() = 0;
	BFME_TABLE_SLOT( w3DDisplayStringBaseSlot20, W3DDisplayStringBase, "?body@Rva00410040Body@@QAEXH@Z" )
	BFME_TABLE_SLOT( w3DDisplayStringBaseSlot21, W3DDisplayStringBase, "?removeLastChar@DisplayString@@UAEXXZ" )
	BFME_TABLE_SLOT( w3DDisplayStringBaseSlot22, W3DDisplayStringBase, "?bfmeAppendChar@Bfme5TextWidget@@QAEXH@Z" )
	BFME_TABLE_SLOT( w3DDisplayStringBaseSlot23, W3DDisplayStringBase, "?bfmeAppend@Bfme5TextWidget@@QAEXABUBfme5WideString@@@Z" )
};

// ??1W3DDisplayStringBase@@UAE@XZ
W3DDisplayStringBase::~W3DDisplayStringBase()
{
	reinterpret_cast<StringBase<unsigned short> &>(m_bfmeText).clear();

	m_bfme08 = 0;
}

// The device classes call this body as the DisplayString destructor.
class __declspec( novtable ) DisplayString
{
public:
	virtual ~DisplayString();
};

// ??1DisplayString@@UAE@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
DisplayString::~DisplayString()
{
	( ( W3DDisplayStringBase * )( void * )this )->W3DDisplayStringBase::~W3DDisplayStringBase();
}
