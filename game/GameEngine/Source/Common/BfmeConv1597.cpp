// Open-BFME5 conversions.

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?reset@GameSlot@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva0006E6F0Null@@QAEPAXXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva0006E700Null@@QAEPAXXZ" )() throw( ... );

class BfmeStrVSW
{
public:
	BfmeStrVSW() { m_bfme00 = 0; }
	~BfmeStrVSW() { bfmeClearVSW(); }
	void bfmeClearVSW();
	char *m_bfme00;
};

class BfmeOwnVSW
{
public:
	BfmeOwnVSW();
	void bfmeInitVSW();
	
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
