// Open-BFME5 conversions.

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?reset@GameSlot@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva0006E6F0Null@@QAEPAXXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva0006E700Null@@QAEPAXXZ" )() throw( ... );

extern "C" void __identifier("??1?$_Rb_tree@IU?$pair@$$CBI_N@_STL@@U?$_Select1st@U?$pair@$$CBI_N@_STL@@@2@U?$less@I@2@V?$allocator@U?$pair@$$CBI_N@_STL@@@2@@_STL@@QAE@XZ")() throw(...);
class BfmeStrVSW
{
public:
	BfmeStrVSW() { m_bfme00 = 0; }
	~BfmeStrVSW() { bfmeClearVSW(); }
	__forceinline void bfmeClearVSW()
	{
		union { void (*symbol)(); void (BfmeStrVSW::*member)(); } call;
		call.symbol = &__identifier("??1?$_Rb_tree@IU?$pair@$$CBI_N@_STL@@U?$_Select1st@U?$pair@$$CBI_N@_STL@@@2@U?$less@I@2@V?$allocator@U?$pair@$$CBI_N@_STL@@@2@@_STL@@QAE@XZ");
		(this->*call.member)();
	}
	char *m_bfme00;
};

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
	BfmeStrVSW m_bfme28;
	BfmeStrVSW m_bfme2c;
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
