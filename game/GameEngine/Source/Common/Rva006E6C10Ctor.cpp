// cl: /O2 /Ob0

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "??_GW3DDebugDisplay@@UAEPAXI@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeReportEQH@@YAXPAUBfmeSinkEQH@@PAX1@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeWriteFP@BfmeThingFP@@QAEXPBD@Z" )() throw( ... );
extern "C" void __identifier( "?setCursorPos@DebugDisplay@@UAEXHH@Z" )() throw( ... );
extern "C" void __identifier( "?getCursorXPos@DebugDisplay@@UAEHXZ" )() throw( ... );
extern "C" void __identifier( "?getCursorYPos@DebugDisplay@@UAEHXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_005bd0d0@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva005BD0E0Field@@QBEIXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_005bd0f0@@QAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_005bd100@@QAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_005bd110@@QAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?reset@DebugDisplay@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?drawText@W3DDebugDisplay@@QAEXHHPAD@Z" )() throw( ... );

class DebugDisplay
{
public:
	DebugDisplay();
	virtual void handle() = 0;

private:
	char m_pad[0x1C];
public:
	BFME_TABLE_BASE
	virtual void rva006E6C10BaseSlot01() = 0;
	virtual void rva006E6C10BaseSlot02() = 0;
	virtual void rva006E6C10BaseSlot03() = 0;
	virtual void rva006E6C10BaseSlot04() = 0;
	virtual void rva006E6C10BaseSlot05() = 0;
	virtual void rva006E6C10BaseSlot06() = 0;
	virtual void rva006E6C10BaseSlot07() = 0;
	virtual void rva006E6C10BaseSlot08() = 0;
	virtual void rva006E6C10BaseSlot09() = 0;
	virtual void rva006E6C10BaseSlot10() = 0;
	virtual void rva006E6C10BaseSlot11() = 0;
	virtual void rva006E6C10BaseSlot12() = 0;
};

class Rva006E6C10 : public DebugDisplay
{
	int m_20;
	int m_24;
	int m_28;
	int m_2C;

public:
	Rva006E6C10();
public:
	BFME_TABLE_SLOT( handle, DebugDisplay, "??_GW3DDebugDisplay@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( rva006E6C10BaseSlot01, DebugDisplay, "?bfmeReportEQH@@YAXPAUBfmeSinkEQH@@PAX1@Z" )
	BFME_TABLE_SLOT( rva006E6C10BaseSlot02, DebugDisplay, "?bfmeWriteFP@BfmeThingFP@@QAEXPBD@Z" )
	BFME_TABLE_SLOT( rva006E6C10BaseSlot03, DebugDisplay, "?setCursorPos@DebugDisplay@@UAEXHH@Z" )
	BFME_TABLE_SLOT( rva006E6C10BaseSlot04, DebugDisplay, "?getCursorXPos@DebugDisplay@@UAEHXZ" )
	BFME_TABLE_SLOT( rva006E6C10BaseSlot05, DebugDisplay, "?getCursorYPos@DebugDisplay@@UAEHXZ" )
	BFME_TABLE_SLOT( rva006E6C10BaseSlot06, DebugDisplay, "?m@Gen_005bd0d0@@QAEHXZ" )
	BFME_TABLE_SLOT( rva006E6C10BaseSlot07, DebugDisplay, "?get@Rva005BD0E0Field@@QBEIXZ" )
	BFME_TABLE_SLOT( rva006E6C10BaseSlot08, DebugDisplay, "?m@Gen_005bd0f0@@QAEXH@Z" )
	BFME_TABLE_SLOT( rva006E6C10BaseSlot09, DebugDisplay, "?m@Gen_005bd100@@QAEXH@Z" )
	BFME_TABLE_SLOT( rva006E6C10BaseSlot10, DebugDisplay, "?m@Gen_005bd110@@QAEXH@Z" )
	BFME_TABLE_SLOT( rva006E6C10BaseSlot11, DebugDisplay, "?reset@DebugDisplay@@UAEXXZ" )
	BFME_TABLE_SLOT( rva006E6C10BaseSlot12, DebugDisplay, "?drawText@W3DDebugDisplay@@QAEXHHPAD@Z" )
};

Rva006E6C10::Rva006E6C10()
{
	m_20 = 0;
	m_2C = 0;
	m_24 = 9;
	m_28 = 13;
}
