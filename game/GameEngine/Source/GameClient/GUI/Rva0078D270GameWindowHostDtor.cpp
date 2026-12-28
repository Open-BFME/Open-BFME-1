// cl: /O2 /Ob1 /GF /Gy /MD /EHsc /GR /DNDEBUG /DWIN32 /D_WINDOWS

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "??_GMemoryPoolObject@@MAEPAXI@Z" )() throw( ... );
extern "C" void __identifier( "?W3DGameWinDefaultDraw0078D410@Rva0078D410Delegate@@UAEXPAVGameWindow@@PAVWinInstanceData@@@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeAdjust@Gen_0078D130@@QAEXHHHH@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeGo1042E@BfmeC1042@@QAEXPAUBfmeR1042@@@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeGo1028E@BfmeE1028@@QAEXPAUBfmeQ1028@@@Z" )() throw( ... );
extern "C" void __identifier( "??_GRva0078CFB0SentenceHolder@@UAEPAXI@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeGoEHCa@BfmeThingEHCa@@QAEHPAX00@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeGoEHCb@BfmeThingEHCb@@QAEHPAX00@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeDispatch@Gen_0078d0d0@@QAEHPAX@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeDispatch@Gen_004655b0@@QAEHPAX0@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeGo934C@BfmeThing934C@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?is@Rva00477D80@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_0078d800@@QAEIXZ" )() throw( ... );
extern "C" void __identifier( "?is@Rva00477DD0@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?has@Rva004653C0@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva0078D120@@QBEEXZ" )() throw( ... );

class Gen0078D1C0Base
{
public:
	virtual ~Gen0078D1C0Base() {}
public:
	BFME_TABLE_BASE
	virtual void gen0078D1C0BaseSlot01() = 0;
	virtual void gen0078D1C0BaseSlot02() = 0;
	virtual void gen0078D1C0BaseSlot03() = 0;
	virtual void gen0078D1C0BaseSlot04() = 0;
	BFME_TABLE_SLOT( gen0078D1C0BaseSlot05, Gen0078D1C0Base, "??_GMemoryPoolObject@@MAEPAXI@Z" )
};

// Retail's member teardown at 0x0078D040 destroys the embedded object through
// 0x009409F0, whose own body installs vtable 0x0113CEAC and is matched in the
// ledger as ??1Render2DSentenceClass@@UAE@XZ (see
// targets/game/reverse/identity_evidence/009409f0-render2dsentence-dtor.md).
// Spelling the embedded type with its defining name is what makes this
// reference resolve; the destructor's virtualness already matches UAE@XZ.
class Render2DSentenceClass
{
public:
	virtual ~Render2DSentenceClass();

private:
	char m_unreconstructed[ 0xC8 ];
};

class Gen0078D1C0 : public Gen0078D1C0Base
{
public:
	Gen0078D1C0();
	virtual ~Gen0078D1C0() {}

private:
	Render2DSentenceClass m_registry;
	char m_unreconstructed[ 0x0E ];
public:
	BFME_TABLE_SLOT( gen0078D1C0BaseSlot01, Gen0078D1C0Base, "?W3DGameWinDefaultDraw0078D410@Rva0078D410Delegate@@UAEXPAVGameWindow@@PAVWinInstanceData@@@Z" )
	BFME_TABLE_SLOT( gen0078D1C0BaseSlot02, Gen0078D1C0Base, "?bfmeAdjust@Gen_0078D130@@QAEXHHHH@Z" )
	BFME_TABLE_SLOT( gen0078D1C0BaseSlot03, Gen0078D1C0Base, "?bfmeGo1042E@BfmeC1042@@QAEXPAUBfmeR1042@@@Z" )
	BFME_TABLE_SLOT( gen0078D1C0BaseSlot04, Gen0078D1C0Base, "?bfmeGo1028E@BfmeE1028@@QAEXPAUBfmeQ1028@@@Z" )
	BFME_TABLE_SLOT( gen0078D1C0BaseSlot05, Gen0078D1C0Base, "??_GRva0078CFB0SentenceHolder@@UAEPAXI@Z" )
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/GameWindow.h
class GameWindow
{
public:
	GameWindow();

protected:
	virtual ~GameWindow();
	Gen0078D1C0 *m_embeddedPointer;
	char m_unreconstructed[ 0x210 ];
public:
	BFME_TABLE_BASE
	virtual void gameWindowSlot01() = 0;
	virtual void gameWindowSlot02() = 0;
	virtual void gameWindowSlot03() = 0;
	virtual void gameWindowSlot04() = 0;
	virtual void gameWindowSlot05() = 0;
	virtual void gameWindowSlot06() = 0;
	virtual void gameWindowSlot07() = 0;
	virtual void gameWindowSlot08() = 0;
	virtual void gameWindowSlot09() = 0;
	virtual void gameWindowSlot10() = 0;
};

class Rva0078D270GameWindowHost : public GameWindow
{
public:
	Rva0078D270GameWindowHost();
	virtual ~Rva0078D270GameWindowHost();

private:
	Gen0078D1C0 m_embedded;
public:
	BFME_TABLE_SLOT( gameWindowSlot01, GameWindow, "?bfmeGoEHCa@BfmeThingEHCa@@QAEHPAX00@Z" )
	BFME_TABLE_SLOT( gameWindowSlot02, GameWindow, "?bfmeGoEHCb@BfmeThingEHCb@@QAEHPAX00@Z" )
	BFME_TABLE_SLOT( gameWindowSlot03, GameWindow, "?bfmeDispatch@Gen_0078d0d0@@QAEHPAX@Z" )
	BFME_TABLE_SLOT( gameWindowSlot04, GameWindow, "?bfmeDispatch@Gen_004655b0@@QAEHPAX0@Z" )
	BFME_TABLE_SLOT( gameWindowSlot05, GameWindow, "?bfmeGo934C@BfmeThing934C@@QAEHXZ" )
	BFME_TABLE_SLOT( gameWindowSlot06, GameWindow, "?is@Rva00477D80@@QBE_NXZ" )
	BFME_TABLE_SLOT( gameWindowSlot07, GameWindow, "?m@Gen_0078d800@@QAEIXZ" )
	BFME_TABLE_SLOT( gameWindowSlot08, GameWindow, "?is@Rva00477DD0@@QBE_NXZ" )
	BFME_TABLE_SLOT( gameWindowSlot09, GameWindow, "?has@Rva004653C0@@QAE_NXZ" )
	BFME_TABLE_SLOT( gameWindowSlot10, GameWindow, "?get@Rva0078D120@@QBEEXZ" )
};

Rva0078D270GameWindowHost::Rva0078D270GameWindowHost()
{
	m_embeddedPointer = &m_embedded;
}

Rva0078D270GameWindowHost::~Rva0078D270GameWindowHost()
{
	m_embeddedPointer = 0;
}
