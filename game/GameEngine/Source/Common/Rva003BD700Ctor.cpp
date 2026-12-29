// cl: /DNDEBUG /MD /EHsc
// Open-BFME5: thiscall constructor that writes a 6-slot vftable, copy-constructs
// a 4-byte string member at +4, and stores an int argument at +8. Retail
// 0x003BD700, 83 bytes. A novtable base with an out-of-line destructor makes
// the string copy unwind into the base destructor, which is what emits the
// EH3 frame.

#include "../../../Libraries/Source/WWVegas/WWLib/string_base.h"

#include "../../../Libraries/Source/WWVegas/WWLib/unicode_string.h"
#include "../../Include/Common/bfme_table_slot.h"

#include "../../Include/Common/bfme_deleting_body.h"
BFME_DELETING_BODY( Rva003BEAC0Deleting, "??1Rva003BD770@@QAE@XZ" )
extern "C" void __identifier("?destroy@?$Rva003BEAC0Deleting@$0A@@@QAEPAXI@Z")() throw(...);

inline UnicodeString::UnicodeString(const UnicodeString &that) { ((StringBase<unsigned short> *)this)->StringBase<unsigned short>::StringBase(*(const StringBase<unsigned short> *)&that); }
inline UnicodeString::UnicodeString() { m_text = 0; }
inline UnicodeString::~UnicodeString() { ((StringBase<unsigned short> *)this)->releaseBuffer(); }


extern "C" void __identifier("?bfmeDuplicateInto@Gen_0049A070@@QAE?AVRva00499F30Result@@XZ")() throw(...);
extern "C" void __identifier("?body@Rva00499E70Zero@@QBEHXZ")() throw(...);
extern "C" void __identifier("?rva0049A540@BannerThingCounter@@UAEXPAVUnicodeString@@000@Z")() throw(...);
extern "C" void __identifier("?matches@BfmeUnicodeTextTag@@QBE_NPBV1@@Z")() throw(...);
extern "C" void __identifier("?bfmeGoCWB@@YAHXZ")() throw(...);
class Rva003BD700BaseBodyView {};
extern "C" void __identifier( "?m@Gen_003bc950@@QAEXXZ" )() throw( ... );

class __declspec(novtable) Rva003BD700Base
{
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( slot00, Rva003BD700Base, "?destroy@?$Rva003BEAC0Deleting@$0A@@@QAEPAXI@Z" )
	virtual void slot04()
	{
		union { void (*symbol)(); void (Rva003BD700Base::*member)(); } call;
		call.symbol = &__identifier("?bfmeDuplicateInto@Gen_0049A070@@QAE?AVRva00499F30Result@@XZ");
		(this->*call.member)();
	}
	virtual void slot08()
	{
		union { void (*symbol)(); void (Rva003BD700Base::*member)(); } call;
		call.symbol = &__identifier("?body@Rva00499E70Zero@@QBEHXZ");
		(this->*call.member)();
	}
	virtual void slot0C()
	{
		union { void (*symbol)(); void (Rva003BD700Base::*member)(); } call;
		call.symbol = &__identifier("?rva0049A540@BannerThingCounter@@UAEXPAVUnicodeString@@000@Z");
		(this->*call.member)();
	}
	virtual void slot10()
	{
		union { void (*symbol)(); void (Rva003BD700Base::*member)(); } call;
		call.symbol = &__identifier("?matches@BfmeUnicodeTextTag@@QBE_NPBV1@@Z");
		(this->*call.member)();
	}
	virtual void slot14()
	{
		union { void (*symbol)(); void (Rva003BD700Base::*member)(); } call;
		call.symbol = &__identifier("?bfmeGoCWB@@YAHXZ");
		(this->*call.member)();
	}
	__declspec( noinline ) ~Rva003BD700Base()
	{
		// The matched body this call reaches, still filed under another name.
		union { void ( *symbol )(); void ( Rva003BD700BaseBodyView::*member )(); } call;
		call.symbol = &__identifier( "?m@Gen_003bc950@@QAEXXZ" );
		( ( ( Rva003BD700BaseBodyView * )( void * )this )->*call.member )();
	}
};

class Rva003BD700 : public Rva003BD700Base
{
public:
	Rva003BD700(const UnicodeString &s, int n);

private:
	UnicodeString m_at04;
	int m_at08;
};

Rva003BD700::Rva003BD700(const UnicodeString &s, int n)
	: m_at04(s)
	, m_at08(n)
{
}
