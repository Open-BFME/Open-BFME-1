// cl: /DNDEBUG /MD /EHsc
// Open-BFME5: MapTransferLoadScreen::~MapTransferLoadScreen at 0x00490E10.
//
// The class is a BFME layout of the LoadScreen hierarchy, not the smaller
// Generals header layout: the existing base subobject occupies 0x10 bytes, so
// the five MAX_SLOTS tables begin at +0x10.  Retail's vtable 0x010F9B60 is
// independently identified by its init/reset/progress slots as
// MapTransferLoadScreen, and this destructor's tail jump is the existing
// LoadScreen-family base destructor at ILT 0x0004634E (body 0x00490470).
//
// Rva00490470 is the address-derived spelling already pinned for that exact
// base destructor.  Its twelve-byte payload is represented here only to keep
// the proven +0x10 derived offset; the base destructor owns its cleanup.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?bfmeGo1023B@BfmeB1023@@QAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?init@MapTransferLoadScreen@@UAEXPAVGameInfo@@@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeReset@Gen_00490F00@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?body@Rva00490E00NoOp@@QAEXHH@Z" )() throw( ... );
extern "C" void __identifier( "?returnTrue@Rva00490460VirtualBool@@UAE_NXZ" )() throw( ... );

class Rva00490470
{
public:
	virtual ~Rva00490470();

private:
	char m_basePayload[ 12 ];
public:
	BFME_TABLE_BASE
	virtual void rva00490470Slot01() = 0;
	virtual void rva00490470Slot02() = 0;
	virtual void rva00490470Slot03() = 0;
	virtual void rva00490470Slot04() = 0;
	virtual void rva00490470Slot05() = 0;
};

class MapTransferLoadScreen : public Rva00490470
{
public:
	virtual ~MapTransferLoadScreen();

private:
	void *m_progressBars[ 8 ];
	void *m_playerNames[ 8 ];
	void *m_progressText[ 8 ];
	int m_playerLookup[ 8 ];
	int m_oldProgress[ 8 ];
	void *m_fileNameText;
	void *m_timeoutText;
public:
	BFME_TABLE_SLOT( rva00490470Slot01, Rva00490470, "?bfmeGo1023B@BfmeB1023@@QAEXH@Z" )
	BFME_TABLE_SLOT( rva00490470Slot02, Rva00490470, "?init@MapTransferLoadScreen@@UAEXPAVGameInfo@@@Z" )
	BFME_TABLE_SLOT( rva00490470Slot03, Rva00490470, "?bfmeReset@Gen_00490F00@@QAEXXZ" )
	BFME_TABLE_SLOT( rva00490470Slot04, Rva00490470, "?body@Rva00490E00NoOp@@QAEXHH@Z" )
	BFME_TABLE_SLOT( rva00490470Slot05, Rva00490470, "?returnTrue@Rva00490460VirtualBool@@UAE_NXZ" )
};

MapTransferLoadScreen::~MapTransferLoadScreen()
{
	for ( int i = 0; i < 8; ++i )
	{
		m_progressBars[ i ] = 0;
		m_playerNames[ i ] = 0;
		m_progressText[ i ] = 0;
		m_playerLookup[ i ] = -1;
		m_oldProgress[ i ] = -1;
	}
	m_fileNameText = 0;
	m_timeoutText = 0;
}
