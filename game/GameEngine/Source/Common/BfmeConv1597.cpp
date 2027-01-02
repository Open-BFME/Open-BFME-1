// Open-BFME5 conversions.

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?reset@GameSlot@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva0006E6F0Null@@QAEPAXXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva0006E700Null@@QAEPAXXZ" )() throw( ... );

#include "../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"
#include "../../../Libraries/Source/WWVegas/WWLib/unicode_string.h"

inline UnicodeString::UnicodeString() { m_text = 0; }
inline UnicodeString::~UnicodeString() { ((StringBase<unsigned short> *)this)->releaseBuffer(); }

extern "C" void __identifier("?reset@GameSlot@@UAEXXZ")() throw(...);
class BfmeOwnVSW
{
public:
	BfmeOwnVSW();
	__forceinline void bfmeInitVSW()
	{
		union { void (*symbol)(); void (BfmeOwnVSW::*member)(); } call;
		call.symbol = &__identifier("?reset@GameSlot@@UAEXXZ");
		(this->*call.member)();
	}
	
	char m_bfmePad04[0x24];
	UnicodeString m_bfme28;
	AsciiString m_bfme2c;
	int m_bfme30;
	short m_bfme34;
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( bfmeSlot0VSW, BfmeOwnVSW, "?reset@GameSlot@@UAEXXZ" )
	BFME_TABLE_SLOT( bfmeOwnVSWSlot01, BfmeOwnVSW, "?get@Rva0006E6F0Null@@QAEPAXXZ" )
	BFME_TABLE_SLOT( bfmeOwnVSWSlot02, BfmeOwnVSW, "?get@Rva0006E700Null@@QAEPAXXZ" )
};

BfmeOwnVSW::BfmeOwnVSW()
	: m_bfme30(0), m_bfme34(0)
{
	bfmeInitVSW();
}
